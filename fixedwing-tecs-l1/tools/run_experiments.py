#!/usr/bin/env python3
"""All experiments behind the README tables. Writes results/*.csv (about 5 min).

    python tools/run_experiments.py

longitudinal.csv  TECS vs decoupled PID: climb 100 m, slow to 19 m/s, speed up to 28 m/s,
                  and a weak motor (k_motor 30 -> 21) with a climb demand
lateral.csv       L1 vs fly-to-waypoint around a 1.5 x 1 km box, wind 0 to 10 m/s
l1_period.csv     L1 period 6..30 s, 7 m/s crosswind with 1.5 m/s gusts, 3 seeds
loiter.csv        loiter radius 120 / 200 m in 0, 5, 10 m/s wind, and the bank-limited minimum radius
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (124 of 138 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    longitudinal()
    lateral()
    period_sweep()
    loiter()
