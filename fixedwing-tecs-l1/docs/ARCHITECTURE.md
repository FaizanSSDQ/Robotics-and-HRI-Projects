# Architecture

## The model (`model.py`)

State (13): position NED, body velocity (u, v, w), quaternion body → NED, body rates (p, q, r).
Forces and moments follow Beard and McLain, *Small Unmanned Aircraft* (2012), chapter 4:

- **Lift and drag** in the stability frame, rotated into the body frame by the angle of attack.
  Lift blends from linear (`CL0 + CLα α`) to flat-plate (`2 sin²α cos α`) around α0 = 0.47 rad
  (the book's sigmoid, M = 50). Drag is a parabolic polar, `CDp + (CL0 + CLα α)² / (π e AR)`.
- **Side force, roll and yaw moments** from sideslip, body rates and the surfaces.
- **Thrust** from the book's simple propeller model, `0.5 ρ S_prop C_prop ((k_motor δt)² − Va²)`,
  with k_motor = 30. This is my choice, not the book's: with the book's value the aircraft
  climbs at 20+ m/s and the throttle never saturates. With 30 it trims from 16 to 28 m/s and
  climbs at about 5.5 m/s at 25 m/s.
- **Wind** is steady plus first-order gusts (a stand-in for the Dryden model). Every aero term
  uses the air-relative velocity.

All coefficients, the mass and the inertia are those of the Aerosonde parameter file in the
book's companion code (`mavsim_public`, `parameters/aerosonde_parameters.py`).

`trim(af, Va, γ)` solves for angle of attack, elevator and throttle in wings-level flight
(Newton's method, numerical Jacobian). It is used to start each flight and for the controllers'
feed-forward terms.

## Attitude loops (`control.py`)

The roll and pitch dynamics at 25 m/s reduce to second-order transfer functions (Beard and
McLain §5.4):

```
roll    φ'' = −a_φ1 φ' + a_φ2 δa             a_φ1 = 22.6 /s, a_φ2 = 131
pitch   θ'' = −a_θ1 θ' − a_θ2 θ + a_θ3 δe     a_θ1 = 5.3 /s, a_θ2 = 100, a_θ3 = −36
```

Choosing a natural frequency and damping gives kp and kd directly. One surprise: this
airframe's roll mode is so damped (a_φ1 = 22.6 /s) that the formula asked for a *negative* roll
kd, i.e. feedback that removes damping. I set it to 0. Pitch uses ω = 12 rad/s, ζ = 0.7, the
trim elevator as feed-forward and a slow integrator. The rudder holds zero sideslip (PI).

## TECS

Everything in specific energy rate per unit weight (m/s):

```
ḣ_dem  = clamp((h_dem − h) / 5 s,  −4, +4)          V̇_dem = clamp((V_dem − V) / 3 s, ±1.5)
STE    = ḣ + V V̇ / g                               throttle = trim + k_ff STE_dem + k (STE_dem − STE) + ∫
SEB    = w ḣ − (2 − w) V V̇ / g                      pitch    = θ_trim + (SEB_dem + k (SEB_dem − SEB)) / V + ∫
w      = clamp((V − 18) / 3, 0, 1)                  (speed priority near the 18 m/s minimum)
```

The throttle changes the total energy; the pitch moves energy between height and speed and
cannot create any. That is why a speed change no longer costs height: the throttle is told
about it through STE.

**The weak-motor case.** With k_motor dropped to 21 and a climb of 100 m demanded, both demands
saturate: ḣ_dem = +4 and V̇_dem = +1.5 (the speed has fallen below 25). The pitch loop then
settles where SEB = SEB_dem. At V = 20.4 m/s, w = 0.8:

```
SEB_dem = 0.8 · 4 − 1.2 · 20.4 · 1.5 / 9.81 = −0.54        →  steady state: ḣ = −0.54 / 0.8 ≈ −0.7 m/s
```

That is the descent we saw (0.84 m/s measured; the speed is not quite steady). TECS is doing
what it was told: split the shortfall by the weight. A real autopilot needs a layer above it
that sees "throttle at maximum, still below the target" and changes the targets.

## L1 guidance (`guidance.py`)

**Lines** (the PX4 form): `η = η1 + η2`, where η2 is the angle from the ground velocity to the
line and `η1 = asin(−xtrack / L1)`, limited to 45° (the capture angle). Ground velocity, not
airspeed, so the wind is handled without knowing it.

**Loiter:** the target is where the L1 circle around the aircraft cuts the loiter circle, ahead
in the loiter direction. Far outside, the aircraft flies to the nearest point of the circle;
deep inside, out along the radius.

**Pure pursuit, the same geometry.** A car's pure pursuit steers along the arc through the car
and a look-ahead point: curvature `2 sin η / L`. L1 commands that arc's lateral acceleration,
`2 V² sin η / L1`, and scales L1 with the speed (`L1 = ζ T V / π`). For a circle of radius R,
a point on the circle sees `sin η = L1 / 2R`, so the command is exactly `V² / R`.

**Mission:** a leg ends within 60 m of its end point or when the end point is behind the
aircraft. After the last leg, it loiters at the last waypoint.

## ROS 2

| Node | In | Out |
|---|---|---|
| `sim_node` | /fw/controls | /fw/odom (pose ENU in `map`, twist FLU in `base_link`), /fw/air_data, 100 Hz |
| `autopilot_node` | /fw/odom, /fw/air_data, /fw/mission | /fw/controls (one per odometry message), /fw/l1_target, /diagnostics |
| `mission_pub` | parameter `waypoints` | /fw/mission (nav_msgs/Path, transient local) |

The model works in aerospace frames (NED, body forward-right-down); ROS uses ENU and
forward-left-up (REP 103). `frames.py` converts both ways and a test checks the round trip.
The autopilot node does nothing until it has a mission and air data; an empty Path is ignored
with a warning.

## Bugs found on the way

1. **Wrong coefficients.** My first airframe mixed values from two different aircraft in the
   book. I replaced every number with the companion code's Aerosonde file.
2. **A dead clause in TECS.** An extra "no climbing below v_min" rule changed nothing that the
   weight w did not already do. A mutation test showed the tests could not tell it was there,
   so I removed it.
3. **A "fly to waypoint" test that proved nothing.** Started on the line, the baseline stays
   near it until close to the waypoint, so the test passed for both controllers. The real
   difference shows after a corner, when the aircraft is off the line; the test now starts
   200 m off it.
