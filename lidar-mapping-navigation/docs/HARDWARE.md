# Hardware

Not built yet. The parts the software was written for, and the measurements to make on the
real robot.

## Parts

| Part | Suggested | Notes |
|---|---|---|
| LiDAR | Slamtec RPLIDAR A1M8 (12 m, 5.5 scans/s) with its USB adapter | on top, in the middle, nothing above the scan plane |
| Computer | Raspberry Pi 4 or 5 | the same Pi as the stop-sign robot (#7) works |
| Robot base | the [differential-drive robot](../../diff-drive-ekf-robot/docs/HARDWARE.md), project #6 | one USB cable; its EKF pose is the odometry here |
| Power | 5 V / 3 A (Pi 4) or 5 A (Pi 5) buck from the base's 2S battery | the LiDAR motor runs from the Pi's USB |

## Setup

1. `python3 -m venv .venv && . .venv/bin/activate && pip install -r requirements.txt`.
2. Plug in the LiDAR (`/dev/ttyUSB0`) and the base (`/dev/ttyACM0`).
3. Find the mounting angle: put a box straight in front of the robot, run
   `python3 run.py --lidar /dev/ttyUSB0 --map-only --out test`, stop it after a few seconds
   and look at `test.pgm`: the box must be on the +x side of the start. If it is not, pass
   `--mount-offset` (degrees) until it is.

## Tests on the floor

1. **Mapping by hand.** Push the robot (base off) slowly around two rooms and back with
   `--map-only`. Check the map: straight walls, doors where they are, the start room lining
   up with itself at the end. The matcher has to work without odometry here, so push slowly
   (under 0.4 m/s; the search window is ±10 cm per scan).
2. **Accuracy.** Tape a cross on the floor. Drive a tour of 4–6 goals that ends on the cross and
   measure with a tape how far the robot really stopped from it. Compare with the position the
   robot reports. Five runs with scan matching, five with odometry only
   (`--no-matching`). In the simulation the 36 m tour ends 0.4 cm off with scan matching and 55 cm off without.
3. **Blocked door.** Map the flat, then close a door the robot already knows and send it to the
   other side. It should stop at the door, see the wall, and take the other way.
4. **Timing on the Pi.** Log how long `on_scan` and `plan` take. On a PC (Python, numpy)
   matching takes about 30 ms per scan, the map update 1 ms and one A* plan 50–70 ms. A Pi 4 is
   several times slower; if a scan takes longer than the 0.18 s between scans, use every 3rd beam
   (`beam_stride=3`) or raise `replan_s`.

## What the simulation leaves out

- **Motion during a scan.** One revolution takes 0.18 s; at 0.25 m/s the robot moves 4.5 cm
  during it. The simulator takes every scan at a single pose. If the walls look doubled at
  speed, de-skew the scan with the odometry or drive slower while mapping.
- **Glass, mirrors and black surfaces** give no return or a wrong one.
- **People and chairs** move. The log-odds clamp lets the map forget them, slowly.
- **No loop closure.** The map is built in one pass. In a large building, small heading errors
  add up and a corridor seen again after a long loop may not line up. For one flat it does not
  matter much; for more, a real SLAM package (slam_toolbox) is the next step.
