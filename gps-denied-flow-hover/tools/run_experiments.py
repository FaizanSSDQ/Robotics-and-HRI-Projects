"""Experiments for the README. Simulation only (sim/indoor_sim.py).

    python tools/run_experiments.py      # ~6 min, writes results/*.csv
"""
import csv
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [ROOT, os.path.join(ROOT, "ros2_ws", "src", "flow_ekf")]
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (136 of 151 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    show(h)
    g = gloss()
    write("gloss.csv", g)
    show(g)
