"""Triplex IMU + baro sensor model with fault injection, for the ROS 2 demo.

The same flight and sensor model as tests/sim.c (climb to 10 m, hover with sway, per-channel
bias, noise, baro drift and per-IMU aliased vibration), written again in Python so the
sensor node does not need the test code. Different random generator, so the samples are not
the same as the C campaign's; the statistics are.
"""
import math

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (103 of 115 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

def pa_to_alt(p):
    return T0 / L * (1.0 - (p / P0) ** (1.0 / EXP))
