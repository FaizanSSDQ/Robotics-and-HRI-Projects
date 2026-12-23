"""Experiments for the README: three set-point strategies, wind, offboard stalls, geofence.

Writes CSVs to results/ and prints the tables. All numbers come from the PX4-like
emulator (sim/px4_emu.py), not from PX4 or a real vehicle.

    python tools/run_experiments.py            # everything, ~1-2 min
"""
import csv
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (146 of 162 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    show(st)
    fc = fence_cases()
    write("geofence.csv", fc)
    show(fc)
