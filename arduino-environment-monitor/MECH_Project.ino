#include <LiquidCrystal.h>
#include <DHT.h>
#include <Keypad.h>
#include <SD.h>
#include <SPI.h>
#include <Wire.h>
#include <RTClib.h>

// ================= PINS =================
#define DHTPIN 2
#define DHTTYPE DHT11
#define LDR_PIN A0
#define MQ135_PIN A1

#define FAN_PIN 6
#define BUZZER_PIN 7

// LED
#define LED_TEMP 40
#define LED_HUM  41
#define LED_AIR  42
#define LED_LUX  43

// ================= OBJECTS =================
LiquidCrystal lcd(22, 23, 24, 25, 26, 27);
DHT dht(DHTPIN, DHTTYPE);
RTC_DS3231 rtc;

// ================= KEYPAD =================
const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {30,31,32,33};
byte colPins[COLS] = {34,35,36,37};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ================= THRESHOLDS =================

// TEMP
const float TEMP_BAD_LOW  = 18.0;
const float TEMP_BAD_HIGH = 24.0;
const float TEMP_EXT_LOW  = 12.0;
const float TEMP_EXT_HIGH = 28.0;

// AIR
const int AIR_BAD_TH = 150;
const int AIR_EXT_TH = 300;

// HUMIDITY
const int HUM_BAD_LOW  = 30;
const int HUM_BAD_HIGH = 60;
const int HUM_EXT_LOW  = 20;
const int HUM_EXT_HIGH = 80;

// LIGHT
const int LUX_BAD_TH = 400;

// BUZZER
const unsigned int BUZZ_FREQ = 1200;
const unsigned long BUZZ_DURATION = 2000UL;

// ================= TIMERS =================
unsigned long lastSensorMs = 0;
unsigned long lastLcdMs = 0;
const unsigned long SENSOR_PERIOD = 500UL;
const unsigned long LCD_PERIOD = 500UL;

unsigned long lastSerialMs = 0;
const unsigned long SERIAL_PERIOD = 5000UL;

// ================= SD LOG =================
const int SD_CS_PIN = 53;
bool sdReady = false;
File logFile;

const unsigned long LOG_START_DELAY = 30000UL;    // 1분
const unsigned long LOG_PERIOD      = 300000UL;   // 5분
unsigned long bootMs = 0;
unsigned long lastLogMs = 0;

// Latest readings
float tempC = NAN;
float humP  = NAN;
int airVal  = 0;
int luxVal  = 0;

// ================= ACK FLAGS =================
bool supTemp = false;
bool supHum  = false;
bool supAir  = false;
bool supLux  = false;

// ================= LATCH STATE =================
bool latchTemp = false;
bool latchHum  = false;
bool latchAir  = false;
bool latchLux  = false;

bool prevBadTemp = false;
bool prevBadHum  = false;
bool prevBadAir  = false;
bool prevBadLux  = false;

// ================= BUZZER STATE =================
bool buzzerActive = false;
unsigned long buzzerUntil = 0;
bool buzzerArmedTemp = true;
bool buzzerArmedHum  = true;

// ================= FAN / LCD FIX =================
bool fanOn = false;
bool lcdSuppressed = false;

// ================= HELPERS =================

void fanSet(bool on) {
  analogWrite(FAN_PIN, on ? 255 : 0);
  fanOn = on;
}

void lcdReboot() {
  lcd.display();
  lcd.begin(16, 2);
  lcd.clear();
}

void buzzerStart(unsigned long now) {
  tone(BUZZER_PIN, BUZZ_FREQ);
  buzzerActive = true;
  buzzerUntil = now + BUZZ_DURATION;
}

void buzzerUpdate(unsigned long now) {
  if (buzzerActive && (long)(now - buzzerUntil) >= 0) {
    noTone(BUZZER_PIN);
    buzzerActive = false;
  }
}

static void print2(File &f, int v) {
  if (v < 10) f.print('0');
  f.print(v);
}

// LCD PRINT
void lcdPrint() {
  lcd.setCursor(0,0);
  lcd.print("T:");
  if (isnan(tempC)) lcd.print("--.-");
  else lcd.print(tempC, 1);

  lcd.print(" H:");
  if (isnan(humP)) lcd.print("--");
  else lcd.print(humP, 0);

  lcd.print("      ");

  lcd.setCursor(0,1);
  lcd.print("A:");
  if (airVal < 100) lcd.print(" ");
  if (airVal < 10)  lcd.print(" ");
  lcd.print(airVal);

  lcd.print(" L:");
  if (luxVal < 1000) lcd.print(" ");
  if (luxVal < 100)  lcd.print(" ");
  if (luxVal < 10)   lcd.print(" ");
  lcd.print(luxVal);

  lcd.print("   ");
}

// SD INIT
void sdInit() {
  pinMode(SD_CS_PIN, OUTPUT);
  sdReady = SD.begin(SD_CS_PIN);

  if (sdReady) {
    Serial.println("SD: OK");
    if (!SD.exists("log.csv")) {
      logFile = SD.open("log.csv", FILE_WRITE);
      if (logFile) {
        logFile.println("Time,Temperature(C),Humidity(%),Air,Lux");
        logFile.close();
      }
    }
  } else {
    Serial.println("SD: FAIL");
  }
}

