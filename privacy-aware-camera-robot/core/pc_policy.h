/*
 * pc_policy.h - who may see what, decided on the robot.
 *
 * Four modes, from most to least private:
 *
 *   SHUTTER    camera stopped, lens covered, nothing leaves the robot
 *   PRESENCE   camera runs, only "how many people, where" leaves
 *   BLURRED    video leaves, every face redacted
 *   CONSENTED  video leaves, faces of the people who consented are shown,
 *              everyone else (bystanders, newcomers) stays redacted
 *
 * Rules the code enforces (each one has a host test):
//
// ------------------------------------------------------------------
//  © 2026 Faizan Saleem Siddiqui. All rights reserved.
//  Request Full Access to Author: Faizan Saleem Siddiqui
//  Email: faizansaleemsdq@yahoo.com
//  (154 of 171 lines of this file are hidden by the author)
// ------------------------------------------------------------------
//

void pc_button_init(pc_button_t *b, uint32_t long_ms, uint32_t min_ms);
pc_btn_event_t pc_button_update(pc_button_t *b, bool pressed, uint32_t now_ms);

#endif /* PC_POLICY_H */
