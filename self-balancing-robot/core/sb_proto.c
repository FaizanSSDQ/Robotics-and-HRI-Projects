/*
 * sb_proto.c - see sb_proto.h.
 */
#include "sb_proto.h"

#include <math.h>
#include <string.h>

#define RAD2DEG 57.2957795f
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (112 of 124 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    t->vbat = (float)((uint16_t)in[11] | (uint16_t)(in[12] << 8)) / 1000.0f;
    t->seq = in[13];
}
