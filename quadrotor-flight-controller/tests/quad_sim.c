#include "quad_sim.h"

#include <math.h>
#include <string.h>

#define G 9.80665

void qs_default(qs_params_t *p)
{
    memset(p, 0, sizeof(*p));
    p->m = 0.045;
    p->arm = 0.046;
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (153 of 170 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    *roll = atan2(2 * (w * x + y * z), 1 - 2 * (x * x + y * y));
    double sp = 2 * (w * y - z * x);
    *pitch = asin(sp > 1 ? 1 : (sp < -1 ? -1 : sp));
    *yaw = atan2(2 * (w * z + x * y), 1 - 2 * (y * y + z * z));
}
