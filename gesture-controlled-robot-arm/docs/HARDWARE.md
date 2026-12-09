# Hardware

Not built yet. Parts the design assumes, wiring, and the first bring-up.

## Parts

| Part | Suggested | Notes |
|---|---|---|
| Strap MCU | nRF52840 DK (bench) | for a wearable: a small nRF52840 module board and a LiPo |
| IMU | BMI270 breakout | I2C at 400 kHz; mount it flat on the back of the hand, x toward the fingers |
| Arm MCU | ESP32 DevKit (ESP32-WROOM-32) | BLE central plus the 50 Hz loop |
| Servo driver | PCA9685 16-channel board | 50 Hz pulses; servo power on its V+ terminal |
| Servos | 4 × MG996R (base, shoulder, elbow) / MG90S (wrist), 1 × MG90S (gripper) | any 180° hobby servos |
| Arm frame | 4-DOF arm with links of about 105 / 100 mm and 90 mm from wrist to tip | different lengths: change `ga_geom_default()` |
| Servo supply | 5-6 V, at least 5 A | never from the ESP32's 5 V pin: servo stalls brown it out |

## Wiring

**Strap** (nRF52840 DK, as in `band/boards/nrf52840dk_nrf52840.overlay`):

| BMI270 | DK |
|---|---|
| VDD | VDD (3.0 V) |
| GND | GND |
| SDA / SCL | P0.26 / P0.27 |
| SDO | GND (address 0x68) |
| CS | VDD (selects I2C) |

Button 1 = clutch, Button 2 = home. On a wearable, put the clutch where the thumb rests.

**Arm** (`arm/gesture_arm/config.h`):

| Signal | ESP32 |
|---|---|
| PCA9685 SDA / SCL | GPIO 21 / 22 |
| PCA9685 channels 0-3 | base, shoulder, elbow, wrist |
| PCA9685 channel 4 | gripper |
| Grounds | ESP32, PCA9685 and the servo supply share one ground |

## Bring-up

1. **Strap alone.** Flash it, open the log. Hold the hand still: the offset counter goes up.
   Point the fingers up: pitch goes positive. Turn the hand left: yaw goes up. Twist clockwise
   seen from behind the hand: roll goes up. If not, rotate the axes in `imu_read()` in
   `band/src/main.c`.
2. **Tap threshold.** Watch the log while waving hard, then while double-tapping. The threshold
   (`TAP_G`) must sit between the two. Note both values: they belong in the README in place of
   the simulated ones.
3. **PCA9685 clock.** `pulse 0 1500`, then measure the pulse width. Correct `PCA_OSC_HZ` until
   it reads 1500 µs.
4. **Servo calibration, one joint at a time, horn off.** Use `pulse <ch> <us>` to find the pulse
   for a known joint angle. Shoulder: horizontal = 0°. Elbow: straight = 0°. Fill in
   `JOINT_AT_1500_DEG` and `JOINT_DIR`. Then fit the horns.
5. **Gripper.** Find the pulse at which the fingers just meet. Set `GRIPPER_CLOSED_US` there, not
   tighter: a servo pushing against a stop heats up.
6. **Demo.** `demo` runs a gentle built-in hand motion through the same mapping. Check the
   directions and that the tool stays above the table.
7. **With the strap.** Release the clutch, then press and hold it. Move slowly first. Try the
   edges: the arm should slide along them, not stop dead.
8. **Measure.** Log `status` while doing a pick-and-place task, and time it. Compare the
   mapping gains. This is the start of the usability evaluation.