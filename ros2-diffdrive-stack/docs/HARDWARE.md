# Hardware and bring-up

Not run yet. The same robot as [lidar-mapping-navigation](../../lidar-mapping-navigation/docs/HARDWARE.md):
the [differential-drive base](../../diff-drive-ekf-robot/docs/HARDWARE.md), an RPLIDAR A1 and a
Raspberry Pi 4 or 5.

## Software on the Pi

1. Ubuntu Server 24.04 (64-bit) and ROS 2 Jazzy (`ros-jazzy-ros-base`), following the ROS docs.
2. Packages:
   ```bash
   sudo apt install ros-jazzy-rplidar-ros ros-jazzy-slam-toolbox ros-jazzy-navigation2 \
       ros-jazzy-robot-state-publisher ros-jazzy-teleop-twist-keyboard python3-serial python3-numpy
   ```
3. This workspace and the navigator of #9:
   ```bash
   cd ros2-diffdrive-stack/ros2_ws && colcon build --symlink-install && source install/setup.bash
   export PYTHONPATH=$PYTHONPATH:$HOME/robot/lidar-mapping-navigation   # the mapnav package
   ```
4. RViz runs best on a laptop with ROS 2 Jazzy on the same network and the same
   `ROS_DOMAIN_ID`.

## Bring-up, in order

1. **Model.** On the laptop: `ros2 launch ddbot_description display.launch.py`. Wheels on the
   sides, caster behind, LiDAR on top.
2. **Robot.** `ros2 launch ddbot_bringup robot.launch.py`. Then:
   - `ros2 topic hz /odom` about 50 Hz, `ros2 topic hz /scan` 5–10 Hz;
   - `ros2 run tf2_tools view_frames`: odom → base_footprint → base_link → laser, wheels.
   If rplidar_ros complains about the executable, older versions call it `rplidar_composition`.
3. **Laser direction.** Put a box 1 m straight ahead. In RViz (fixed frame `base_link`) the scan
   must show it on +x. If it is behind or mirrored, change the yaw of `laser_joint` in the URDF
   **and** `laser_yaw` in `mapnav.launch.py` (the tests check they match).
4. **Driving.** `ros2 run teleop_twist_keyboard teleop_twist_keyboard`. Forward is +x on
   `/odom`, left turns increase the heading. The robot must stop within 0.5 s of releasing
   the keys.
5. **Timing.** The bridge logs every 10 s how late the odometry arrived compared with its
   stamp (median, 99 %, max). Note the numbers while the Pi is idle and while slam_toolbox
   runs, and compare them with the model in `tools/clock_sync_study.py`. Then spin the robot on
   the spot in front of a wall, once with `sync_stamps:=false`: the wall in slam_toolbox's map
   should be visibly thicker.
6. **Option A.** `ros2 launch ddbot_bringup mapnav.launch.py`, fixed frame `map`, send goals with
   "2D Goal Pose". Same floor tests as #9: tape cross, blocked door.
7. **Option B.** `ros2 launch ddbot_bringup slam_nav2.launch.py`, same goals. Note any parameter
   errors at start-up: the Nav2 names were written for Jazzy from its documentation, not run.
8. **Compare A and B** on the same 4–6 goals: goals reached, time, stop error at the tape cross,
   CPU load (`top`), and how the maps look.

Put the measured numbers in the README next to the simulated ones.
