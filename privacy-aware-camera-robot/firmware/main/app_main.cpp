/*
 * app_main.cpp - privacy-aware camera robot (ESP32-S3).
 *
 * Two tasks share one policy object under one lock:
 *
 *   vision  (core 1)  camera -> face detector -> tracker -> policy ->
 *                     pc_redact_apply() -> JPEG -> web_publish()
 *                     This is the only path from the sensor to the network.
 *                     With the shutter closed the camera driver is stopped.
 *
 *   control (core 0, 50 Hz)  button -> policy; policy -> LED, shutter servo;
 *                     tracker -> pan/tilt gaze; the head bows when closed.
 *
 * Study condition A shows privacy with the light only; condition B adds the
 * physical shutter and the head posture (selected by the experimenter).
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "actuators.h"
#include "app.h"
#include "camera_hw.h"
#include "detector.h"
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (296 of 329 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    make_card();
    wifi_start();
    web_start();
    web_publish_card();

    xTaskCreatePinnedToCore(vision_task, "vision", 16384, nullptr, 5, nullptr, 1);
    xTaskCreatePinnedToCore(control_task, "control", 4096, nullptr, 6, nullptr, 0);
    ESP_LOGI(TAG, "ready: camera closed. Short press = open / more private, hold 2 s = close or consent");
}
