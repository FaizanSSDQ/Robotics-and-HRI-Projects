"""Autopilot node: L1 + TECS + attitude loops on /fw/odom and /fw/air_data, commands on /fw/controls.

Subscribes  /fw/odom      nav_msgs/Odometry (pose ENU in map, twist FLU in base_link)
            /fw/air_data  fw_msgs/AirData
            /fw/mission   nav_msgs/Path: waypoints in map (ENU), z = altitude; the last one is
                          loitered. A new Path replaces the mission.
Publishes   /fw/controls  fw_msgs/Controls (at the odometry rate)
            /fw/l1_target geometry_msgs/PointStamped (where L1 is aiming)
            /diagnostics  mission leg, demands, errors (1 Hz)

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (116 of 129 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        pass
    node.destroy_node()
    rclpy.try_shutdown()
