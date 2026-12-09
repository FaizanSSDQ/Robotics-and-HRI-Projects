/*
 * app_main.c - one robot of an ESP-NOW formation (ESP32-S3).
 *
 * The robot is the differential-drive robot (EKF, wheel PI, drivers) plus a radio:
 *   core 1, 100 Hz: encoders + gyro -> EKF -> drain received packets into the
 *                   peer table -> leader: host commands scaled by the team's state;
 *                   follower: hold its slot behind the leader -> wheel PI -> motors
 *   core 0, 20 Hz:  broadcast this robot's state over ESP-NOW
 *   core 0, 50 Hz:  USB link: command lines, odometry lines, team lines
 *
 * Robot 0 leads. It takes the differential-drive robot's commands (V, P, S, R)
 * plus "G" (team go), "F n" (formation 0 column, 1 line, 2 wedge). "S" stops the
 * whole team: followers only move while the leader's packets carry the run flag.
 *
 * Shared frame: at power-up every robot starts its EKF at its marked place:
 * the leader at (0, 0, 0), follower k at its slot of the start formation.
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "dd_drive.h"
#include "dd_ekf.h"
#include "dd_proto.h"
#include "driver/usb_serial_jtag.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "hw.h"
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (382 of 424 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    if (!radio_init(CONFIG_MF_CHANNEL)) {
        ESP_LOGE(TAG, "ESP-NOW failed: motors stay off");
        return;
    }
    xTaskCreatePinnedToCore(link_task, "link", 4096, NULL, 5, NULL, 0);
    xTaskCreatePinnedToCore(radio_task, "radio", 3072, NULL, 6, NULL, 0);
    xTaskCreatePinnedToCore(control_task, "ctrl", 6144, NULL, configMAX_PRIORITIES - 2, &s_task, 1);
    const esp_timer_create_args_t ta = {.callback = tick, .name = "ctrl"};
    esp_timer_handle_t timer;
    ESP_ERROR_CHECK(esp_timer_create(&ta, &timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(timer, PERIOD_US));
}
