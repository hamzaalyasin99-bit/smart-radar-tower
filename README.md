# Smart Radar Tower | Ultrasonic Object Detection

An educational Arduino Uno R3 prototype that visualizes ultrasonic distance measurements across a 180° sweep using a servo-mounted HC-SR04 sensor, an SSD1306 OLED and a USB-connected browser dashboard.

Developed as a collaborative academic prototype involving Electrical, Computer, and Industrial Engineering students. This repository documents the shared build without including student identifiers.

![Assembled prototype](media/finished/prototype-tower.png)

## Engineering highlights

- Ultrasonic time-of-flight measurement and servo scanning.
- Three-state distance classification with visual and audible indicators.
- Local OLED display and serial telemetry at 9600 baud.
- Browser-based visualization with a simulated demo mode, mirrored scan and expanded near-range display.
- Laser-cut tower housing and a 3D-printed sensor mount.

## Operation

| Valid distance | State | Green LED | Red LED | Buzzer | Scanning |
| --- | --- | --- | --- | --- | --- |
| 2–9 cm | DANGER | Off | On | On | Pauses |
| 10–50 cm | WARNING | Off | On | Off | Continues or resumes after three consecutive non-danger readings |
| 51–250 cm | SAFE | On | Off | Off | Continues or resumes after three consecutive non-danger readings |
| Invalid/no echo | SAFE (firmware default) | On | Off | Off | Continues or resumes after three consecutive non-danger readings |

After a valid distance below 10 cm, the servo pauses. It resumes after three consecutive readings outside the danger state (including invalid/no-echo readings). While paused, the LED and buzzer still reflect the latest reading.

An invalid/no-echo reading is **not** proof that the surroundings are safe. The prototype is educational and is not a protective or certified safety device.

## Dashboard evidence

These are cropped photographs of the actual USB-connected browser interface; the numeric readings have not been altered. The radial scale is intentionally nonlinear near the origin.

| Warning (17 cm) | Danger (5 cm) | Safe status (no valid echo) |
| --- | --- | --- |
| ![Warning](media/dashboard/dashboard-warning-17cm.png) | ![Danger](media/dashboard/dashboard-danger-5cm.png) | ![Safe status](media/dashboard/dashboard-safe-no-echo.png) |

![OLED local display](media/dashboard/oled-safe-scanning.png)

## Hardware and connections

| Module | Arduino Uno pin |
| --- | --- |
| HC-SR04 TRIG | D8 |
| HC-SR04 ECHO | D9 |
| Servo signal | D10 |
| Buzzer signal | D11 |
| Red LED | D12 |
| Green LED | D13 |
| SSD1306 OLED SDA | A4 |
| SSD1306 OLED SCL | A5 |

Use appropriate power and common ground, current-limiting resistors for LEDs, and a suitable driver if required by the load. Check the actual specifications before applying power.

![Internal wiring](media/assembly/internal-wiring.png)

## Prototype development gallery

| Assembly & wiring | Assembly detail |
| --- | --- |
| ![Open tower](media/assembly/internal-wiring.png) | ![Arduino connections](media/assembly/arduino-wiring-detail.png) |

| Bench testing: green indicator | Bench testing: obstruction and red indicator |
| --- | --- |
| ![Bench green indicator](media/testing/bench-test-green-indicator.png) | ![Obstacle test red indicator](media/testing/obstacle-test-red-indicator.png) |

| Completed tower | Completed tower with red indicator |
| --- | --- |
| ![Assembled prototype](media/finished/prototype-tower.png) | ![Assembled red indicator](media/finished/prototype-red-indicator.png) |

These photos document the build and visual indicator operation; they are not quantified distance-accuracy tests.

## Run the project

1. Open [RadarUno.ino](firmware/RadarUno/RadarUno.ino) in Arduino IDE, select Arduino Uno, and install the Servo and U8g2 libraries.
2. Upload the sketch to the connected prototype after confirming the wiring.
3. Open [Radar.html](dashboard/Radar.html) in a desktop browser supporting Web Serial, such as Chrome. If the browser blocks local-file serial access, serve the page via localhost.
4. Close Serial Monitor or Serial Plotter; click Connect Arduino and choose the port. The dashboard uses 9600 baud.
5. Without hardware, click Try demo to view clearly marked simulated readings.

## Verification and limitations

The photographs show the prototype and dashboard operating. The source is the final version supplied in the original project conversation, with the 10 cm and 50 cm state thresholds agreed there, and the latest saved browser dashboard. No independent physical calibration or measured accuracy trial has been conducted for this repository. The 2–250 cm accepted range is a firmware limit, not a performance guarantee. Sensor errors, mounting, reflectivity, angle and supply quality can affect results.

Personal information was excluded. Photos were cropped and re-encoded to remove private paths, taskbar details and image metadata. The original report and uncropped photos are not included.
