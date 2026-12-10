"""Occupancy grid map built from LiDAR scans (log-odds update).

Each cell holds the log-odds that it is occupied: 0 = unknown, positive = wall,
negative = free. For every beam, the cells it passes through become a little more
"free" and the cell where it ends becomes more "occupied". Clamping the values keeps
the map able to change when something moves.
"""
import numpy as np

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (107 of 119 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
        f.write("image: %s.pgm\nresolution: %.3f\norigin: [%.4f, %.4f, 0.0]\n"
                "negate: 0\noccupied_thresh: 0.65\nfree_thresh: 0.25\n"
                % (name, grid.res, grid.ox, grid.oy))
