/*
 * tp_proto.h - remote commands (one short text line per WebSocket message)
 * and the session event log used for participation metrics.
 *
 *   D <v> <w>       drive, normalised -1..1 (repeat at 10 Hz while driving)
 *   H <pan> <tilt>  head to an absolute pose, degrees
 *   C <fx> <fy>     look where the video was clicked, 0..1 from top-left
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (87 of 97 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//
const char *tp_ev_name(tp_ev_type_t t);

#endif /* TP_PROTO_H */
