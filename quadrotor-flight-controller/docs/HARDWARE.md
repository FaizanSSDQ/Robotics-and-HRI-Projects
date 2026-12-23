# Hardware

**Not built yet.** These are the parts the firmware is written for, and the measurements to
make before the first flight. Every model number in `tests/quad_sim.c` is an estimate for this
class of quad, so the gains will need retuning.

## Parts

| Part | Suggested | Notes |
|---|---|---|
| Frame | 65–100 mm brushed micro frame (3D printed, or a "micro whoop" style frame with prop guards) | guards: it will be flown indoors and crashed |
| Motors | 4 × 8520 coreless brushed, 2 CW + 2 CCW | about 25 g thrust each with 55 mm props on 1S |
| Props | 55 mm, 2 CW + 2 CCW | prop direction must match the motor |
| MCU | ESP32-S3 module (e.g. ESP32-S3-WROOM-1 on a small carrier, or an S3 "super mini" board) | Wi-Fi access point, 1 kHz loop |
| IMU | BMI270 breakout, I2C at 1 MHz (2.2 kΩ pull-ups) | mount it near the centre, on foam tape, axes along the arms or along the body (set in menuconfig) |
| Motor drivers | 4 × AO3400 (or SI2302) N-MOSFET, low-side, 10 kΩ gate pull-down, 100 Ω gate resistor | logic-level gate: fully on at 3.3 V |
| Flyback | 4 × SS14 Schottky across each motor | without them the MOSFETs die |
| Battery | 1S LiPo 300–450 mAh, 30C+ | 3.0 V under load is the floor; brushed motors sag the cell a lot |
| Regulator | 3.3 V LDO with low dropout (e.g. a 500 mA one with ≤ 200 mV dropout), 470 µF + 10 µF at the input | motors pull the cell to ~3.4 V; a plain AMS1117 browns out |
| Battery sense | 100 k / 100 k divider to an ADC1 pin | ratio 2.0 in menuconfig |

Total about 45 g with a 350 mAh cell, which is the mass the simulator uses.

## Build and flash

```bash
cd firmware
git clone https://github.com/boschsensortec/BMI270_SensorAPI components/bmi270/BMI270_SensorAPI
idf.py set-target esp32s3
idf.py menuconfig      # Quadrotor: pins, IMU axes, Wi-Fi name and password
idf.py build flash monitor
```

The firmware is written against ESP-IDF 5.3 (I2C master driver, LEDC, esp_adc, esp_wifi) and has
**not been compiled yet**: ESP-IDF is not installed on the machine it was written on. Expect small
API fixes on the first build.

## Before the first flight (props OFF until step 5)

1. **IMU axes.**
   - Watch the log and `/fc/imu` in RViz (fixed frame `map`).
   - Tilt the nose up: pitch must go up, and in RViz the nose must rise.
   - Roll right: the right side goes down. If not, fix the axes in menuconfig.
2. **Motor order and direction.** With the quad disarmed, there is no motor test command yet.
   Arm with props off and the throttle low, then tilt the quad by hand:
   - tilting the right side down must speed up the right motors (m0 front right,
     m3 rear right);
   - check each motor spins the way its prop needs (m0 and m1 counter-clockwise from above).
3. **Vibration.**
   - Log the gyro at 1 kHz with the motors at hover speed (quad held down, props on, safely
     clamped). The simulator assumed 0.1 rad/s per motor.
   - If the real noise is much higher, soft-mount the IMU better before touching the D cut-off.
4. **Thrust stand.** Put the quad upside down on a kitchen scale, step the throttle 0.3–1.0,
   and read the thrust. This gives `tmax` and the curve shape; the mixer assumes thrust ∝ duty².
5. **Tethered hover.** Tie it to a heavy base with two strings, about 30 cm long, and hover.
   - Tune the rate loop first: roll and pitch kp, then kd, then ki.
   - Then the angle kp.
   - Note the hover throttle the FC learns (log): it should be near 45 %.
6. **Failsafe.**
   - Tethered, then low over a soft floor: switch the gamepad off.
   - It must level, sink and disarm on landing. With the link lost on the ground, it must
     disarm at once.
7. **Loop timing.** The log prints control loop overruns; there should be none. If there are,
   the I2C read is the first suspect (move the IMU to SPI).

## What the simulator leaves out

- Battery sag: thrust falls as the cell empties, so the learnt hover thrust drifts up.
- Prop wash and ground effect near the floor.
- Motor-to-motor differences beyond the vibration frequencies.
- Wi-Fi latency spikes: the access point can stall for tens of ms; the 0.5 s link timeout allows
  for this.
- Bent props and loose motors, which change the vibration completely.
