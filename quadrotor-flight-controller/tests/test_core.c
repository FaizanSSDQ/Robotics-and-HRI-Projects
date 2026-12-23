/*
 * test_core.c - host tests for the flight controller core, and the
 * experiments behind the README figures.
 *
 *   build/test_core              run the checks
 *   build/test_core --export DIR also write the CSV files in DIR for tools/make_figures.py
 *
 * Unit checks first (math, estimator, mixer, modes, MAVLink), then closed-loop
 * flights in the simulator (tests/quad_sim.c). Everything is simulated.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fc.h"
#include "fc_math.h"
#include "flight.h"

#define DEG 0.017453292519943295
static int n_checks, n_failed;

#define CHECK(cond, ...)                                                        \
    do {                                                                        \
        n_checks++;                                                             \
        if (!(cond)) {                                                          \
            n_failed++;                                                         \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);                         \
            printf(__VA_ARGS__);                                                \
            printf("\n");                                                       \
        }                                                                       \
    } while (0)

/* ------------------------------------------------------------ unit checks */

static void test_math(void)
{
    float q[4], r, p, y;
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (485 of 539 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
{
    const char *dir = (argc > 2 && strcmp(argv[1], "--export") == 0) ? argv[2] : NULL;
    test_math();
    test_estimator();
    test_mixer();
    test_modes();
    test_mavlink();
    test_link_and_disarm();
    test_hover(dir);
    test_step(dir);
    test_mixer_flight(dir);
    test_failsafe(dir);
    test_kp_sweep(dir);
    printf("%d checks, %d failed\n", n_checks, n_failed);
    return n_failed ? 1 : 0;
}
