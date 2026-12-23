"""Tiny SVG line-plot helper (no matplotlib on the build machine): panels with axes,
ticks, lines, markers and a legend. Used by make_figures.py.
"""
import math

INK, MUTED, GRID = "#1d1f24", "#5b6170", "#e6e7ea"
BLUE, AMBER, GREEN, GREY = "#1f6fd1", "#b86b00", "#2f855a", "#9aa0ab"
FONT = 'font-family="Segoe UI, Helvetica, Arial, sans-serif"'

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (108 of 120 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
def page(w, h, body):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">'
            f'<rect width="{w}" height="{h}" fill="#ffffff"/>{body}</svg>')
