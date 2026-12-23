"""Simulated triplex IMU (200 Hz) and barometers (50 Hz), with faults you can inject live.

    ros2 topic pub --once /sim/inject std_msgs/String "{data: 'gyro 1 bias 0.5'}"

Format: <gyro|accel|baro> <channel 0-2> <bias|drift|stuck|noise|spikes|dropout|scale|nan>
<magnitude> [start time s]. The `faults` parameter takes the same strings at start-up.
"""
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (78 of 87 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    node.destroy_node()
    rclpy.try_shutdown()
