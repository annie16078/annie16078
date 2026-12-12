Arduino 환경 모니터링 시스템
===================

온도와 습도, 공기질 센서값, 주변 밝기를 한 장치에서 확인할 수 있도록 구성한 메카트로닉스 프로젝트입니다. Arduino Mega가 센서값을 읽어 LCD에 표시하고, 어느 항목이 설정 범위를 벗어났는지 개별 LED로 알려줍니다.

![Arduino Mega에 센서와 LCD, 키패드를 연결한 Fritzing 배선도](./arduino-breadboard.png)

[Arduino 스케치](./MECH_Project.ino) · [Fritzing 배선 파일 다운로드 (.fzz)](https://github.com/annie16078/annie16078/raw/refs/heads/main/arduino-environment-monitor/Mech_Project_Fritz.fzz)

## 주요 부품 연결

스케치에서 사용하는 신호 핀을 요약했습니다. 전체 배선은 위 파일을 Fritzing에서 열면 볼 수 있습니다.

| 부품 | Arduino Mega 핀 |
| --- | --- |
| DHT11 온습도 센서 | D2 |
| 광저항 · MQ-135 공기질 센서 | A0 · A1 |
| 팬 제어 · 부저 | D6 · D7 |
| LCD | D22–D27 |
| 키패드 | 행 D30–D33, 열 D34–D37 |
| 온도 · 습도 · 공기질 · 밝기 경보 LED | 각각 D40–D43 |
| SD 카드 칩 선택(CS) | D53 |

## 측정에서 제어까지

DHT11로 온도와 습도를 읽고 MQ-135와 광저항의 아날로그 출력을 확인합니다. 온도나 습도가 극단값에 도달하면 부저가 울리고, MQ-135 값이 두 번째 경보 기준에 도달하면 팬이 작동합니다. 공기질과 밝기는 센서의 원시 측정값을 기준으로 판단합니다.

DS3231 실시간 시계에서 날짜와 시각을 읽어 5분 간격으로 SD 카드의 `log.csv`에 기록하도록 구현했습니다. 회로도는 Fritzing에서, 스케치는 Arduino IDE에서 열 수 있습니다.

<details>
<summary>English summary</summary>

An Arduino Mega monitors temperature, humidity, air-sensor output and ambient light. Separate indicators identify the channel that triggered an alert. High air-sensor readings switch on a fan, while a real-time clock timestamps measurements for logging to an SD card.

</details>
