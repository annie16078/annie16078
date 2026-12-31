# Arduino indoor environment monitor

Four of us built a small monitor that shows temperature, humidity, light and gas sensor readings on one LCD. I connected the sensors to an Arduino Mega 2560 and wrote the code for the warnings, fan and SD card log.

The gas warning LED can be on while the fan is still. As the MQ-135 reading rises, the LED comes on at 150 and the fan starts at 300. In the revised sketch, the fan stays on until the reading falls to 290 or below. The gap keeps a reading hovering around 300 from switching the fan on and off. These are raw sensor counts, and 290 is a provisional setting for the next hardware test.

[Current sketch](./MECH_Project.ino) · [Fritzing file](./Mech_Project_Fritz.fzz) · [Earlier sketch](https://github.com/annie16078/annie16078/blob/671bf343ac5fd0740e33ebd768dd3bddb2f41d0f/arduino-environment-monitor/MECH_Project.ino)

![Project wiring diagram showing the Arduino Mega, sensors, LCD and keypad](./arduino-breadboard.png)

## What happened when the monitor restarted

Whenever the board restarted, the original sketch reset the clock to the time I’d compiled the code. After a restart, two samples taken hours apart could end up with the same timestamp. The sketch now leaves the time on the clock chip alone.

I revisited the implementation to improve timestamp handling, sensor data logging and error handling.

| Issue | Change to the sketch |
| --- | --- |
| The clock reset at startup, and the sketch tried to read it even if initialisation failed. | Keep the time set on the DS3231. If a connection, power, timeout or date check fails, leave `Time` blank and write `RTC_OK=0`. |
| The sketch labelled a raw light reading as lux. | Record light and gas sensor readings as `Light_ADC` and `MQ135_ADC`. Both are uncalibrated analogue inputs. |
| Polling every 0.5 s could repeat a previous DHT11 reading. | Read the DHT11 every 2 s and the analogue inputs every 0.5 s. Record missing temperature or humidity as `NaN` and keep the previous alarm state. |
| The startup comment disagreed with the logging schedule. A file error could interrupt logging. | Attempt the first write 5 minutes after setup, then every 5 minutes. After a detected open or write failure, retry SD initialisation at the next interval. |
| The fan could switch repeatedly near a single threshold. | Turn it on at an MQ-135 reading of 300 or above and off at 290 or below. Between those values, leave it in its previous state. |

## Checks on the revised code

I compiled the sketch for the Mega 2560 and used simulated inputs to check clock failure and recovery, the first scheduled save, missing readings, SD errors, alarm acknowledgement and fan switching. The revised code still needs a test on the board, particularly to check the timestamps after a restart.

## Pin assignments in the sketch

The Fritzing diagram is a project reference. Check the connections against the sketch before wiring the board.

| Component | Arduino Mega 2560 pins |
| --- | --- |
| DHT11 temperature and humidity sensor | D2 |
| Photoresistor, MQ-135 gas sensor | A0, A1 |
| Fan control, buzzer | D6, D7 |
| DS3231 real-time clock | SDA D20, SCL D21 |
| LCD | D22–D27 |
| Keypad | rows D30–D33, columns D34–D37 |
| Temperature, humidity, air and light LEDs | D40–D43, respectively |
| SD card | MISO D50, MOSI D51, SCK D52, CS D53 |

## Setup and controls

1. Place `MECH_Project.ino` in a folder named `MECH_Project`. Open the sketch in the Arduino IDE and select Arduino Mega 2560. Open the wiring file in Fritzing.
2. I used Arduino AVR Boards 1.8.7, DHT sensor library 1.4.6, Adafruit Unified Sensor 1.1.15, RTClib 2.1.4, Adafruit BusIO 1.17.4, Keypad 3.1.1, LiquidCrystal 1.0.7, SD 1.3.0.
3. Set the DS3231 clock separately on first use or after a loss of clock power. Open the serial monitor at 9600 baud. On the LCD, `R` indicates a clock error and `S` an SD error. The display turns off while the fan runs.
4. The buzzer sounds for 2 seconds at the extreme temperature or humidity thresholds. Use `1` for humidity, `2` for temperature, `3` for light or `A` for air quality to clear the corresponding LED. These keys leave the buzzer running.

## Reading the log

The original file is `log.csv`. I gave the revised log a new name, `LOGV2.CSV`, so rows with different columns wouldn’t end up in the same file.

```csv
Time,RTC_OK,Uptime_ms,Temperature_C,Humidity_pct,MQ135_ADC,Light_ADC
```

At each five-minute interval the logger saves the latest readings. A short spike can trigger an alert and disappear before the next save, so you won’t necessarily find it in the file.

A blank `Time` with `RTC_OK=0` means the clock reading failed a check. If the SD card is working, the sensor readings still get saved. `Uptime_ms` tells you how far into that run the sample was taken and starts over on reboot.

A failed write can leave a gap. The logger tries again at the next interval without filling in the missing row. If the file ends halfway through a line, it stops appending. Back up the file and check the last line before resuming.

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## Arduino 실내 환경 모니터링 장치

네 명이 함께 만든 실내 환경 모니터입니다. 온도와 습도, 광저항과 가스 센서의 출력값을 LCD 한 화면에서 볼 수 있습니다. 저는 Arduino Mega 2560에 센서를 연결하고 경고등과 팬을 제어하는 코드, 측정값을 SD 카드에 저장하는 코드를 짰습니다.

가스 센서 경고등이 켜져도 팬은 한동안 멈춰 있을 수 있습니다. MQ-135 값이 올라갈 때 150부터 경고등이 켜지고, 300에 이르면 팬이 돌기 시작합니다. 코드를 다시 손보면서 팬을 끄는 기준은 290으로 낮춰 두었습니다. 값이 300 근처를 오갈 때마다 팬이 켜졌다 꺼지는 걸 막기 위해서입니다. 모두 센서에서 읽은 보정 전 값이고, 290은 실제 장치에서 확인할 시험용 설정입니다.

[현재 스케치](./MECH_Project.ino) · [Fritzing 배선 파일](./Mech_Project_Fritz.fzz) · [이전 스케치](https://github.com/annie16078/annie16078/blob/671bf343ac5fd0740e33ebd768dd3bddb2f41d0f/arduino-environment-monitor/MECH_Project.ino)

![Arduino Mega와 센서, LCD, 키패드를 연결한 프로젝트 배선도](./arduino-breadboard.png)

### 재부팅할 때마다 시각이 바뀐 이유

기존 코드를 다시 읽다가 눈에 들어온 건 시계를 맞추는 한 줄이었습니다. 보드에 전원이 들어올 때마다 시계가 코드를 컴파일한 시각으로 돌아가고 있었습니다. 몇 시간 간격을 두고 측정해도 중간에 보드를 껐다 켜면 같은 시각이 찍힐 수 있었던 셈입니다.

이 부분을 고치면서 센서값을 기록하는 방식과 시계나 SD 카드에 문제가 생겼을 때의 동작도 함께 손봤습니다.

| 기존 코드에서 발견한 문제 | 수정한 내용 |
| --- | --- |
| 부팅할 때마다 시각을 덮어쓰고, 초기화에 실패한 뒤에도 시계를 읽었습니다. | DS3231에 설정된 시각을 유지합니다. 연결 이상이나 전원 손실, 통신 시간 초과, 날짜 오류가 확인되면 `Time`을 비우고 `RTC_OK=0`을 기록합니다. |
| 광저항의 원시값에 조도 단위인 lux를 붙였습니다. | 광저항과 가스 센서의 출력값은 각각 `Light_ADC`와 `MQ135_ADC`로 기록합니다. 둘 다 보정 전 아날로그 입력값입니다. |
| 0.5초마다 온습도를 읽어 DHT11의 이전 측정값이 반복될 수 있었습니다. | 온습도는 2초, 아날로그 입력은 0.5초마다 읽습니다. 온습도 측정값이 없으면 `NaN`을 남기고 기존 경보 상태를 유지합니다. |
| 첫 저장 시점에 관한 주석이 실제 동작과 달랐고 파일 오류가 나면 기록이 끊길 수 있었습니다. | 초기화를 마친 뒤 5분부터 5분 간격으로 저장을 시도합니다. 파일을 열거나 쓰는 중에 오류가 감지되면 다음 저장 시점에 SD 카드를 다시 초기화합니다. |
| 측정값이 한 기준을 오갈 때마다 팬이 켜졌다 꺼질 수 있었습니다. | MQ-135 입력값이 300 이상이면 팬을 켜고 290 이하면 끕니다. 두 값 사이에서는 직전 상태를 유지합니다. |

### 수정한 코드의 검증 범위

Mega 2560용으로 코드를 컴파일한 뒤 가상 입력으로 시계 오류와 복구, 첫 저장 시점, 측정값 누락, SD 카드 오류, 경보 해제, 팬 전환을 확인했습니다. 수정한 코드는 아직 실제 장치에서 시험하지 못했습니다. 특히 보드를 껐다 켠 뒤에도 기록 시각이 올바르게 이어지는지 확인이 필요합니다.

### 코드에 지정한 핀 번호

Fritzing 배선도는 프로젝트 참고 자료입니다. 보드에 연결하기 전에 스케치에 지정한 핀과 실제 배선을 대조하세요.

| 부품 | Arduino Mega 2560 핀 |
| --- | --- |
| DHT11 온습도 센서 | D2 |
| 광저항, MQ-135 공기질 센서 | A0, A1 |
| 팬 제어, 부저 | D6, D7 |
| DS3231 실시간 시계 | SDA D20, SCL D21 |
| LCD | D22–D27 |
| 키패드 | 행 D30–D33, 열 D34–D37 |
| 온도, 습도, 공기질, 밝기 경보 LED | 각각 D40–D43 |
| SD 카드 | MISO D50, MOSI D51, SCK D52, CS D53 |

### 실행과 조작 방법

1. `MECH_Project` 폴더에 `MECH_Project.ino`를 넣고 Arduino IDE에서 엽니다. 보드는 Arduino Mega 2560을 선택합니다. 배선 파일은 Fritzing에서 열 수 있습니다.
2. 빌드에 사용한 버전은 Arduino AVR Boards 1.8.7, DHT sensor library 1.4.6, Adafruit Unified Sensor 1.1.15, RTClib 2.1.4, Adafruit BusIO 1.17.4, Keypad 3.1.1, LiquidCrystal 1.0.7, SD 1.3.0입니다.
3. 처음 사용하거나 시계 전원이 끊겼을 때는 DS3231의 시각을 따로 설정합니다. 시리얼 모니터는 9600 baud로 엽니다. LCD에 `R`이 뜨면 시계 오류, `S`가 뜨면 SD 카드 오류입니다. 팬이 도는 동안에는 LCD가 꺼집니다.
4. 온도나 습도가 부저에 설정된 상한 또는 하한에 이르면 2초간 소리가 납니다. 키패드에서 `1`은 습도, `2`는 온도, `3`은 밝기, `A`는 공기질 경보 LED를 끕니다. 키를 눌러도 부저는 멈추지 않습니다.

### 저장 파일 확인

처음 만든 `log.csv`와 새 파일은 열 구성이 다릅니다. 두 형식이 한 파일에 섞이지 않도록 수정한 코드에서는 `LOGV2.CSV`라는 이름으로 저장합니다.

```csv
Time,RTC_OK,Uptime_ms,Temperature_C,Humidity_pct,MQ135_ADC,Light_ADC
```

5분마다 한 줄씩, 저장 직전에 읽은 값이 들어갑니다. 잠깐 값이 튀어서 경고등이 켜졌다가 다음 저장 전에 정상으로 돌아오면 파일에서는 그 변화를 찾기 어렵습니다.

`Time`이 비어 있고 `RTC_OK`가 0이면 시계에서 읽은 값을 신뢰하기 어려운 경우입니다. SD 카드가 정상이면 센서값은 그대로 남습니다. 이때는 `Uptime_ms`를 보면 보드를 켠 지 몇 밀리초가 지났을 때의 값인지 알 수 있습니다. 보드를 다시 켜면 이 값은 0부터 시작합니다.

SD 카드에 쓰지 못한 행은 나중에 채워지지 않습니다. 다음 저장 시점에 다시 시도하지만, 마지막 행이 줄바꿈 없이 끝났다면 그 뒤에 데이터를 덧붙이지 않도록 해 두었습니다. 이 경우 파일을 백업하고 마지막 행을 확인한 뒤 기록을 재개하세요.

</details>
