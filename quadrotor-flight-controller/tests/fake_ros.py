"""A small stand-in for rclpy and the message packages, so the nodes run on a PC without ROS.

Copied from ros2-diffdrive-stack (#10), with the messages the flight controller bridge uses.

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
#  (173 of 192 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    mod("std_msgs.msg", Bool=Bool, String=String)
    mod("diagnostic_msgs")
    mod("diagnostic_msgs.msg", DiagnosticArray=DiagnosticArray, DiagnosticStatus=DiagnosticStatus,
        KeyValue=KeyValue)
    mod("tf2_ros", TransformBroadcaster=TransformBroadcaster)
