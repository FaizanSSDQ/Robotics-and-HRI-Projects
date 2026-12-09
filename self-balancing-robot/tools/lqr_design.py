#!/usr/bin/env python3
"""Discrete LQR gains for the self-balancing robot (standard library only).

    python tools/lqr_design.py                    # default parameters
    python tools/lqr_design.py --M 0.62 --l 0.08  # after measuring your robot
    python tools/lqr_design.py --c                # print a C initialiser for sb_ctrl

Linearises the wheeled inverted pendulum around upright (same equations as
tests/wip_sim.c), discretises it at the control rate with a matrix
exponential, and solves the discrete Riccati equation by iteration.
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (115 of 128 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main()
