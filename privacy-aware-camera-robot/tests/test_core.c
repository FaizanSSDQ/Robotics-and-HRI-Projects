/*
 * test_core.c - host tests for the privacy core.
 *
 *   make test                 run all checks
 *   build/test_core --export build   also write the demo frames used by
 *                                    tools/make_figures.py
 *
 * The camera is simulated: a smooth background with faces drawn as a fine
 * checker texture. A pixelated or filled face cannot contain a 1-pixel
 * checker, so "leaked" pixels can be counted exactly: any 2x2 checker window
 * left inside a true face box means part of that face reached the network.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pc_gaze.h"
#include "pc_policy.h"
#include "pc_redact.h"
#include "pc_track.h"

static int g_checks;
static int g_fail;

#define CHECK(cond, ...)                                              \
    do {                                                              \
        g_checks++;                                                   \
        if (!(cond)) {                                                \
            g_fail++;                                                 \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);               \
            printf(__VA_ARGS__);                                      \
            printf("\n");                                             \
        }                                                             \
    } while (0)

/* ---------------------------------------------------------------- scene */

#define W 160
#define H 120

typedef struct {
    uint8_t px[W * H];
    pc_image_t img;
} frame_t;

static void frame_init(frame_t *f)
{
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (610 of 678 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//

/* --------------------------------------------------------------- main */

int main(int argc, char **argv)
{
    const char *export_dir = NULL;
    if (argc == 3 && strcmp(argv[1], "--export") == 0) {
        export_dir = argv[2];
    }
    test_boxes();
    test_tracker();
    test_redaction();
    test_policy();
    test_stream(export_dir);
    test_consent_frame(export_dir);
    test_gaze();
    test_button();
    printf("%d checks, %d failed\n", g_checks, g_fail);
    return g_fail ? 1 : 0;
}
