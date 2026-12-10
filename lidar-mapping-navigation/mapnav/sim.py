"""Simulator: the robot drives to a list of goals in an unknown room, mapping as it goes.

Control runs at 20 Hz, the LiDAR at 5 Hz. The scan is taken at the true pose; the
navigator only sees odometry increments and scans, never the true pose.
"""
from dataclasses import dataclass, field

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (93 of 103 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
            c0, c1 = max(int(c) - 1, 0), min(int(c) + 2, grid.nx)
            seen.append(bool(occ[r0:r1, c0:c1].any()))
    return precision, float(np.mean(seen))
