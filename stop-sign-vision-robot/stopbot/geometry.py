"""Pinhole camera model: how far away a sign is, and how far to the side, from its box."""
import math
from dataclasses import dataclass

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (48 of 53 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
    return depth, (u - cam.cx) * depth / cam.fx
