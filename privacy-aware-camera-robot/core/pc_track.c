/*
 * pc_track.c - see pc_track.h.
 */
#include "pc_track.h"

#include <string.h>

static int imax(int a, int b) { return a > b ? a : b; }
static int imin(int a, int b) { return a < b ? a : b; }

int pc_box_area(pc_box_t b)
{
    return (b.w > 0 && b.h > 0) ? (int)b.w * (int)b.h : 0;
}
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (182 of 202 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
        if (best == NULL || pc_box_area(t->box) > pc_box_area(best->box)) {
            best = t;
        }
    }
    return best;
}
