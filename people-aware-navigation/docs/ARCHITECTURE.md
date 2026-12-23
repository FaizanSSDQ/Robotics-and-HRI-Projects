# Architecture

```
RPLIDAR scan ──► detect.py ──► track.py ──► social.py ──► Follower (#9) ──► base (#6)
   │             legs → people   Kalman, IDs   cost + yield     v, w
   │                  │
   │       person beams removed
   ▼                  ▼
 #9 Navigator: scan matching on the static map → pose
```

Everything reused from [lidar-mapping-navigation](../https://github.com/FaizanSSDQ/Robotics-and-HRI-Projects/tree/main/lidar-mapping-navigation)
(#9): the occupancy grid, scan matcher, A*, path follower and the RPLIDAR driver. This project adds
the four files in `socialnav/` and the simulator.

## 1. Leg detection (`detect.py`)

- The static map is made **with nobody in it**. Cells within 10 cm of a mapped wall are
  "background".
- A scan is cut into segments wherever two neighbouring ranges jump by more than 12 cm.
- Segments whose points are all off the background and that are at most 30 cm wide are leg
  candidates. Two candidates within 45 cm are one person (two legs); a single candidate also
  counts (one leg hidden, or trousers that join).
- The beams that hit people are returned as a mask, so #9's scan matcher and map ignore them.

## 2. Tracking (`track.py`)

- One constant-velocity Kalman filter per person (state x, y, vx, vy).
- Each scan: predict all tracks, then greedy nearest-neighbour matching within a 0.6 m gate.
- A track is "confirmed" after 3 hits and dropped after 1 s without one. Only confirmed tracks
  go to the planner, so a single chair leg does not make the robot swerve.

## 3. Planning (`social.py`)

Both modes block a 0.45 m circle around each tracked person and use #9's A* with its wall cost.
The **social** mode adds:

| Part | What it does |
|---|---|
| Personal-space cost | Gaussian around each person, longer in front (0.5 m + 0.8 s × speed) than behind (0.45 m), and wider on the side the robot should not pass on (0.75 m vs 0.45 m). Standing people get a round one. |
| Prediction | The same shape at the person's position in 1 s (weight 0.6) and 2 s (0.3). |
| Keep right / left | Keep-right: pass on the person's left, so their right side is wider. `--keep left` mirrors it. |
| Slowing down | Speed scales down from 100 % at 1.5 m to 30 % at 0.5 m from the nearest person. |
| Yielding | If someone is walking towards the robot and their straight-line path passes within 0.9 m in the next 3 s, the robot stands still until they are past. |

Both modes stop when a person is within 0.55 m and within 60° ahead (status `waiting`). That is the
safety rule, not part of the comparison.

The path is replanned every 0.5 s. Smoothing (#9's shortcutting) may not cut through cells with a
social cost above 1, or the bend around a person would be straightened away.

## 4. Simulator (`people.py`, `sim.py`)

- People are a **social-force model**: attraction to their next goal, repulsion from other
  people, the robot and walls, and a keep-right habit (they veer 15° right when someone walks
  towards them within 3 m).
- The LiDAR sees each person as two leg circles (6 cm radius, 20 cm apart) that swing as they
  walk. Scans use the same 360-beam model as #9.
- The robot has a perfect pose in the simulator; detection, tracking and planning run exactly as
  on the robot.
- Measures per run:
  - minimum distance to anyone;
  - time spent within 0.45 m (intimate zone) and 1.2 m (personal zone);
  - time the robot was in a person's way;
  - extra time the people needed compared with the same run without the robot;
  - the passing side in head-on passes.

## Scenarios

| Scenario | Map | People | Robot |
|---|---|---|---|
| corridor | 14 × 2.4 m | 2 walking towards the robot, 1 overtaking | end to end |
| crossing | plus-shaped junction | 3 crossing the robot's path at 14–30 s | straight through |
| office | #9's office | 4 walking between rooms (routes from A*) | 3 goals in turn |

Each scenario runs with 20 seeds. The seed sets start times, start and end points across the corridor, and walking speeds (0.9–1.3 m/s; 0.8–1.2 m/s in the office).
