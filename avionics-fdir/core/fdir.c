#include "fdir.h"

#include <math.h>
#include <string.h>

static float absf(float x) { return x < 0.0f ? -x : x; }
static float maxf(float a, float b) { return a > b ? a : b; }

float fdir_median3(float a, float b, float c)
{
    if (a > b) { float t = a; a = b; b = t; }
    if (b > c) { b = c; }
    return a > b ? a : b;
}

void fdir_init(fdir_set_t *s, const fdir_cfg_t *cfg)
{
    memset(s, 0, sizeof(*s));
    s->cfg = *cfg;
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (234 of 260 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
                c->stuck_ref[k] = c->v[k];
                c->stuck_vref[k] = s->voted[k];
            }
            c->stuck_t = 0.0f;
        }
    }
}
