"""Verify FDIR-ROB-03 and FDIR-ROB-04 by analysis of core/.

ROB-03: no malloc/calloc/realloc/free; no recursion (direct or through other core functions);
        no int/long/short/unsigned/double in fdir.c, fdir.h, fdir_ana.c, fdir_ana.h.
ROB-04: every core/*.c compiles with -Wall -Wextra -Wconversion -Wdouble-promotion -Wshadow
        -Werror (skipped, and reported as such, when no gcc is on the PATH).

A small regex call graph, not a C parser: good enough for this code style (one definition
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (96 of 107 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

if __name__ == "__main__":
    sys.exit(main())
