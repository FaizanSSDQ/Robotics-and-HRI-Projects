#!/usr/bin/env python3
"""Figures for the README, as SVG:  make figures   (needs results/sim_results.csv)

  docs/img/cost.svg      the personal-space cost around a walking and a standing person
  docs/img/crossing.svg  one crossing run, baseline vs social (paths and closest points)
  docs/img/results.svg   mean measures per scenario and condition, 20 seeds each
"""
import csv
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [ROOT, os.path.join(ROOT, "..", "..", "Robotics_Projects", "lidar-mapping-navigation")]
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (197 of 219 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    fig_cost()
    fig_crossing()
    if os.path.exists(os.path.join(ROOT, "results", "sim_results.csv")):
        fig_results()
