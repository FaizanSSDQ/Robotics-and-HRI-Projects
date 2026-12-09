/*
 * dd_ekf.c - see dd_ekf.h.
 */
#include "dd_ekf.h"

#include <math.h>
#include <string.h>

#define PI_F 3.14159265f

float dd_wrap(float a)
{
    while (a > PI_F) {
        a -= 2.0f * PI_F;
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (178 of 198 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    float mid = o->th + 0.5f * dth;
    float chord = fabsf(dth) > 1e-6f ? d * sinf(0.5f * dth) / (0.5f * dth) : d;
    o->x += chord * cosf(mid);
    o->y += chord * sinf(mid);
    o->th = dd_wrap(o->th + dth);
}
