"""Conversions between ROS messages and the mapnav navigator (lidar-mapping-navigation), without ROS.

Poses are (x, y, theta) tuples. Kept free of ROS imports so it can be tested on any PC.
"""
import math
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (63 of 70 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        out.append((x, y, math.atan2(b[1] - a[1], b[0] - a[0]) if a != b else 0.0))
    return out
