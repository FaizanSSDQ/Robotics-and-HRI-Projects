"""Differential-drive robot: true motion, drifting odometry, and a pure-pursuit follower.

The odometry stands in for the EKF output of the diff-drive-ekf-robot base (wheel
encoders + gyro). It drifts the way that filter drifts: a small error in the distance
scale (wheel radius), a small error in the turn-rate scale (gyro scale) and a small
left-over gyro bias.
"""
from dataclasses import dataclass
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (103 of 114 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
            cx, cy = seg_b[k]
            k += 1
        return tuple(pts[-1])
