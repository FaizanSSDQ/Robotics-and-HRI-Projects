/*
 * web.c - the remote student's side.
 *
 * Port 80: page, /ws (WebSocket control + telemetry), /status, /events.
 * Port 81: /stream, MJPEG straight from the sensor. Every frame's send time
 * goes to the adaptive quality controller.
 *
 * One student at a time. The control channel stays locked until the page
 * sends the access key ("K <key>"); three wrong keys close the connection.
 */
#include "web.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "app.h"
#include "esp_camera.h"
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (230 of 256 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    sc.max_open_sockets = 2;
    if (httpd_start(&stream, &sc) == ESP_OK) {
        httpd_uri_t u = {.uri = "/stream", .method = HTTP_GET, .handler = stream_get};
        httpd_register_uri_handler(stream, &u);
    }
    ESP_LOGI(TAG, "page and control on :80, video on :81");
}
