# stress-focus-analyzer-stm32
A real-time embedded device that measures stress level and focus score using multi-sensor fusion.
Built using STM32F103C8T6, SSD1306 OLED, and KY-series sensors.

* Features

Real-time Stress Index (0–100)
Real-time Focus Score (0–100)
Heart-rate monitoring (KY-039)
Noise level analysis (KY-037)
Motion/shock detection (KY-002)
Temperature monitoring (KY-013)
OLED user interface
RGB LED emotion indicator
Buzzer alert for high stress
Fully digital, low-power STM32 design

* Hardware Used

STM32F103C8T6 (Blue Pill)
SSD1306 OLED (I2C)
KY-039 Heartbeat sensor
KY-037 Sound sensor
KY-002 Shock sensor
KY-013 Temperature sensor
Buzzer
RGB LED
Jump wires, breadboard

* How It Works
Each sensor contributes to a weighted score:

Parameter	Effect on Stress
Heart Rate ↑	Stress ↑
Noise ↑	Stress ↑
Shock Detected	Stress ↑
Temperature ↑	Stress ↑

* Final formula:

Stress = (HeartScore + NoiseScore + TempScore + ShockScore) / 4
Focus = 100 - Stress

OLED shows both values in real time.

* Code

The main Arduino-compatible STM32 code is in
/code/stress_focus_analyzer.ino

🛠️ Setup & Upload

Install STM32 Arduino Core
Use ST-Link upload method
Clock: 72 MHz (external crystal)
Display address: 0x3C
Upload using Arduino IDE

