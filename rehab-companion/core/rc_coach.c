/*
 * rc_coach.c -- coaching rules of the companion robot.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "rc_coach.h"

#include <stdio.h>
#include <string.h>

/* Varied wording: repeated identical praise quickly loses its effect */
static const char *const say_good[] = {"Great reach!", "Nice and smooth!", "Well done!",
				       "That's the way!"};
static const char *const say_incomplete[] = {"Try to lift a little higher", "Almost there, reach a bit more",
					     "Good effort, aim a bit higher"};
static const char *const say_fast[] = {"Slow and steady, please", "Take your time on the way down"};
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (195 of 217 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
const char *rc_face_name(rc_face_t f)
{
	static const char *const n[RC_FACE_COUNT] = {"neutral", "happy", "celebrate", "encourage",
						     "calm", "concerned", "sleepy"};
	return f < RC_FACE_COUNT ? n[f] : "?";
}
