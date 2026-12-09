/*
 * tp_social.c - see tp_social.h.
 */
#include "tp_social.h"

#include <math.h>
#include <string.h>

/* keyframes: time (ms from start), pan offset, tilt offset, arm offset */
typedef struct {
    uint16_t t;
    int8_t pan, tilt;
    int16_t arm;
} kf_t;

static const kf_t K_NOD[] = {{0, 0, 0, 0}, {250, 0, -14, 0}, {500, 0, 4, 0}, {750, 0, -14, 0}, {1050, 0, 0, 0}};
static const kf_t K_SHAKE[] = {{0, 0, 0, 0}, {250, -18, 0, 0}, {600, 18, 0, 0}, {950, -18, 0, 0}, {1250, 0, 0, 0}};
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (211 of 235 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    return out;
}

bool tp_social_busy(const tp_social_t *s)
{
    return s->playing != TP_G_NONE || s->qn > 0;
}
