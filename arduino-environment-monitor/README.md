# Arduino 환경 모니터링 시스템

네 명이 함께 만든 실내 환경 모니터링 장치입니다. 저는 하드웨어 구성과 Arduino 제어 코드를 맡았습니다. 온도와 습도, 공기질 센서 출력과 주변 밝기를 한 화면에서 확인하고, 기준을 벗어난 항목은 개별 LED로 구분할 수 있습니다.

[현재 스케치](./MECH_Project.ino) · [Fritzing 배선 파일](./Mech_Project_Fritz.fzz) · [이전 스케치](https://github.com/annie16078/annie16078/blob/671bf343ac5fd0740e33ebd768dd3bddb2f41d0f/arduino-environment-monitor/MECH_Project.ino)

![Arduino Mega에 센서, LCD, 키패드를 연결한 Fritzing 배선도](./arduino-breadboard.png)

## 이전 코드에서 고친 점

기록된 데이터를 다시 확인하려면 장치를 껐다 켠 뒤에도 측정 시각을 믿을 수 있어야 합니다. 이전 코드는 부팅할 때마다 시계를 컴파일 시각으로 되돌렸습니다. 그 부분을 고치면서 측정값이 없거나 저장에 실패했을 때의 동작도 검토했습니다.

| 항목 | 이전 동작 | 변경한 동작 |
| --- | --- | --- |
| 시각 | 재부팅 시 시계를 덮어쓰고 초기화에 실패해도 시각을 읽었습니다. | 설정한 시각을 유지합니다. 시계 연결, 전원 손실, 통신 시간 초과 또는 날짜 검사에서 문제가 확인되면 시각을 비우고 `RTC_OK=0`으로 기록합니다. |
| 센서값 | 광저항의 원시값에 Lux라는 단위를 붙였습니다. | 밝기와 공기질은 `Light_ADC`, `MQ135_ADC`로 구분합니다. 두 값 모두 보정 전 아날로그 입력값입니다. |
| 측정 주기 | 모든 센서를 0.5초마다 읽어 온습도 센서의 이전 값이 반복될 수 있었습니다. | 온습도는 2초, 아날로그 입력은 0.5초 간격으로 읽습니다. 온습도 결측은 `NaN`으로 남기고 기존 경보 상태를 유지합니다. |
| SD 기록 | 첫 저장 지연에 관한 주석과 코드가 달랐고 파일 열기에 실패하면 기록이 중단됐습니다. | 초기화 후 5분부터 5분마다 기록을 시도합니다. 열기·쓰기 오류가 감지되면 다음 주기에 SD 카드를 다시 초기화합니다. |
| 팬 제어 | 한 기준값을 오갈 때 팬이 반복해서 켜지고 꺼질 수 있었습니다. | MQ-135 입력이 300 이상이면 켜고, 290 이하이면 끕니다. 두 값 사이에서는 직전 상태를 유지합니다. |

<details>
<summary>English summary and changes</summary>

I worked on the hardware and Arduino code for a four-person project. The monitor reads temperature, humidity, ambient light and an air sensor. It controls a fan and alerts the user when readings cross preset thresholds.

I revisited the implementation to improve timestamp handling, sensor data logging and error handling.

- The original sketch reset the clock to the build time on every restart. The revised sketch preserves the clock and leaves the timestamp blank when the clock check fails.
- The log now identifies raw ADC readings and missing temperature or humidity samples. The DHT11 is read every two seconds.
- The logger retries SD initialisation at the next five-minute interval after a detected failure. It stops appending if the last row is incomplete.
- Separate fan thresholds reduce repeated switching near the original cut-off. The new thresholds still need testing on the physical device.

The revised sketch compiled for the Arduino Mega 2560 and passed software checks with simulated inputs. I have not tested this revision on the physical prototype.

</details>

## 주요 부품 연결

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

## 실행과 기록

1. `MECH_Project` 폴더 안에 `MECH_Project.ino`를 두고 Arduino IDE에서 엽니다. 배선 파일은 Fritzing에서 열 수 있습니다.
2. Arduino Mega 2560을 선택합니다. 빌드에 사용한 버전은 Arduino AVR Boards 1.8.7, DHT sensor library 1.4.6, Adafruit Unified Sensor 1.1.15, RTClib 2.1.4, Adafruit BusIO 1.17.4, Keypad 3.1.1, LiquidCrystal 1.0.7, SD 1.3.0입니다.
3. 처음 사용하거나 시계 전원이 끊겼다면 DS3231 시각을 별도로 설정합니다. 시리얼 모니터는 9600 baud로 엽니다. LCD의 `R`은 시계 오류, `S`는 SD 카드 오류입니다. 팬 작동 중에는 기존 설계대로 LCD 표시를 끕니다.
4. 온습도가 경보 한계를 넘으면 부저가 2초간 울립니다. 키패드의 `1`은 습도, `2`는 온도, `3`은 밝기, `A`는 공기질 LED를 끕니다. 키 입력으로 부저가 정지하지는 않습니다.

기존 `log.csv`와 구분해 `LOGV2.CSV`에 다음 열을 씁니다.

```csv
Time,RTC_OK,Uptime_ms,Temperature_C,Humidity_pct,MQ135_ADC,Light_ADC
```

`Uptime_ms`는 보드를 켠 뒤 경과한 밀리초입니다. 기록에 실패한 구간은 소급해서 채우지 않습니다. 마지막 행에 줄바꿈이 없으면 추가 기록을 중단하므로 카드를 백업하고 불완전한 행을 확인해야 합니다.

## 검증 범위

Mega 2560용 컴파일과 링크를 확인했습니다. 가상 입력을 사용해 시계 오류와 복구, 첫 기록 시점, 센서 결측, SD 카드 오류, 경보 해제, 팬 전환 등을 검사했습니다. 실제 보드에서 재부팅 전후의 시각, SD 카드 저장 결과와 팬 전환 기준은 추가 확인이 필요합니다. 팬을 끄는 기준 290은 시험용 설정입니다.
