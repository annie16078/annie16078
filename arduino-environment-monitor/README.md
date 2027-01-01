# Arduino indoor environment monitor

The gas warning light comes on, but the fan stays still. One of the things I enjoyed most about this mechatronics project was deciding when to alert someone and when to let the monitor take over.

An Arduino Mega 2560 takes readings from a DHT11, an MQ-135 and a photoresistor. The two-line LCD shows temperature and humidity on top, with gas and light readings underneath.

[Arduino sketch](./MECH_Project.ino) · [Fritzing wiring diagram](./Mech_Project_Fritz.fzz)

![Wiring for the Arduino Mega, sensors, display, fan and keypad](./arduino-breadboard.png)

## When the light comes on

At an MQ-135 reading of 150, the gas warning LED lights up. Pressing `A` on the keypad clears the light. If the reading reaches 300, the fan starts even if you’ve already acknowledged the warning. The display goes dark while the fan runs and comes back when it stops.

Each of the four readings has its own LED. The other keys are `1` for humidity, `2` for temperature and `3` for light. If the temperature or humidity reaches an extreme, the buzzer sounds for two seconds.

## Looking back at a reading

The C++ sketch saves a row to `log.csv` on the SD card every five minutes. Each row pairs the time from a DS3231 clock with the four readings. The columns labelled `Air` and `Lux` hold raw sensor values, so you can follow changes in the room without treating the numbers as gas concentrations or illuminance in lux.

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## Arduino 기반 실내 환경 모니터링 및 자동 환기 장치

가스 경고등은 켜졌는데 팬은 아직 돌지 않습니다. 이 메카트로닉스 과제에서 특히 재미있었던 부분은 언제 사용자에게 알리고, 언제 장치가 직접 환기를 시작할지 두 시점을 나눠 정하는 일이었습니다.

Arduino Mega 2560에 온습도 센서(DHT11), 가스 센서(MQ-135), 광저항을 연결했습니다. 두 줄짜리 LCD 윗줄에는 온도와 습도가, 아랫줄에는 가스 센서와 광저항의 측정값이 뜹니다.

[Arduino 제어 코드](./MECH_Project.ino) · [Fritzing 배선도](./Mech_Project_Fritz.fzz)

### 경고등이 켜지면

가스 센서값이 150에 이르면 경고등이 켜집니다. 키패드에서 `A`를 누르면 경고등은 꺼지지만, 그 뒤에도 값이 계속 올라 300에 이르면 팬이 자동으로 돌아갑니다. 팬이 도는 동안에는 LCD가 잠시 꺼졌다가 팬이 멈추면 다시 켜집니다.

네 가지 측정값마다 경고등이 하나씩 있습니다. 습도는 `1`, 온도는 `2`, 밝기는 `3`을 눌러 경고를 확인할 수 있습니다. 온도나 습도가 지나치게 높거나 낮을 때는 2초 동안 경보음도 울립니다.

### 지나간 측정값을 다시 보려면

C++로 작성한 스케치가 5분마다 시계 모듈(DS3231)에서 읽은 시각과 네 가지 측정값을 SD 카드의 `log.csv`에 한 줄씩 남깁니다. `Air`와 `Lux` 열에는 센서에서 읽은 값이 그대로 들어갑니다. 실내 환경이 어떻게 달라졌는지 살펴볼 때 쓰는 값으로, 가스 농도나 조도(lx)로 환산한 수치는 아닙니다.

</details>
