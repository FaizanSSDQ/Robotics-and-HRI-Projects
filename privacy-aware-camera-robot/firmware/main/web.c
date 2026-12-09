/*
 * web.c - remote viewer.
 *
 * Port 80: the page, /status, /audit, /mode, /consent, /condition.
 * Port 81: /stream (multipart MJPEG). Two servers, because a stream holds
 * its connection open and would otherwise block the API.
 */
#include "web.h"

#include <stdio.h>
#include <string.h>

#include "app.h"
#include "esp_heap_caps.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (253 of 281 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    s.server_port = 81;
    s.ctrl_port = 32769;
    s.max_open_sockets = 2;
    if (httpd_start(&st, &s) == ESP_OK) {
        add(st, "/stream", stream_get);
    }
    ESP_LOGI(TAG, "viewer on :80, stream on :81");
}
