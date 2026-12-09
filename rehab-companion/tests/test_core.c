/*
 * test_core.c -- host tests of the portable core with a simulated arm.
 *
 *   make test                      run the checks
 *   ./build/test_core --export f   also write a simulated session to CSV
 *                                  (input for tools/make_figures.py)
 *
 * The simulator rotates the band about a horizontal axis with a
 * minimum-jerk profile (how people move smoothly), adds sensor noise and a
 * gyro bias, and produces the accelerometer and gyro readings an IMU on
 * the forearm would give.
 *
 * Author: Faizan Saleem Siddiqui (https://github.com/FaizanSSDQ)
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rc_coach.h"
#include "rc_motion.h"
#include "rc_proto.h"

static int checks, failures;

#define CHECK(c) do { checks++; if (!(c)) { failures++; \
	printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define NEAR(a, b, tol) (fabs((double)(a) - (double)(b)) <= (tol))

#define FS     100.0f
#define DT     (1.0f / FS)
#define PI_F   3.14159265f

//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (421 of 468 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//

int main(int argc, char **argv)
{
	if (argc == 3 && strcmp(argv[1], "--export") == 0) {
		return export_session(argv[2]);
	}
	test_tilt();
	test_reps_good();
	test_reps_flags();
	test_coach();
	test_proto();
	printf("%d checks, %d failures\n", checks, failures);
	return failures ? 1 : 0;
}
