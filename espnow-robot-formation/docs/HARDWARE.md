# Hardware

Not built yet. What the software was written for, how to set up a run, and what to measure.

## Robots

Each robot is a [differential-drive robot](../../diff-drive-ekf-robot/docs/HARDWARE.md):
ESP32-S3, BMI270, two N20 encoder motors, DRV8833, 2S battery. Build and calibrate each one
first with project #6's bring-up: wheel radius, gyro spin test and a square test. Every robot
in a team needs its own calibration, because differences between robots become formation
error.

Use boards with an external antenna connector, or keep the PCB antenna clear of motors and the
battery. The radio sits 5 cm above a floor full of metal.

## Configuration (menuconfig, per robot)

| Setting | Leader | Followers |
|---|---|---|
| Formation → Robot id | 0 | 1, 2, 3 |
| Formation → Team | the same for all | |
| Formation → Wi-Fi channel | the same for all; pick a quiet one | |
| Formation → Start formation | the same for all | |
| Formation → Slot spacing | 400 mm | |

## Start marks

The shared frame comes from where the robots stand at power-up. Mark the floor: the leader at
(0, 0) facing +x. Follower k stands with its look-ahead point (10 cm in front of the axle) on
its slot of the start formation. For the default wedge with 0.4 m spacing, the axle centres
are:

| Robot | x (m) | y (m) |
|---|---|---|
| 0, leader | 0 | 0 |
| 1 | −0.50 | +0.40 |
| 2 | −0.50 | −0.40 |
| 3 | −0.90 | +0.80 |

Everything must face +x. Power on, keep still for 2 s while the gyro bias is learnt, then
`tools/team.py status`.

## Tests on the floor

1. **Radio.** Leader on the bench, followers around the room: `status` shows each follower
   heard within 100 ms. `?` on each robot shows `rx_bad` and `dropped` staying at 0.
2. **Hold.** `square --side 1.5 --laps 1` with the team. Mark where each robot stops. The
   distances between marks show the true formation error at the end. The CSV shows the error
   as the robots see it.
3. **Two laps.** The same with `--laps 2`. Expect the believed error to stay small while the
   true error grows, as in the simulation. Record by how much.
4. **Radio loss.** Unplug the leader's antenna, or shield it with a metal tin, for a second
   mid-run. The followers must stand still and then rejoin.
5. **Blocked follower.** Hold a follower by hand for 4 s. The leader must slow down and wait.
6. **Formation changes.** `form line`, `form column` while moving. Watch the closest passes.
7. **Scattered start.** Power the followers on at their marks, then push them on their wheels to
   anywhere nearby, facing anywhere. Their encoders and gyros track the move; lifting them would
   not. Then send `G` to the leader without a path. They must assemble without touching.

Put the measured numbers next to the simulated ones in the README.