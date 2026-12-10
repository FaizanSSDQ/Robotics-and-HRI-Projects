"""Minimal driver for an RPLIDAR A1 (Slamtec) over its USB serial adapter.

Only what this project needs: start the motor, send SCAN, read the 5-byte measurement
nodes, cut them into revolutions and resample each revolution to fixed 1-degree bins.

Protocol (Slamtec RPLIDAR protocol document):
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (76 of 84 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
def angles(n_bins=360):
    return np.arange(n_bins) * (2 * math.pi / n_bins)
