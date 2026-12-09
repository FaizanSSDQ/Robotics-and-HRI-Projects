/*
 * app_main.c - differential-drive robot with an EKF, ESP32-S3.
 *
 * Core 1, every 10 ms (esp_timer): encoders and gyro -> EKF and wheel
 * odometry -> waypoint follower or velocity command -> wheel PI -> motors.
 * Core 0: the USB serial link. Reads command lines (core/dd_proto.h) and
 * writes an odometry line every 20 ms. tools/drive.py and
 * tools/ros2_bridge.py talk to it.
 *
 * Shared state is copied under a spinlock; the control task never waits.
 */
#include <math.h>
#include <string.h>

#include "dd_drive.h"
#include "dd_ekf.h"
#include "dd_proto.h"
#include "driver/usb_serial_jtag.h"
#include "esp_log.h"
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (240 of 267 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    /* stand still for the first second: the EKF learns the gyro bias (ZUPT) */
    xTaskCreatePinnedToCore(link_task, "link", 4096, NULL, 5, NULL, 0);
    xTaskCreatePinnedToCore(control_task, "ctrl", 6144, NULL, configMAX_PRIORITIES - 2, &s_task, 1);
    const esp_timer_create_args_t ta = {.callback = tick, .name = "ctrl"};
    esp_timer_handle_t timer;
    ESP_ERROR_CHECK(esp_timer_create(&ta, &timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(timer, PERIOD_US));
}
