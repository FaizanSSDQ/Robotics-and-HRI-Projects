# Hardware

## Parts

| Part | Notes |
|---|---|
| Seeed Studio XIAO ESP32S3 Sense | camera board with 8 MB PSRAM. Other ESP32-S3 camera boards work after editing `camera_hw.c` and the pin menu |
| 2 × N20 gear motors (6 V, 200–300 rpm) with wheels, 1 caster | small 2WD base, about 12 cm track |
| DRV8833 dual H-bridge | logic at 3.3 V, motors from the battery |
| 3 × SG90 servos | pan, tilt, hand (a small card or 3D-printed hand on the horn) |
| RCWL-1601 or HC-SR04P ultrasonic sensor | runs at 3.3 V; a 5 V HC-SR04 needs a divider on ECHO |
| LED + 330 Ω | hand / online light, next to the hand |
| Push button | the instructor's button, on top of the robot |
| 2S Li-ion (7.4 V) + 5 V 3 A buck converter | 5 V for servos and the XIAO; the motors run from 5 V too |

## Wiring (defaults, change in `menuconfig`)

| Signal | XIAO pin | GPIO |
|---|---|---|
| DRV8833 AIN1 / AIN2 (left) | D0 / D1 | 1 / 2 |
| DRV8833 BIN1 / BIN2 (right) | D2 / D3 | 3 / 4 |
| Pan servo | D4 | 5 |
| Tilt servo | D5 | 6 |
| Hand servo | D8 | 7 |
| Ultrasonic TRIG | D9 | 8 |
| Ultrasonic ECHO | D10 | 9 |
| Light | D6 | 43 |
| Button (to GND, internal pull-up) | D7 | 44 |

The DRV8833 `nSLEEP` pin goes to 3.3 V. All grounds are common. Put 470 µF across the 5 V servo
rail, and 100 nF across each motor's terminals.

## Mechanics

- Camera head on the pan/tilt bracket, about 25–30 cm above the bench, close to the eye height
  of a seated student looking at a bench.
- The hand on the right side, visible from the front. At 150° it should point clearly upward.
- The ultrasonic sensor low at the front, angled slightly down, so it sees boards and cables on
  the bench, not only walls.

## Bring-up

1. `idf.py monitor`: the console prints the IP address. The light flashes briefly every 2 s (no student connected).
2. Open `http://<ip>/`, enter the key: the light stays on and the telemetry updates.
3. Click the presets and the video; save presets with `S k` from the browser console (`ws.send('S 1')`) after pointing the head.
4. Raise the hand from the page: the light blinks. A short press on the robot answers it.
5. Drive slowly toward a book. The robot must slow from 40 cm and stop at about 15 cm.
6. Unplug the ultrasonic sensor: forward speed drops to 40 %.
7. Close the browser tab while driving: the robot stops within half a second.
