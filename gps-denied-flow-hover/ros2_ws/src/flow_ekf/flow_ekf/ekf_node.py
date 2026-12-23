"""ROS 2 node around FlowEKF.

    /imu           sensor_msgs/Imu       orientation (from the flight controller), gyro, accel
    /range         sensor_msgs/Range     downward distance sensor
    /optical_flow  flow_msgs/OpticalFlow downward flow sensor, raw rates
 -> /odom          nav_msgs/Odometry     odom -> base_link; twist in base_link, as REP 105 asks
 -> TF odom -> base_link, /diagnostics (innovation ratios, terrain steps, sensor rates)

The filter predicts on every IMU message, with dt from the message stamps, and fuses range
and flow as they arrive. Attitude comes from the Imu orientation; the gyro of the latest IMU
message removes rotation from the flow.
"""

import numpy as np
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (169 of 188 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        rclpy.try_shutdown()


if __name__ == "__main__":
    main()
