# List of electronic components

This page lists the electronic hardware of the flight computer.

*Values followed by an asterisk (\*) need to be checked on the actual board.*

| Component | Quantity | Role |
| --- | :---: | --- |
| Arduino Nano | 1 | Main board, runs the flight program |
| BMP388 barometer | 1 | Measures the altitude and detects the highest point |
| MPU-6050 accelerometer and gyroscope | 1 | Detects liftoff |
| SD card module | 1 | Intended to record the flight, not yet used by the program |
| SG90 servo | 1 | Releases the parachute |
| SFM-27 active buzzer\* | 1 | Sound signal and helps find the rocket |
| RGB LED | 1 | Indicates the state of the rocket |
| Red LED | 1 | On as long as the parachute is armed |
| 220 Ω resistor\* | 4 | Limit the current: one for the red LED, three for the RGB LED |
| L7805 regulator | 1 | Converts the battery's 9 V to 5 V |
| Screw terminal block, 3 terminals | 1 | Wire connection |
| Screw terminal block, 2 terminals | 2 | Wire connection |
| PBS-33B button\* | 1 | Power-on |
| 9 V battery (6LR61) | 1 | Power supply |
| 9 V battery clip connector | 1 | Battery connection |

## Photos of the assembly

![Board seen from above, with the Arduino Nano, the two sensors, the LEDs and the terminal blocks](../../images/electronics-development/photo-board-top.jpeg)

*Top of the board: the Arduino Nano, the MPU-6050, the BMP388, the two LEDs and the screw terminal blocks.*

![Board seen from below, with the SD card module and the regulator](../../images/electronics-development/photo-board-bottom.jpeg)

*Bottom of the board: the SD card module and the L7805 regulator.*

[Watch the video of the board](../../images/electronics-development/video-board-both-sides.mp4), filmed before the SD card module was installed.

---

[Back to README](../../README.md)
