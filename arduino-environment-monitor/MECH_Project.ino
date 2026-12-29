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
#define LED_LIGHT  43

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
const int FAN_ON_ADC = 300;
const int FAN_OFF_ADC = 290; // Example dead band, pending tests with the fan connected.

// HUMIDITY
const int HUM_BAD_LOW  = 30;
const int HUM_BAD_HIGH = 60;
const int HUM_EXT_LOW  = 20;
const int HUM_EXT_HIGH = 80;

// LIGHT
const int LIGHT_BAD_TH = 400;

// BUZZER
const unsigned int BUZZ_FREQ = 1200;
const unsigned long BUZZ_DURATION = 2000UL;

const int SD_CS_PIN = 53;
const char LOG_NAME[] = "LOGV2.CSV"; // Keep the earlier log.csv schema separate.
const char HEADER[] = "Time,RTC_OK,Uptime_ms,Temperature_C,Humidity_pct,MQ135_ADC,Light_ADC";
const unsigned long LOG_PERIOD = 300000UL;
const unsigned long DHT_PERIOD = 2000UL;
const unsigned long ANALOG_PERIOD = 500UL;
const unsigned long SERIAL_PERIOD = 5000UL;
unsigned long lastLogAttemptMs, lastDhtMs, lastAnalogMs, lastSerialMs;

float tempC = NAN, humP = NAN;
int airADC = 0, lightADC = 0;
bool fanOn = false;
bool sdReady = false;
bool rtcReady = false;

// Acknowledge each LED separately. Only a new excursion can relatch it.
struct Alarm {
  byte pin;
  char key;
  bool active;
  bool latched;

  void update(bool bad) {
    if (bad && !active) latched = true;
    active = bad;
    digitalWrite(pin, latched ? HIGH : LOW);
  }

  void acknowledge(char k) {
    if (k == key) {
      latched = false;
      digitalWrite(pin, LOW);
    }
  }
};

Alarm temperature = {LED_TEMP, '2', false, false};
Alarm humidity = {LED_HUM, '1', false, false};
Alarm air = {LED_AIR, 'A', false, false};
Alarm light = {LED_LIGHT, '3', false, false};

bool buzzerActive = false, tempArmed = true, humArmed = true;
unsigned long buzzStartMs;

void updateBuzzer(unsigned long now) {
  if (buzzerActive && now - buzzStartMs >= BUZZ_DURATION) {
    noTone(BUZZER_PIN);
    buzzerActive = false;
  }

  bool hotOrCold = tempC <= TEMP_EXT_LOW || tempC >= TEMP_EXT_HIGH;
  bool wetOrDry = humP <= HUM_EXT_LOW || humP >= HUM_EXT_HIGH;
  if (!isnan(tempC) && !hotOrCold) tempArmed = true;
  if (!isnan(humP) && !wetOrDry) humArmed = true;
  if (buzzerActive) return;

  if (hotOrCold && tempArmed) tempArmed = false;
  else if (wetOrDry && humArmed) humArmed = false;
  else return;

  tone(BUZZER_PIN, BUZZ_FREQ);
  buzzStartMs = now;
  buzzerActive = true;
}

void sampleDht() {
  tempC = dht.readTemperature();
  humP = dht.readHumidity();
  // Missing data must not clear an active alarm or rearm the buzzer.
  if (!isnan(tempC)) temperature.update(tempC <= TEMP_BAD_LOW || tempC >= TEMP_BAD_HIGH);
  if (!isnan(humP)) humidity.update(humP <= HUM_BAD_LOW || humP >= HUM_BAD_HIGH);
  if (isnan(tempC) || isnan(humP)) Serial.println(F("DHT: missing reading"));
}

void sampleAnalog() {
  airADC = analogRead(MQ135_PIN);
  lightADC = analogRead(LDR_PIN);
  air.update(airADC >= AIR_BAD_TH);
  light.update(lightADC < LIGHT_BAD_TH);

  // Retain the original display workaround, but only switch on a transition.
  if (!fanOn && airADC >= FAN_ON_ADC) {
    fanOn = true;
    lcd.noDisplay();
    digitalWrite(FAN_PIN, HIGH);
  } else if (fanOn && airADC <= FAN_OFF_ADC) {
    fanOn = false;
    digitalWrite(FAN_PIN, LOW);
    lcd.begin(16, 2);
    lcd.display();
  }
}

void lcdPrint() {
  lcd.setCursor(0, 0);
  lcd.print(F("T:"));
  if (isnan(tempC)) lcd.print(F("--.-"));
  else lcd.print(tempC, 1);
  lcd.print(F(" H:"));
  if (isnan(humP)) lcd.print(F("--"));
  else lcd.print(humP, 0);
  lcd.print(F("    "));
  lcd.setCursor(14, 0);
  lcd.print(rtcReady ? ' ' : 'R');
  lcd.print(sdReady ? ' ' : 'S');

  lcd.setCursor(0, 1);
  lcd.print(F("A:"));
  lcd.print(airADC);
  lcd.print(F(" L:"));
  lcd.print(lightADC);
  lcd.print(F("      "));
}

