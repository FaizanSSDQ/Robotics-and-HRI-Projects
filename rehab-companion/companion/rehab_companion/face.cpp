/*
 * face.cpp -- drawing the expressions.
 *
 * Layout: eyes centred at (40, 22) and (88, 22), mouth around (64, 38),
 * message in the two text lines at y = 48 and y = 56.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include "face.h"

#include <Wire.h>

static const int EYE_L = 40, EYE_R = 88, EYE_Y = 20;

//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (169 of 188 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
	d.print(line1);
	d.setCursor(0, 24);
	d.print(line2);
	d.display();
}
