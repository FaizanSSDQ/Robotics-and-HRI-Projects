/*
 * ga_ik.c - see ga_ik.h.
 */
#include "ga_ik.h"

#include <math.h>

#define D2R 0.0174532925f

void ga_geom_default(ga_geom_t *g)
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (126 of 140 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    float span = fabsf(to->r - from->r) + fabsf(to->z - from->z) + 100.0f * fabsf(to->az - from->az);
    float left = fabsf(to->r - p.r) + fabsf(to->z - p.z) + 100.0f * fabsf(to->az - p.az);
    return span > 0.0f ? fmaxf(0.0f, 1.0f - left / span) : 0.0f;
}
