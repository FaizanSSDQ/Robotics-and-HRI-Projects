# Architecture

![System](img/system.png)

## The control loop (1 kHz, core 1 of the ESP32-S3)

```
BMI270 ──► fc_att ──► fc_mode ──► fc_ctrl ──► mixer ──► PWM ×4
gyro, acc   attitude   arming,      angle P →    roll/pitch
            (Mahony)   failsafe     rate PID     first, then yaw
                          ▲
            MAVLink MANUAL_CONTROL (sticks, arm)
```

`fc_step()` in `core/fc.c` runs these in order. The firmware, the tests and the SITL program
all call it, so the code that is tested is the code that flies.

| File | What it does | Main numbers |
|---|---|---|
| `fc_att.c` | Mahony filter on the quaternion. Gyro bias measured at boot; accelerometer low-passed at 20 Hz and used only within ±5 % of 1 g | kp 1.0 on the ground, 0.2 armed; ki only while disarmed |
| `fc_mode.c` | Arming checks; failsafe descent on a vertical speed estimated from the accelerometer; land and crash detection | link timeout 0.5 s, descent 0.4 m/s, crash = tilt > 70° for 0.3 s |
| `fc_ctrl.c` | Angle P (quaternion error) → rate PID per axis. D acts on the gyro, not the error, through its own low-pass; the integrator freezes while the mixer is saturated on that axis | angle kp 7 /s, rate kp 0.03, ki 0.2, kd 0.0008, D low-pass 60 Hz |
| `fc_ctrl.c` (mixer) | Quad X, PX4 motor order. Roll and pitch get room first, by moving the collective thrust; yaw gets what is left. Output is √thrust, because thrust grows with the square of motor speed | idle 4 % |
| `fc_mav.c` | MAVLink v2 framing and CRC for HEARTBEAT, ATTITUDE and MANUAL_CONTROL | checked byte for byte against pymavlink |

## Frames

The flight controller uses the aerospace convention, which is also MAVLink's:

- body FRD: x forward, y right, z down;
- world NED: north, east, down.

At rest, level, the accelerometer reads (0, 0, −9.81). ROS uses FLU/ENU (REP 103), so the
bridge converts:

```
q_enu_flu = q(NED→ENU) · q_ned_frd · q(FLU→FRD)
```

Roll keeps its sign. Pitch and yaw rate change sign, and yaw is offset by 90°. Mixing these up
is the classic bug, so `tests/test_bridge.py` checks each case.

## Why these choices (from the simulator)

All the numbers below are from `build/test_core`.

1. **Gyro bias at boot, ki only on the ground.**
   - In hover the accelerometer hardly sees tilt: thrust points along body z whether the quad is
     level or not. Rotor drag is the only hint.
   - So learning a 1°/s bias in flight takes about 15 s, and the quad leans and drifts meanwhile.
     Without boot calibration: 7.3° RMS tilt error and 4.7 m/s drift after 30 s, against 0.34° RMS.
2. **Small kp in flight (0.2).** Two opposite effects (`docs/img/tradeoffs.png`):
   - During a hard manoeuvre, and while slowing down afterwards through drag, the accelerometer
     reads acceleration as tilt. A large kp follows it: 21° error at kp 5.
   - A small kp cannot follow gyro drift: 13.5° after 20 s at kp 0.01, with 0.5°/s drift.
   - 0.2 has the smallest worst case, about 3°. A velocity sensor is the real fix, which is
     project #16.
3. **Accelerometer low-pass.**
   - Vibration on two axes at once leaves a bias after the vector is normalised: 0.46° against
     0.34° RMS at kp 0.2, and 1–2° at kp 0.4.
   - The BMI270's own filter helps on the real sensor; this low-pass is cheap insurance on top.
4. **Priority mixer.** At full throttle with full roll and yaw, clipping each motor separately
   gives yaw but loses roll: 270 ms to reach the roll and 2° overshoot, against 203 ms and none.
   The priority mixer gives up yaw instead. That is the right trade: losing yaw does not crash
   a quad, losing roll can.
5. **D low-pass at 60 Hz.**
   - Motor command jitter grows almost linearly with the cut-off.
   - Rise time hardly changes above 45 Hz (150 vs 148 ms).
   - On the real frame, the right value depends on the measured vibration spectrum
     (HARDWARE.md, test 3).

## Link and failsafe

- The ROS 2 bridge sends MANUAL_CONTROL at 50 Hz while `/joy` is fresh, and nothing otherwise.
- The flight controller treats 0.5 s without a packet as a lost link:
  - **hover thrust learnt** (at least 1 s of level, unaccelerated flight): level, no yaw,
    descend;
  - **otherwise:** motors off at once. It would fall anyway, and a quad that just took off is
    low.
- **Descent:** a PI loop on the vertical speed estimated from the accelerometer (leaky integral,
  bias learnt in hover).
- **Land detection:** on the ground the quad cannot sink, so the loop keeps lowering the thrust.
  Thrust below 60 % of hover for 0.4 s means landed, and it disarms.
- The simulator's ground is a spring and damper, so the touchdown shows in the accelerometer as
  on a real floor. With an ideal ground that stops the quad instantly, the land detector never
  fired. That was found in testing.
