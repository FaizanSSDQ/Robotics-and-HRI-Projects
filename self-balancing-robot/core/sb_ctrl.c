/*
 * sb_ctrl.c - see sb_ctrl.h.
 */
#include "sb_ctrl.h"

#include <math.h>
#include <string.h>

void sb_ctrl_default_cfg(sb_ctrl_cfg_t *c)
{
    memset(c, 0, sizeof(*c));
    c->mode = SB_MODE_PID;
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (144 of 160 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    out.left = clampf(dead(u - du, c->deadband), 1.0f);
    out.right = clampf(dead(u + du, c->deadband), 1.0f);
    return out;
}
