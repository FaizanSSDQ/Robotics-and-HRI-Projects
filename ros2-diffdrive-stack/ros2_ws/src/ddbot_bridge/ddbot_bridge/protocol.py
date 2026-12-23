"""The base's USB text protocol (diff-drive-ekf-robot/core/dd_proto.h), without ROS.

Robot -> host, 50 Hz:  O <ms> <x> <y> <th> <v> <w> <bias> <var_x> <var_y> <var_th> <flags>
Host -> robot:         V <v> <w>   (expires after 500 ms),  S  (stop)

Kept free of ROS imports so it can be tested on any PC.
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (70 of 78 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    c[7] = c[14] = c[21] = c[28] = 1e6
    return c
