"""ROS 2 node for the differential-drive base (replaces diff-drive-ekf-robot/tools/ros2_bridge.py).

Publishes  /odom          nav_msgs/Odometry, stamped with the base's measurement time
           TF odom -> base_link
           /joint_states  wheel joints at 0 (the protocol has no wheel angles), so
                          robot_state_publisher can place the wheel links
Subscribes /cmd_vel       geometry_msgs/Twist -> "V v w", repeated at 10 Hz while fresh
Parameters port (/dev/ttyACM0), baud (115200), odom_frame, base_frame, sync_stamps (true)
Logs       every 10 s, how late the lines arrived compared with their stamps

The serial port is read in its own thread; publishing happens there too (rclpy
publishers are thread-safe).
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (147 of 163 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#


if __name__ == "__main__":
    main()
