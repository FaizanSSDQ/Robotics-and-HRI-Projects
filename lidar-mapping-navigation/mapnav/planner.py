"""A* path planning on the occupancy grid, plus line-of-sight smoothing.

Walls are grown by the robot radius, so the robot can be treated as a point.
Unknown cells count as free: the robot plans optimistically through space it has not
seen yet, and replans when the LiDAR shows a wall there. Cells close to a wall cost
extra, so paths keep some distance instead of scraping along the walls.
"""
import heapq
from dataclasses import dataclass
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (104 of 116 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    r0, c0 = cells[0]
    blocked[max(r0 - 2, 0):r0 + 3, max(c0 - 2, 0):c0 + 3] = False   # ignore the robot's own cell
    return any(not line_free(blocked, a, b) for a, b in zip(cells[:-1], cells[1:]))
