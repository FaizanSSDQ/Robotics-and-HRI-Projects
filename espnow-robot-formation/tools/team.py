#!/usr/bin/env python3
"""Drive the team through the leader's USB port (pip install pyserial).

    python tools/team.py --port COM5 status              # who is in the team, how far from their slots
    python tools/team.py --port COM5 form wedge          # column | line | wedge
    python tools/team.py --port COM5 square --side 1.5 --laps 2 --csv run1.csv
    python tools/team.py --port COM5 stop

#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (99 of 110 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    main()
