/*
 * test_core.c - host tests for the differential-drive robot.
 *
 * The simulated robot has the errors that make wheel odometry drift on a
 * real one: wheels 0.5 % different in size, a track width 1 % wider than
 * the robot believes, encoder quantisation, motor lag, and slippery patches.
 * Its gyro has a 0.5 deg/s bias, a 0.3 % scale error and noise. Physics at
 * 1 kHz; the robot's code runs at 100 Hz, as on the ESP32.
 *
 *   make test
 *   build/test_core --export build     also write square_*.csv for the figures
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dd_drive.h"
#include "dd_ekf.h"
#include "dd_proto.h"

static int fails, checks;
#define CHECK(cond, ...)                                              \
    do {                                                              \
        checks++;                                                     \
        if (!(cond)) {                                                \
            fails++;                                                  \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);               \
            printf(__VA_ARGS__);                                      \
            printf("\n");                                             \
        }                                                             \
    } while (0)
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (402 of 447 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
{
    if (argc == 3 && strcmp(argv[1], "--export") == 0) {
        export_dir = argv[2];
    }
    test_odom_exact();
    test_zupt_bias();
    test_wheels();
    test_squares();
    test_slip();
    test_proto();
    printf("%d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
