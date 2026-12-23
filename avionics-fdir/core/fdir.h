/* Redundancy management for a set of three like sensors (IMU gyro, IMU accel, barometer).
 *
 * Mid-value select with three channels, monitored mean with two, analytical tie-break when
 * two disagree, and per-channel monitors (range, stale, stuck, miscompare) with up/down
 * persistence counters. Requirements: docs/REQUIREMENTS.md (IDs in the comments below).
 *
 * No dynamic memory, no recursion, fixed-size types (FDIR-ROB-03). Not thread-safe: call
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (78 of 87 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//

#endif
