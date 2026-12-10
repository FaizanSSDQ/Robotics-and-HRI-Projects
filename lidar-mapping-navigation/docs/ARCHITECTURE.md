# Architecture

![Data flow](img/system.png)

## Files

| File | What it does |
|---|---|
| `mapnav/world.py` | simulated rooms (wall segments), LiDAR ray casting with range noise |
| `mapnav/grid.py` | occupancy grid (log-odds), likelihood field, ROS-format map export |
| `mapnav/matcher.py` | scan-to-map matching, coarse then fine brute-force search |
| `mapnav/planner.py` | A* on the grown map, line-of-sight smoothing, "is my path blocked?" |
| `mapnav/robot.py` | diff-drive motion, odometry with drift, pure-pursuit follower |
| `mapnav/navigator.py` | the loop that ties them together (used by the simulator and `run.py`) |
| `mapnav/sim.py` | the simulator and the map-quality measure |
| `mapnav/rplidar.py`, `mapnav/base.py` | RPLIDAR A1 driver, serial link to the diff-drive base |
| `run.py` | the program on the robot |

## The loop

Every 50 ms the navigator gets the odometry increment from the base and moves its pose
estimate by it. When a new scan arrives (about 5 per second):

1. **Match.** Try poses within ±10 cm and ±3° of the estimate, put the scan's end points on
   the map, and score how close they fall to walls. Coarse grid first (2 cm, 0.5°), then a fine
   one (1 cm, 0.2°) around the best coarse pose. The best pose becomes the new estimate.
   If the score is low (most points fall where the map has nothing yet), keep the odometry.
2. **Map.** Add the scan to the occupancy grid at the corrected pose: cells along each beam
   become more likely free, the cell at its end more likely occupied.
3. **Check the path.** If the path now crosses a wall, replan right away.

Every 2 s, or after step 3, A* plans a new path from the estimate to the goal. Unknown cells
count as free, so the robot heads into space it has not seen and replans when walls appear.
Pure pursuit follows the path.

## Design choices, and why

- **Odometry first, LiDAR second.** The base's EKF pose (encoders + gyro, project #6) is good
  over a few metres but drifts over a tour. Scan matching only has to correct small errors,
  so a small brute-force window is enough. No particle filter and no graph optimisation: that
  keeps the code short enough to read in one sitting.
- **Likelihood field, not raw cells.** Each map cell scores by its distance to the nearest wall
  cell (a Gaussian of 1 cell width), and the score is interpolated between cells. With raw
  cells the score is flat inside a cell and the pose can slide by half a cell unnoticed.
- **Coarse then fine search.** With only the 2 cm / 0.5° grid, the heading settled 0.3–0.8°
  off on average; the map grew slightly crooked and the position error stayed at 5–8 cm on
  average, up to 15 cm, on the 8-goal tour. The fine second pass brings it to 2 cm (worst
  4.4 cm) and the heading error to 0.15°. It costs about 30 ms per scan on a PC.
- **Walls grown by 22 cm.** The robot body has a 15 cm radius. With only 3 cm margin, pure
  pursuit cut a door corner to 5 mm. With 7 cm, the closest pass in all 23 simulated runs was
  19 cm from a wall.
- **Grid not aligned with the walls.** In the simulator the walls sit on whole metres. A cell
  holds every end point that falls into it, so the map puts a wall at the cell's centre; how
  far that is from the real wall depends on where the wall cuts the cell. Matching a scan
  against a map built from true poses (16 test poses):

  | Walls lie on... | Mean error | Worst |
  |---|---|---|
  | cell boundaries (grid origin at a whole metre) | 1.6 cm | 2.2 cm |
  | a quarter cell in (the default) | 1.2 cm | 2.2 cm |
  | cell centres | 0.4 cm | 1.0 cm |

  The default is the middle case on purpose: real walls never line up with the grid, and the
  best case would flatter the results. A 2.5 cm grid brings the quarter-cell case to 0.8 cm,
  but matching takes over twice as long and A* has four times as many cells to search.

## Limits

See [HARDWARE.md](HARDWARE.md#what-the-simulation-leaves-out): no motion during a scan in the
simulator, no loop closure, glass and moving people.
