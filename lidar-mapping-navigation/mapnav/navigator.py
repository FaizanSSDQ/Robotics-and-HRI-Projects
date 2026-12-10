"""The navigation loop that runs on the robot (and in the simulator).

    odometry increment -> pose estimate moves with it
    LiDAR scan          -> pose corrected by scan matching, then added to the map;
                           replan if the path now runs into a wall
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (55 of 61 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        return v, w, "driving"
