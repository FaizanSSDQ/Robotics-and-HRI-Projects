# Hardware

## Parts

| Part | Use | Notes |
|---|---|---|
| Nordic nRF52840 DK | arm band MCU, Bluetooth LE | a small nRF52840 board (e.g. a Feather or XIAO form factor) makes the band wearable later |
| Bosch BMI270 breakout | 6-axis IMU in the band | I²C, 3.0 V |
| Elastic strap or wrist sleeve | holds the IMU on the forearm | the IMU must not slide: angles come from its orientation |
| ESP32 DevKitC or ESP32-S3-DevKitC-1 | companion robot | classic ESP32 or S3; both have BLE |
| SSD1306 OLED 128 × 64, I²C | robot face | 0.96" or 1.3" |
| 2 × SG90 micro servos | head (nod / tilt) and arm (wave / cheer) | separate 5 V supply recommended |
| Passive buzzer | chimes and beeps | a passive buzzer, so tones can change pitch |
| 5 V supply, 1 A | servos | share GND with the ESP32 |

## Arm band wiring (nRF52840 DK)

| BMI270 | DK |
|---|---|
| VDD, VDDIO | VDD (3.0 V) |
| GND | GND |
| SDA | P0.26 |
| SCL | P0.27 |
| SDO | GND (address 0x68) |
| CS | VDD (I²C mode) |

DK buttons: **1** capture the rest pose, **2** start / stop a set with the default exercise.
DK LEDs: **1** advertising (blink) / connected, **2** rest pose captured, **3** set running (toggles per repetition).

### Placement

| Exercise | Band position | Rest pose |
|---|---|---|
| Elbow flexion | forearm, just below the elbow | forearm resting on the table, palm up |
| Shoulder flexion (forward raise) | upper arm | arm hanging by the side |
| Shoulder abduction (side raise) | upper arm | arm hanging by the side |

The angle is measured as the change of the gravity direction from the rest pose, so the band
may sit at any rotation on the arm. It works for movements about a horizontal axis, which
covers these three exercises. A movement about a vertical axis (for example turning the
forearm in and out while it hangs down) is not visible to gravity and would need the gyro alone.

## Companion robot wiring

| Signal | ESP32 DevKitC | ESP32-S3-DevKitC-1 |
|---|---|---|
| OLED SDA | GPIO 21 | GPIO 8 |
| OLED SCL | GPIO 22 | GPIO 9 |
| Head servo signal | GPIO 18 | GPIO 4 |
| Arm servo signal | GPIO 19 | GPIO 5 |
| Buzzer (+) | GPIO 25 | GPIO 6 |
| Start / stop | BOOT button (GPIO 0) | BOOT button (GPIO 0) |

Servos: red to the 5 V supply, brown / black to GND (shared with the ESP32), orange to the signal pin.

### A simple body

- **Head:** the OLED glued into a small box (cardboard or 3D printed). The box sits on the horn of the head servo, so a nod or tilt moves the face.
- **Arm:** a lolly stick or a printed arm on the second servo, at the side of the body.
- **Size:** about 12 cm tall, with the face at the person's eye level on the table.
- Rest positions are set in `config.h` (`HEAD_REST`, `ARM_REST`). Every gesture is an offset from them.