// The DS3231 is set separately. Never reset it to the firmware's build time.
bool readClock(DateTime &t) {
  Wire.clearWireTimeoutFlag();
  Wire.beginTransmission(0x68);
  if (Wire.endTransmission() != 0) return false;
  if (!rtcReady && !rtc.begin()) return false;
  if (rtc.lostPower() || Wire.getWireTimeoutFlag()) return false;
  t = rtc.now();
  return !Wire.getWireTimeoutFlag() && t.month() >= 1 && t.month() <= 12 && t.isValid();
}

bool writeLog(unsigned long now) {
  DateTime t;
  rtcReady = readClock(t);
  if (!rtcReady) Serial.println(F("RTC: no valid timestamp"));

  if (!sdReady && !SD.begin(SD_CS_PIN)) return false;
  File file = SD.open(LOG_NAME, FILE_WRITE);
  if (!file) return false;

  if (file.size() == 0) {
    if (file.println(HEADER) != sizeof(HEADER) + 1 || file.getWriteError()) {
      file.close();
      return false;
    }
  } else {
    // Do not silently append to a partial line after a failed write.
    if (!file.seek(file.size() - 1) || file.read() != '\n') {
      Serial.println(F("SD: inspect incomplete CSV before resuming"));
      file.close();
      return false;
    }
  }

  if (rtcReady) {
    char stamp[] = "YYYY-MM-DDThh:mm:ss";
    file.print(t.toString(stamp));
  }
  file.print(rtcReady ? F(",1,") : F(",0,"));
  file.print(now);
  file.print(',');
  if (isnan(tempC)) file.print(F("NaN"));
  else file.print(tempC, 1);
  file.print(',');
  if (isnan(humP)) file.print(F("NaN"));
  else file.print(humP, 0);
  file.print(',');
  file.print(airADC);
  file.print(',');
  file.println(lightADC);
  file.flush();
  bool ok = !file.getWriteError();
  file.close();
  return ok;
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_TEMP, OUTPUT);
  pinMode(LED_HUM, OUTPUT);
  pinMode(LED_AIR, OUTPUT);
  pinMode(LED_LIGHT, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
  pinMode(SD_CS_PIN, OUTPUT);

  lcd.begin(16, 2);
  lcd.print(F("Checking devices"));
  dht.begin();
  Wire.begin();
  Wire.setWireTimeout(25000UL, true);
  DateTime t;
  rtcReady = readClock(t);
  sdReady = SD.begin(SD_CS_PIN);
  Serial.println(rtcReady ? F("RTC: OK") : F("RTC: missing or unset"));
  Serial.println(sdReady ? F("SD: initialised") : F("SD: initialisation failed"));
  lcd.clear();

  lastLogAttemptMs = lastSerialMs = millis();
  lastDhtMs = lastLogAttemptMs - DHT_PERIOD;
  lastAnalogMs = lastLogAttemptMs - ANALOG_PERIOD;
}

void loop() {
  unsigned long now = millis();
  char k = keypad.getKey();
  temperature.acknowledge(k);
  humidity.acknowledge(k);
  air.acknowledge(k);
  light.acknowledge(k);

  if (now - lastDhtMs >= DHT_PERIOD) {
    lastDhtMs = now;
    sampleDht();
  }
  if (now - lastAnalogMs >= ANALOG_PERIOD) {
    lastAnalogMs = now;
    sampleAnalog();
    if (!fanOn) lcdPrint();
  }
  updateBuzzer(now);

  // First attempt five minutes after setup. Retry a failed SD card next cycle.
  if (now - lastLogAttemptMs >= LOG_PERIOD) {
    lastLogAttemptMs = now;
    sdReady = writeLog(now);
    Serial.println(sdReady ? F("SD: row written") : F("SD: log failed, retry next interval"));
  }

  if (now - lastSerialMs >= SERIAL_PERIOD) {
    lastSerialMs = now;
    Serial.print(F("Temp_C: "));
    Serial.print(tempC, 1);
    Serial.print(F(" Humidity_pct: "));
    Serial.print(humP, 0);
    Serial.print(F(" MQ135_ADC: "));
    Serial.print(airADC);
    Serial.print(F(" Light_ADC: "));
    Serial.print(lightADC);
    Serial.print(F(" RTC_OK: "));
    Serial.print(rtcReady);
    Serial.print(F(" SD_ready: "));
    Serial.println(sdReady);
  }
}
