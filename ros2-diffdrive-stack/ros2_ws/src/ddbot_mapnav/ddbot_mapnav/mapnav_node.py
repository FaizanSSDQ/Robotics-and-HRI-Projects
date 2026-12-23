"""ROS 2 node around the navigator of lidar-mapping-navigation (project #9).

Subscribes /odom        nav_msgs/Odometry from ddbot_bridge (odom frame)
           /scan        sensor_msgs/LaserScan from rplidar_ros
           /goal_pose   geometry_msgs/PoseStamped in the map frame (RViz "2D Goal Pose")
Publishes  /cmd_vel     geometry_msgs/Twist, 20 Hz while a goal is active
           /map         nav_msgs/OccupancyGrid, 1 Hz
           /plan        nav_msgs/Path
           TF map -> odom   the scan-matching correction, so RViz and Nav2 tools see
                            base_link where the navigator thinks it is

The map frame starts where the robot starts. The navigator code is unchanged from #9:
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (143 of 159 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#


if __name__ == "__main__":
    main()
