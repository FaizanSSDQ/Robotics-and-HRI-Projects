"""A small stand-in for rclpy and the message packages, so the nodes run on a PC without ROS.

Only what the two nodes use. Messages are strict: assigning a field that the real
message does not have raises, so a typo in a node fails here instead of on the robot.
Time is a module-level clock the tests move forward by hand; timers fire only when a
test calls `fire()`.
"""
import sys
import types

CLOCK = [0.0]          # seconds

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (156 of 173 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    mod("nav_msgs")
    mod("nav_msgs.msg", Odometry=Odometry, OccupancyGrid=OccupancyGrid, Path=Path)
    mod("sensor_msgs")
    mod("sensor_msgs.msg", LaserScan=LaserScan, JointState=JointState)
    mod("tf2_ros", TransformBroadcaster=TransformBroadcaster)
