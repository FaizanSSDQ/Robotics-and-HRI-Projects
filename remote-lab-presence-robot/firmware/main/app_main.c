/*
 * app_main.c - remote lab presence robot (ESP32-S3).
 *
 * control task, 50 Hz: range sensor -> safe drive -> motors; social module
 * -> pan/tilt/hand servos and light; instructor button (short press: answer
 * the raised hand, hold 2 s: emergency stop on/off); telemetry at 5 Hz.
 * Remote commands arrive over a WebSocket (web.c) and go through the strict
 * parser in core/tp_proto.c. Video quality follows the link (core/tp_video.c).
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "app.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "hw.h"
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (262 of 291 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    } else {
        ESP_LOGE(TAG, "camera failed: the robot still drives, no video");
    }
    wifi_start();
    web_start();
    xTaskCreatePinnedToCore(control_task, "control", 6144, NULL, 6, NULL, 0);
    ESP_LOGI(TAG, "ready");
}
