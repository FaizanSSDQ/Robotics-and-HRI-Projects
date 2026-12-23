"""FDIR node: votes three IMUs and three barometers through the C core and reports health.

Subscribes  <imu_topics[i]>   sensor_msgs/Imu            (gyro + accelerometer of IMU i)
            <baro_topics[i]>  sensor_msgs/FluidPressure  (converted to ISA pressure altitude)
Publishes   /fdir/imu         sensor_msgs/Imu            voted rates and specific force
            /fdir/altitude    std_msgs/Float64           voted pressure altitude (m)
            /fdir/events      std_msgs/String            one line per channel latch / set change
            /diagnostics      diagnostic_msgs/DiagnosticArray, one status per sensor set

The voted outputs are withheld (not published) while a set is FAILED. A set that has not
yet had a valid vote since start-up is STARTING: no events for it (the barometers' first
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (132 of 147 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        pass
    node.fdir.close()
    node.destroy_node()
    rclpy.try_shutdown()
