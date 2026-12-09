/*
 * test_core.c - host tests for the presence robot core.
 *
 *   make test
 *   build/test_core --export build    also write build/video.csv for the figure
 *
 * The base, the room and the Wi-Fi link are simulated: a robot driving at a
 * wall with a range sensor, a remote driver whose commands stop arriving, and
 * a link whose bandwidth drops and recovers.
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "tp_drive.h"
#include "tp_proto.h"
#include "tp_social.h"
#include "tp_video.h"

static int g_checks;
static int g_fail;

#define CHECK(cond, ...)                                              \
    do {                                                              \
        g_checks++;                                                   \
        if (!(cond)) {                                                \
            g_fail++;                                                 \
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (340 of 378 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
{
    const char *export_dir = (argc == 3 && strcmp(argv[1], "--export") == 0) ? argv[2] : NULL;
    test_mix();
    test_deadman_and_ramps();
    test_obstacle();
    test_social();
    test_video(export_dir);
    test_proto();
    printf("%d checks, %d failed\n", g_checks, g_fail);
    return g_fail ? 1 : 0;
}
