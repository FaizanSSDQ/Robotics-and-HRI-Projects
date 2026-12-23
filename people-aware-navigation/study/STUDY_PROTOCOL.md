# Study protocol: does a people-aware robot feel better to walk past?

Version 0.1, written before any data collection. Pilot with healthy adults.

## Research questions

- **RQ1:** When people walk past a small mobile robot in a corridor, do they rate the passes as
  more comfortable when the robot uses personal-space costs and yields (social mode) than when
  it treats them as moving obstacles (baseline)?
- **RQ2:** Does the social mode change how people walk: their closest distance to the robot,
  how far they step aside, and how much they slow down?
- **RQ3:** How do people describe the robot's behaviour in each mode (polite, hesitant,
  in the way, predictable)?

## Hypotheses

- **H1:** Pass comfort ratings are higher in social mode than in baseline.
- **H2:** In social mode participants slow down less and step aside less, because the robot
  stands still while they pass.
- **H3:** The robot takes longer to reach its goal in social mode (the cost of being polite).
  The simulation predicts this; the study measures how much.

RQ3 is exploratory, with no hypothesis.

## Design

- Within-subject, two conditions: **baseline** and **social** (`run.py --mode baseline / social`).
  Detection, tracking, speed limit and safety stop are identical; only the planning and the
  yielding differ.
- Order counterbalanced (baseline first for odd participant numbers).
- The participant is not told what differs between the two "sessions", only that the robot's
  software is different.
- Pilot sample: 12 to 16 adults. The pilot estimates effect sizes and tests the procedure; it is
  not powered for confirmatory tests.

## Setting

- A corridor or a cleared lab aisle, 2–3 m wide and at least 8 m long, mapped beforehand with
  lidar-mapping-navigation (no people in it while mapping).
- Two tape marks on the floor 7 m apart: the participant's turning points. The robot drives
  between two goals 6 m apart, along the same line, in the opposite direction.
- The experimenter holds the emergency stop (a key on the laptop that stops the base, and the
  power switch).

## Procedure (about 40 minutes)

| Step | Time | What happens |
|---|---|---|
| 1 | 5 min | Information sheet, questions, consent form, demographics |
| 2 | 3 min | The robot is shown standing still; the participant may touch it. Safety: it is slow (0.25 m/s), stops for people in front, and the experimenter can stop it at any time. |
| 3 | 2 min | Practice: two walks with the robot switched off, to get used to the route |
| 4 | 10 min | **Condition 1.** The participant walks between the marks at their normal pace, carrying a cup of water (a reason to walk steadily). The robot drives the other way. 6 passes. After each pass, the participant says a number for "How comfortable was that pass?" (1–7); the experimenter writes it down. |
| 5 | 4 min | Questionnaire for condition 1 |
| 6 | 10 min | **Condition 2**, same structure |
| 7 | 4 min | Questionnaire for condition 2 |
| 8 | 5 min | Semi-structured interview; debrief, including what differed |

## Measures

| Measure | When | Source |
|---|---|---|
| **Pass comfort** (primary, 1–7) | after each of the 6 passes | spoken, written down by the experimenter |
| RoSAS discomfort (6 items) | after each condition | QUESTIONNAIRES.md |
| Godspeed perceived safety (3 items) | after each condition | QUESTIONNAIRES.md |
| Closest distance robot–participant | each pass | robot log (`run.py --log`): tracked person vs robot pose |
| Sideways step of the participant | each pass | robot log: participant's largest distance from the straight line between the marks |
| Participant's walking speed near the robot vs far from it | each pass | robot log |
| Robot time per leg, time spent yielding or waiting | each leg | robot log |
| Interview | end | QUESTIONNAIRES.md |

The robot's own tracker is the measuring instrument for the walking measures. Before the pilot
it is checked against the tape: a lab member stands at marked spots 0.5–4 m from the robot and
walks along a taped line; the logged positions must agree within 10 cm, or the walking
measures are reported as approximate.

## Data and privacy

- **No video or images.** The LiDAR records distances only; the log holds positions, not
  identities.
- Data kept: pass ratings, questionnaires, the robot's CSV log, interview audio (transcribed,
  then deleted).
- Participants are identified by a code (P01 …). The key linking codes to names is stored
  separately and deleted after the study.
- Participants may stop at any time without giving a reason.
- Ethics approval from the institutional review board is required before any session.

## Staged plan

1. Bring-up on the robot (docs/HARDWARE.md), including the tracker check above.
2. Two dry runs with lab members (not analysed): route, timing, safety stop.
3. Pilot, 12–16 participants.
4. Revise. Later studies: crossing at a junction, groups, the keep-left rule with participants
   used to keeping left, and the robot carrying out a real errand.