// SD LOG (RTC time, seconds included)
void sdLogRTC() {
  if (!sdReady) return;

  logFile = SD.open("log.csv", FILE_WRITE);
  if (!logFile) {
    Serial.println("SD: open log.csv failed");
    sdReady = false;
    return;
  }

  DateTime t = rtc.now();

  // Time: YYYY.MM.DD HH:MM:SS
  logFile.print(t.year()); logFile.print(".");
  print2(logFile, t.month()); logFile.print(".");
  print2(logFile, t.day()); logFile.print(" ");
  print2(logFile, t.hour()); logFile.print(":");
  print2(logFile, t.minute()); logFile.print(":");
  print2(logFile, t.second()); logFile.print(",");

  // Temperature
  if (isnan(tempC)) logFile.print("NaN");
  else logFile.print(tempC, 1);
  logFile.print(",");

  // Humidity
  if (isnan(humP)) logFile.print("NaN");
  else logFile.print(humP, 0);
  logFile.print(",");

  // Air
  logFile.print(airVal);
  logFile.print(",");

  // Lux
  logFile.println(luxVal);

  logFile.close();
}

// ================= SETUP =================
void setup() {
  Serial.begin(9600);

  dht.begin();
  lcd.begin(16,2);

  pinMode(FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(LED_TEMP, OUTPUT);
  pinMode(LED_HUM, OUTPUT);
  pinMode(LED_AIR, OUTPUT);
  pinMode(LED_LUX, OUTPUT);

  noTone(BUZZER_PIN);
  fanSet(false);

  lcd.print("System Ready");
  delay(1000);
  lcd.clear();

  // =========== RTC INIT + AUTO SET ===========
  Wire.begin();
  if (!rtc.begin()) {
    Serial.println("RTC: FAIL");
  } else {
    Serial.println("RTC: OK");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  // SD init
  sdInit();

  bootMs = millis();
  lastLogMs = bootMs;
}

// ================= LOOP =================
void loop() {
  unsigned long now = millis();

  // ========= KEYPAD =========
  char k = keypad.getKey();
  if (k == 'A') { supAir  = true; latchAir  = false; }
  else if (k == '3') { supLux  = true; latchLux  = false; }
  else if (k == '2') { supTemp = true; latchTemp = false; }
  else if (k == '1') { supHum  = true; latchHum  = false; }

  // ============ SENSOR ============
  if (now - lastSensorMs >= SENSOR_PERIOD) {
    lastSensorMs = now;

    tempC  = dht.readTemperature();
    humP   = dht.readHumidity();
    airVal = analogRead(MQ135_PIN);
    luxVal = analogRead(LDR_PIN);

    // =========== TEMP ===========
    bool tempBad = (!isnan(tempC) && (tempC <= TEMP_BAD_LOW || tempC >= TEMP_BAD_HIGH));
    bool tempExtreme = (!isnan(tempC) && (tempC <= TEMP_EXT_LOW || tempC >= TEMP_EXT_HIGH));

    if (tempBad && !prevBadTemp) latchTemp = true;
    prevBadTemp = tempBad;

    if (!tempBad) supTemp = false;
    digitalWrite(LED_TEMP, (latchTemp && !supTemp) ? HIGH : LOW);

    if (!tempExtreme) buzzerArmedTemp = true;

    // =========== AIR ===========
    bool airBad = (airVal >= AIR_BAD_TH);
    bool airExtreme = (airVal >= AIR_EXT_TH);

    if (airBad && !prevBadAir) latchAir = true;
    prevBadAir = airBad;

    if (!airBad) supAir = false;
    digitalWrite(LED_AIR, (latchAir && !supAir) ? HIGH : LOW);

    fanSet(airExtreme);

    // =========== HUM ===========
    bool humBad = (!isnan(humP) && (humP >= HUM_BAD_HIGH || humP <= HUM_BAD_LOW));
    bool humExtreme = (!isnan(humP) && (humP >= HUM_EXT_HIGH || humP <= HUM_EXT_LOW));

    if (humBad && !prevBadHum) latchHum = true;
    prevBadHum = humBad;

    if (!humBad) supHum = false;
    digitalWrite(LED_HUM, (latchHum && !supHum) ? HIGH : LOW);

    if (!humExtreme) buzzerArmedHum = true;

    // =========== LIGHT ===========
    bool luxBad = (luxVal < LUX_BAD_TH);

    if (luxBad && !prevBadLux) latchLux = true;
    prevBadLux = luxBad;

    if (!luxBad) supLux = false;
    digitalWrite(LED_LUX, (latchLux && !supLux) ? HIGH : LOW);

    // =========== BUZZER TRIGGER ===========
    if (!buzzerActive) {
      if (tempExtreme && buzzerArmedTemp) {
        buzzerStart(now);
        buzzerArmedTemp = false;
      }
      else if (humExtreme && buzzerArmedHum) {
        buzzerStart(now);
        buzzerArmedHum = false;
      }
    }
  }

  buzzerUpdate(now);

  // ===== FAN & LCD =====
  if (fanOn && !lcdSuppressed) {
    lcd.clear();
    lcd.noDisplay();
    lcdSuppressed = true;
  }
  if (!fanOn && lcdSuppressed) {
    lcdReboot();
    lcdSuppressed = false;
  }

  if (!fanOn && (now - lastLcdMs >= LCD_PERIOD)) {
    lastLcdMs = now;
    lcdPrint();
  }

  // SERIAL
  if (now - lastSerialMs >= SERIAL_PERIOD) {
    lastSerialMs = now;

    Serial.print("Temp: ");
    if (isnan(tempC)) Serial.print("NaN");
    else Serial.print(tempC);

    Serial.print(" C | Hum: ");
    if (isnan(humP)) Serial.print("NaN");
    else Serial.print(humP);

    Serial.print(" % | Air: ");
    Serial.print(airVal);

    Serial.print(" | Lux: ");
    Serial.println(luxVal);
  }

  // =========== SD LOGGING ===========
  if ((now - bootMs) >= LOG_START_DELAY) {
    if (now - lastLogMs >= LOG_PERIOD) {
      lastLogMs = now;
      sdLogRTC();
    }
  }
}
