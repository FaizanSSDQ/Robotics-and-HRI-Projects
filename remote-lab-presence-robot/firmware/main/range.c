/*
 * range.c - HC-SR04-type ultrasonic sensor (RCWL-1601 or HC-SR04P run at 3.3 V).
 *
 * The echo pulse is timed in an edge interrupt with esp_timer. A pulse
 * longer than 25 ms means nothing within about 4 m. No edges at all for
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (63 of 70 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    return (float)pulse / 5830.0f;   /* round trip at 343 m/s: 58.3 us per cm */
}
