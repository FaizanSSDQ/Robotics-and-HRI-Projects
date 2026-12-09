#!/usr/bin/env python3
"""ROS 2 bridge for the robot's USB text protocol (optional).

Needs a ROS 2 install (rclpy, nav_msgs, geometry_msgs, tf2_ros) and pyserial.

    ros2 run --prefix 'python3' ... or simply:
    python3 tools/ros2_bridge.py --port /dev/ttyACM0

Publishes  /odom (nav_msgs/Odometry, with the EKF variances) and the TF
           odom -> base_link
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (116 of 129 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main()
