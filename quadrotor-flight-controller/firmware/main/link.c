/*
 * link.c - Wi-Fi access point and MAVLink over UDP.
 *
 * The quad is the access point (CONFIG_FC_WIFI_SSID); the laptop running the
 * ROS 2 bridge joins it. MANUAL_CONTROL arrives on CONFIG_FC_UDP_PORT;
 * telemetry goes back to whoever sent the last valid packet.
 *
 * The receive task runs on core 0 with Wi-Fi. It hands the sticks to the
 * control loop on core 1 under a spinlock; the control loop never blocks on
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (113 of 125 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
    uint8_t b[FC_MAV_MAX_FRAME];
    send(b, fc_mav_heartbeat(&s_tx, b, armed, mav_state, custom_mode));
}
