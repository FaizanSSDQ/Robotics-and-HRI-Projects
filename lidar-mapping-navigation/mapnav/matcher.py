"""Scan-to-map matching: correct the odometry pose by fitting the scan to the map.

A brute-force (correlative) search: try every pose in a small window around the
odometry guess, place the scan's end points on the map and score how well they land
on walls. Each map cell scores by its distance to the nearest wall cell (a likelihood
field), so a point near a wall still scores a little and the score is smooth.

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (78 of 87 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        out += w * np.where(ok, field[np.clip(r, 0, grid.ny - 1), np.clip(c, 0, grid.nx - 1)], 0.0)
    return out
