# Architecture

## Pieces

| File | What it does |
|---|---|
| `ros2_ws/src/flow_ekf/flow_ekf/ekf.py` | The filter: `predict`, `update_range` (gate, terrain steps), `update_flow` (gyro compensation, quality-based noise) |
| `.../ekf_node.py` | ROS 2 node: `/imu`, `/range`, `/optical_flow` → `/odom`, TF, `/diagnostics` |
| `ros2_ws/src/flow_msgs` | `OpticalFlow.msg`: raw rates + quality (ROS 2 has no standard flow message) |
| `sim/indoor_sim.py` | Vehicle, room (floor, box, glossy and dim patches), sensors, position controller that flies on the estimate |
| `sim/sim_node.py` | The simulator as a ROS 2 node, publishing the same topics as a vehicle |
| `tests/fake_ros.py`, `tests/harness.py` | rclpy and message stand-ins with a topic bus; runs both nodes together |

## The filter

State `x = [p (3), v (3), b (3), t]`: position and velocity in the world (ENU, z up), the
accelerometer bias in body axes, and the height of the terrain under the vehicle. Attitude is
taken from the flight controller (the `Imu` orientation), not estimated.

| Step | Model | Notes |
|---|---|---|
| Predict | `a = R (f − b) + g` | `Q` has a white part (per-sample accelerometer noise, 0.35 m/s²) and a slow part (0.1 m/s²/√Hz) for attitude error and bias drift |
| Range | `r cos(tilt) = z − t` | 3σ gate; terrain steps below |
| Flow | `raw − (ω_y, −ω_x) = (Rᵀv)_xy / d`, `d = (z − t) / cos(tilt)` | noise 0.15 → 0.5 rad/s as quality drops (as EKF2's `EKF2_OF_N_MIN/MAX`); skipped at quality 0 or above 7 rad/s; 3σ gate |

The flow Jacobian is checked against finite differences in `test_jacobian_matches_finite_differences`.

### Why a terrain state

A downward range sensor measures the distance to whatever is below. If the filter treats it as
altitude, a 0.3 m box under the vehicle reads as a 0.3 m drop, and the position controller
climbs 0.3 m to correct it. With `t` in the state:

- the reading jumps, the innovation fails the 3σ gate;
- if the misses stay on one side for 0.25 s, it is a step: `t` moves by the median innovation
  and `z` stays;
- `t_new = z − r`, so `t` takes `z`'s covariance row plus `σ²/n`. With a loose, uncorrelated
  `t`, later readings could be absorbed into `z`.
- Hysteresis: while a run of misses is open, readings on the same side need NIS < 1 to count
  as "back to normal". Without it, `P_zz` grows during the misses, the gate widens, and one
  noisy reading off the box once put 0.37 m into `z` (1 seed in 200 synthetic crossings; now 0).

Steps smaller than the gate (about 0.17 m at 1 m height) pass as ordinary readings and leak
into `z`; `results/box_sweep.csv` measures how much.

## Three mistakes the simulator caught

1. **Process noise as a density.** The accelerometer's per-sample noise (0.3 m/s² at 200 Hz) was
   first entered as a noise density. That is about 200× too much velocity noise. The filter
   then trusted every range reading, and the gate never rejected the box.
2. **A 5σ range gate.** With `σ_range` 5 cm and `σ_z` about 2.4 cm, 5σ is 28 cm, so a 30 cm box
   was only just outside the gate and noise let it through. 3σ (17 cm) catches it.
3. **The terrain-step covariance and the hysteresis** described above.

## Relation to PX4 EKF2

EKF2 uses the same flow measurement model, the same quality-scaled noise, and also estimates
terrain height for range and flow. This filter is much smaller: no attitude states, no
magnetometer, no delayed-measurement buffer (the sensors here have no latency), and the IMU
drives the prediction directly. It is meant to show the measurement models and the failure
cases. It does not replace EKF2.
