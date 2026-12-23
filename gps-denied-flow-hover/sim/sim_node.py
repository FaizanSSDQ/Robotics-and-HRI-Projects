"""IndoorSim as a ROS 2 node: publishes the sensors flow_ekf needs and flies on /odom.

    /imu, /range, /optical_flow       sensors (rates as in indoor_sim.py)
    /ground_truth/odom                true pose and velocity, for comparison only
    /odom (subscribed)                the estimate the position controller flies on

    python3 sim/sim_node.py          (real ROS 2; flow_msgs must be built and sourced)
"""
import math
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (111 of 123 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main()
