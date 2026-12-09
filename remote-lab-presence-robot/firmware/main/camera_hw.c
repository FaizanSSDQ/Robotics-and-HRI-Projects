/*
 * camera_hw.c - OV2640 on the Seeed XIAO ESP32S3 Sense, JPEG straight from the sensor.
 *
 * The driver is initialised at VGA so its PSRAM buffers fit every ladder
 * step; the adaptive controller then changes size and quality on the fly.
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (60 of 67 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    s->set_quality(s, TP_LADDER[level].quality);
}
