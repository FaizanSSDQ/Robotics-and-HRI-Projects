# Hardware

Not built yet. This is the parts list the simulation parameters were chosen for, and the
checklist for the first power-up.

## Parts

| Part | Suggested | Notes |
|---|---|---|
| MCU | any ESP32-S3 board (e.g. ESP32-S3-DevKitC-1) | dual core needed: control on core 1, BLE on core 0 |
| IMU | BMI270 breakout | I2C at 1 MHz; mount it near the axle and square to the body |
| Motors | 2 × JGA25-370 class, ~280 rpm at 7.4 V, with Hall encoders | the model assumes 0.28 N·m stall and 29 rad/s no-load at the wheel |
| Wheels | 68 mm | radius goes in menuconfig in micrometres (34000) |
| Motor driver | DRV8833 | 1.5 A RMS per channel. Check your motors' stall current at 7.4 V: if it is above about 2 A, use a larger driver. |
| Battery | 2S Li-ion (18650 × 2), with protection board | 6.4 V cut-off in firmware; the protection board is the real safety |
| Divider | 100 kΩ / 33 kΩ into GPIO1 (ADC1 channel 0) | 8.4 V → 2.08 V at the pin |
| Regulator | 5 V buck for the board | motors run from the battery directly |
| Switch | in series with the battery | also the emergency stop |

Encoder resolution: counts per wheel revolution = 4 × encoder pulses × gear ratio. For example,
11 pulses with a 1:34 gearbox gives 1496. The tests use 1400.

## Wiring (menuconfig defaults)

| Signal | GPIO |
|---|---|
| IMU SDA / SCL | 8 / 9 (2.2 kΩ pull-ups to 3.3 V) |
| Left motor IN1 / IN2 | 4 / 5 |
| Right motor IN1 / IN2 | 6 / 7 |
| DRV8833 nSLEEP | 15 (low = motors off) |
| Left encoder A / B | 10 / 11 |
| Right encoder A / B | 12 / 13 |
| Battery divider | 1 |

The encoder outputs are 5 V on many motors: power the Hall sensors from 3.3 V if they accept it,
or add a divider.

## Bring-up checklist

Do these with the wheels off the ground (robot on its back, or on a stand), in order. Each step
uses the log on `idf.py monitor` or `tools/tune_ble.py watch`.

1. **IMU frame.** Hold the robot upright: pitch ≈ 0. Lean it forward: pitch goes **positive**.
   If not, fix the forward/up axis choices in menuconfig.
2. **Gyro sign.** Tilt it forward quickly: the pitch rate is positive at the same moment.
3. **Balance point.** Find the angle where it balances by hand. Put it in *Balance point trim* so
   that this angle reads 0.
4. **Encoders.** Turn each wheel by hand in the forward direction: its count goes up. Do one full
   turn: the count changes by the configured counts per revolution. Invert in menuconfig if needed.
5. **Motors.** With the controller disarmed, briefly send a small drive command from a test
   build. Each wheel turns forward for a positive command. Invert in menuconfig if needed.
6. **Battery.** Compare the reading with a multimeter. Adjust the divider ratio.
7. **Turning.** A positive turn command and a positive gyro yaw rate must agree (counter-clockwise
   seen from above). If they do not, the yaw loop will fight the command.
8. **First balance.** Hold it upright over a soft surface, still, for one second. Start with the
   PID defaults, then tune live: kd first (stop the shaking), then kp, then the speed loop.
9. **Measure and redesign.** Weigh the robot and find its centre of mass by balancing it on a
   ruler edge. Run `tools/lqr_design.py --M ... --l ... --c` and try LQR.
10. **Log a shove.** `tune_ble.py watch --csv` while giving a light, repeatable push (a pendulum
   striker works). Compare with the simulated figure.