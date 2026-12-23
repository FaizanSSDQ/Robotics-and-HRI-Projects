#!/usr/bin/env python3
"""README figures. Flies one example through the C core (ctypes, needs `make lib`) and reads
the campaign CSVs in results/.

    python tools/make_figures.py

docs/img/example.svg    a gyro bias outvoted; then a dual baro fault settled by the altitude reference
docs/img/campaign.svg   threshold sweep, and dual-fault outcomes against the tie-break margin
docs/img/system.svg     block diagram
"""
import csv
import math
import os
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (161 of 179 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    os.makedirs(OUT, exist_ok=True)
    example()
    campaign()
    system()
    print("wrote", OUT)
