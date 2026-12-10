"""Simulated rooms (walls as line segments) and a 2D LiDAR that scans them.

The LiDAR model follows an RPLIDAR A1-class sensor: one revolution gives `n_beams`
ranges spread evenly over 360 degrees, valid from 0.15 m to `r_max`, with noise that
grows with range. A beam that hits nothing returns inf.
"""
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (70 of 78 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
            pts.append((x, y))
    return pts
