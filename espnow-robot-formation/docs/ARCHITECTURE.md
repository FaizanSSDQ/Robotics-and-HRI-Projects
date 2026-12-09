# Architecture

![One robot's loop](img/system.png)

## Layers

| Layer | Files | Runs on |
|---|---|---|
| Formation core, C11 | `core/mf_proto.c`, `core/mf_team.c`, `core/mf_formation.c` | robots and host tests |
| Robot core, C11 | `../diff-drive-ekf-robot/core/` (EKF, wheel PI, waypoints, text protocol) | robots and host tests |
| Board drivers | `../diff-drive-ekf-robot/firmware/main/` (BMI270, encoders, DRV8833) | ESP32-S3 |
| Radio, tasks | `firmware/main/radio.c`, `app_main.c` | ESP32-S3 |

## Packet (`mf_proto.c`)

32 bytes, little-endian, packed field by field (no struct casts):

| Byte | Field | Notes |
|---|---|---|
| 0–1 | `'M' 'F'` | magic |
| 2 | version | 1 |
| 3 | team | robots ignore other teams |
| 4, 5 | id, role | id < 8; role 0 leader, 1 follower |
| 6, 7 | formation, flags | flags: lost leader, waiting, keeping distance, run |
| 8–9 | sequence | u16, wraps |
| 10–29 | x, y, θ, v, ω | float32; range-checked on receipt, NaN and infinity rejected |
| 30–31 | slot error | u16, mm |

## Peer table (`mf_team.c`)

- The receive callback runs in the Wi-Fi task. It only copies the packet with an arrival time
  into a queue. The control task drains the queue every 10 ms, so the table has a single owner
  and needs no lock.
- Sequence numbers: a packet with the same or an older sequence number (within 1000) is
  ignored. A bigger jump backwards means the sender restarted, and it is accepted.
- `mf_team_pose(..., extrapolate)` moves the last pose on along its arc
  (radius v/ω) for the packet's age.

## Follower (`mf_follow_step`)

```
slot     s  = p_L + R(θ_L) · o                     o: slot offset, blended during a change
slot vel ṡ  = v_L · (cos θ_L, sin θ_L) + ω_L · R(θ_L) · (−o_y, o_x) + R(θ_L) · ȯ
point    p  = (x, y) + d · (cos θ, sin θ)          d = 0.10 m
u = ṡ + k · (s − p)                                k = 1.5 /s, |u| ≤ 0.3 m/s
v = u · (cos θ, sin θ),   ω = u · (−sin θ, cos θ) / d
```

The point p obeys ṗ = u exactly, so the error decays as e^(−kt) whatever the leader does. The
feed-forward term makes the steady error zero. Without it, the follower trails its slot by
|ṡ|/k = 10 cm at 0.15 m/s; the test measures 10.8 cm rms. The heading is not controlled
directly. While the formation moves, it lines up with the direction of travel.

Formation change: the offset moves from the old slot to the new one along a smoothstep curve
over 4 s, and ȯ is part of the feed-forward.

**Avoidance**, inside `avoid_r` = 0.38 m of another robot (position extrapolated): with r̂ the
unit vector toward it and t̂ the tangent on the slot's side,

```
k = 1 − (dist − 0.24) / (0.38 − 0.24),  clamped to 0..1
u += k · (u · r̂) · (t̂ − r̂)          only if u · r̂ > 0
```

At the edge nothing changes. At 24 cm all motion toward it becomes motion around it.

## Separation (`mf_separation`)

Applied by every robot, after everything else. Speed toward another robot:
c = v · (heading · r̂). It is limited to √(a · (dist − 0.24)), with a = 0.4 m/s². That is
the speed from which the robot can stop in **half** the gap, because the other robot may be
closing in too. A robot driving past another sideways is not slowed.

## Leader (`mf_leader_scale`)

```
followers heard in the last 5 s are members
any member silent > 0.5 s           → scale 0
worst member slot error e           → scale = 1 − (e − 0.15) / (0.40 − 0.15), clamped
v, ω of the leader's own path       × scale × separation
```

Scaling v and ω together keeps the leader on the same path, only slower.

## Timing

| Core | Task | Rate | Does |
|---|---|---|---|
| 1 | control | 100 Hz (esp_timer) | sensors, EKF, peer table, follower / leader, wheel PI, motors |
| 0 | radio | 20 Hz | broadcast own state |
| 0 | link | 50 Hz | USB commands; odometry lines; team lines every 0.5 s |
| 0 | Wi-Fi | — | ESP-NOW receive callback → queue |

## Simulation (`tests/test_core.c`)

| Element | Model |
|---|---|
| Robots | unicycles at 500 Hz; acceleration ≤ 0.6 m/s² and 6 rad/s²; motor lag 80 ms |
| Odometry | each robot believes in its own pose, integrated with distance scale errors of +0.4 / −0.3 / +0.2 / −0.5 % and rotation scale errors of −0.3 / +0.2 / +0.3 / −0.2 %; 1 cm / 1° placement error |
| Radio | every robot broadcasts every 50 ms, staggered; per-link Gilbert–Elliott loss (5 % good, 80 % bad, 1 % chance a burst starts, 20 % chance it ends); 4 ms delay |
| Leader | still for 3 s, then the race track; its route time advances with its speed scale, so waiting does not change the path |

"True" error is measured from the true poses. "As the robots see it" is the follower's own
`err`.