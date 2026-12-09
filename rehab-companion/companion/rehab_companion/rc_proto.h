/*
 * rc_proto.h -- BLE payloads between the arm band (GATT server) and the
 * companion robot or a PC logger (GATT clients). All integers little endian.
 *
 *   Service   5c1e0001-8d6b-4a2f-9e53-7b1a3f0c2d41
 *   CONTROL   5c1e0002-...  write        commands, below
 *   LIVE      5c1e0003-...  notify 20 Hz  8 B: seq u16, angle 0.1 deg i16,
 *                                          velocity deg/s i16, state u8, reps u8
 *   REP       5c1e0004-...  notify        10 B: index u8, flags u8, rom 0.1 deg u16,
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (107 of 119 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
#endif

#endif /* RC_PROTO_H_ */
