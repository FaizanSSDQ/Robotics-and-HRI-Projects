# Architecture

![Nodes and topics](img/system.png)

## Packages

| Package | Type | Contents |
|---|---|---|
| `ddbot_description` | ament_cmake | `urdf/ddbot.urdf`, `launch/display.launch.py`, `rviz/ddbot.rviz` |
| `ddbot_bridge` | ament_python | `protocol.py` and `clock_sync.py` (plain Python), `bridge_node.py` |
| `ddbot_mapnav` | ament_python | `convert.py` (plain Python), `mapnav_node.py`; the navigator itself is the `mapnav` package of project #9 |
| `ddbot_bringup` | ament_cmake | `robot.launch.py`, `mapnav.launch.py`, `slam_nav2.launch.py`, `config/nav2.yaml`, `config/slam_toolbox.yaml` |

Everything that can be written without ROS is: message conversions, the protocol and the
clock sync are plain Python modules, and the nodes only move data between them and ROS.
That is what makes most of the stack testable on a PC without ROS.

## Frames

```
map ──(ddbot_mapnav or slam_toolbox)──> odom ──(ddbot_bridge)──> base_footprint
    base_footprint ──> base_link (34 mm up: axle height) ──> left_wheel, right_wheel,
                                                             caster, imu_link, laser
```

`map` starts where the robot is switched on. `odom` is the base's EKF frame: smooth, but it
drifts. The `map -> odom` transform carries the scan-matching correction, the usual REP 105
arrangement, so Nav2, RViz and slam_toolbox all agree on where the robot is.

## Topics

| Topic | Type | From | To |
|---|---|---|---|
| `/odom` | nav_msgs/Odometry, 50 Hz | ddbot_bridge | ddbot_mapnav, Nav2 |
| `/scan` | sensor_msgs/LaserScan | rplidar_ros | ddbot_mapnav or slam_toolbox, costmaps |
| `/cmd_vel` | geometry_msgs/Twist | ddbot_mapnav or Nav2 controller | ddbot_bridge |
| `/map` | nav_msgs/OccupancyGrid, 1 Hz | ddbot_mapnav or slam_toolbox | RViz, Nav2 global costmap |
| `/plan` | nav_msgs/Path | ddbot_mapnav (Nav2: its own) | RViz |
| `/goal_pose` | geometry_msgs/PoseStamped | RViz "2D Goal Pose" | ddbot_mapnav or Nav2 |
| `/joint_states` | sensor_msgs/JointState | ddbot_bridge (wheels at 0) | robot_state_publisher |

## Design choices, and why

- **A serial bridge, not micro-ROS.** The base already speaks a text protocol at 50 Hz, and
  the same firmware also works with `tools/drive.py` and a terminal. micro-ROS would need an
  agent on the Pi, more RAM on the ESP32 and a second firmware build. The bridge is about 300
  lines of Python, protocol and clock sync included. micro-ROS is the natural next step if the base ever has to talk to ROS without a Pi.
- **Stamps from the base's clock.** The old bridge stamped each odometry line with the time
  it arrived. That adds the USB and scheduling delay, which jitters. `ClockSync` keeps the
  running minimum of (arrival − base time) over 5 s and stamps with base time + that. With
  the assumed delay model (`tools/clock_sync_study.py`) the 99th percentile of the stamp error
  drops from 19.4 ms to 1.0 ms. It matters because slam_toolbox and the costmaps look up the
  robot's pose at each scan's time: turning at 1 rad/s, 16 ms of jitter is 16 mrad of heading,
  or 6.6 cm sideways for a wall 4 m away. The bridge logs the real delays every 10 s, so the
  model can be checked on the Pi.
- **Two navigation options on the same robot.** Option A is my own navigator from #9,
  wrapped in a node: short, readable, no loop closure. Option B is the standard
  slam_toolbox + Nav2 stack, set to the same speed (0.25 m/s), look-ahead (0.35 m),
  turn-on-the-spot angle (60°) and wall cost distance (0.45 m). Running both on the same
  floor shows what the extra machinery buys.
- **Only the Nav2 servers needed.** `slam_nav2.launch.py` starts the planner, controller,
  behaviour server and BT navigator with one lifecycle manager, instead of the full
  `nav2_bringup` launch with its collision monitor, docking server and velocity smoother.
  Fewer parts to configure and debug on a small robot.
- **The navigator is not copied.** `ddbot_mapnav` imports `mapnav` from the #9 folder
  (`pip install -e` or `PYTHONPATH`), so a fix there reaches the ROS node too.

## How it was tested without ROS

ROS 2 is not installed on the PC this was written on. The tests (`tests/test_stack.py`, 30
of them) do three things:

1. **Plain Python parts:** protocol parsing (including the exact `printf` format from the
   #6 firmware source), quaternions, covariances, clock sync (jitter, 100 ppm drift, counter
   wrap, base restart), frame transforms, LaserScan conversion with a turned laser, map data
   layout.
2. **Consistency of the package files:** the URDF's wheel radius and separation equal the
   firmware's menuconfig defaults; the URDF is a tree with one root; the wheel joints are the
   ones the bridge publishes; the laser frame and offsets agree between URDF, `robot.launch.py`
   and `mapnav.launch.py`; package names, entry points, installed folders, every package a
   launch file starts is a dependency, every Nav2 server started has parameters, every
   plugin has a `plugin:` entry; the RViz config listens on the right topics.
3. **Both nodes on a fake rclpy** (`tests/fake_ros.py`). Its messages are strict: setting a
   field the real message does not have raises, so typos fail on the PC. The mapping node
   drives #9's simulated robot to a goal 3 m away entirely through `/odom`, `/scan`,
   `/goal_pose` and `/cmd_vel`, and the published `map -> odom` puts the robot within 6 cm of
   where it really is.

Two checks were confirmed to catch real mistakes by breaking the code on purpose: a scan
turned by 180° makes the end-to-end test fail, and switching the clock sync off makes the
bridge test fail.

What these tests cannot show: that ROS 2 accepts the launch files and parameter names, that
rplidar_ros and Nav2 behave as configured, QoS mismatches, and real timing. That needs the
robot (see [HARDWARE.md](HARDWARE.md)).
