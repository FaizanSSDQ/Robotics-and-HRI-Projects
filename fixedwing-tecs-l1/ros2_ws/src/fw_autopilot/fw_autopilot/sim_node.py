"""The 6-DOF model as a ROS 2 node: /fw/controls in, /fw/odom and /fw/air_data out (100 Hz).

Odometry follows REP 103/105: pose in `map` (ENU), twist in `base_link` (FLU). The model
itself works in NED / FRD (fw_autopilot.frames converts). Wind: parameters wind_n, wind_e (m/s)
and gust_sigma.
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (61 of 68 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    node.destroy_node()
    rclpy.try_shutdown()
