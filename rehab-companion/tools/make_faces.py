#!/usr/bin/env python3
"""
make_faces.py -- draws the companion's OLED screens as an SVG, with the same
geometry as companion/rehab_companion/face.cpp (128 x 64 pixels, shown 2x).

  python make_faces.py docs/img/faces.svg

Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
"""
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (105 of 117 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "faces.svg")
