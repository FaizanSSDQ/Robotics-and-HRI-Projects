# Architecture

## Pieces

| File | What it does |
|---|---|
| `ros2_ws/src/px4_mission/px4_mission/trajectory.py` | Minimum-snap polynomials (7th order, continuous to snap), time allocation, `dedupe`, `subdivide` |
| `.../geofence.py` | Cylinder + altitude band; checks a sampled plan with a margin, and the live position |
| `.../mission_node.py` | ROS 2 node: the offboard state machine and the 50 Hz set-point stream |
| `sim/px4_emu.py` | PX4-like emulator: offboard rules, arming, failsafes, position controller with PX4 default gains, point-mass vehicle, wind |
| `tests/fake_ros.py` | Minimal rclpy, px4_msgs and std_msgs, with a topic bus, so the node and emulator run on a PC without ROS |
| `tests/harness.py` | Runs node + emulator together: physics 250 Hz, position 50 Hz, status 10 Hz |
| `tools/run_experiments.py` | The README tables (`results/*.csv`) |

## Minimum snap

For each axis and fixed segment times, the polynomial coefficients minimise the integral of
squared snap subject to: pass through every waypoint, start and end at rest (velocity,
acceleration, jerk zero), derivatives 1 to 4 continuous at inner waypoints. That is a quadratic
program with equality constraints only, so one KKT solve gives the answer
(`[2Q Aᵀ; A 0][c; λ] = [0; b]`). `test_is_the_minimum` checks that any feasible change to the
coefficients raises the cost.

Times: a trapezoidal profile per segment gives the ratios; then all times are scaled by one
factor `s`. Scaling time by `s` leaves the path unchanged and divides velocity by `s` and
acceleration by `s²`, so `s` follows from one evaluation and the tightest limit ends up exactly
met.

Two details that cost me time:

- A first version stretched times in a loop; mission duration then jumped by up to 5 s between
  runs because 2 cm of position noise changed which iteration stopped.
- The takeoff point and a first waypoint straight above home make a ~2 cm segment whose
  direction is noise, and the whole curve bends to it. `dedupe` drops points closer than 0.3 m.

## Offboard handshake

PX4 refuses offboard mode unless `OffboardControlMode` is already arriving, and fails over when
it stops for `COM_OF_LOSS_T` (1 s by default). So the node:

1. streams a hold set-point for 1 s (`STREAM`);
2. sends `VEHICLE_CMD_DO_SET_MODE` (param1 = 1, param2 = 6: custom main mode offboard) and
   `VEHICLE_CMD_COMPONENT_ARM_DISARM` (param1 = 1), repeating once a second until
   `vehicle_status` shows armed and `nav_state` 14, or 5 s pass (`ABORTED`);
3. keeps streaming at 50 Hz for the whole flight.

Unused set-point fields are NaN, which PX4 reads as "not commanded". Timestamps are in
microseconds.

## Who decides

PX4 always has the last word. If `nav_state` leaves offboard for any reason (its own failsafe,
the pilot, a ground station) the node goes to `YIELDED` and stops sending. The node's own checks
are a second layer: geofence breach or a stale position topic → `VEHICLE_CMD_NAV_LAND`. In the
tests a full position loss is caught by the emulated PX4 first (it has no position either); the
node's 0.5 s timeout matters when only the ROS side of the link fails.
