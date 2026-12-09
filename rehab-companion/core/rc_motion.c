/*
 * rc_motion.c -- arm angle filter and repetition detector.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "rc_motion.h"

#include <math.h>
#include <string.h>

#define RC_PI 3.14159265358979f
#define RC_STILL_DPS    8.0f    /* slower than this = arm still */
#define RC_SETTLE_MAX_S 1.0f    /* longest wait for the arm to stop after returning */

static float norm3(float v[3])
{
	float n = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);

//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (228 of 253 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
			r->state = RC_MOVE_REST;
			r->t_still = r->t;
		}
		return false;
	}
	return false;
}
