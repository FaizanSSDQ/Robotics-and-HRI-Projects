# Study protocol: does a body help a remote student take part in a lab?

Version 0.1, written before any data collection. Pilot.

## Research questions

- **RQ1:** Does a remote student take part more in a hands-on lab session through the robot
  than through a video call?
  - *Take part* means: questions asked, hand raises, and contributions the instructor responds to.
- **RQ2:** Does the robot change the student's sense of being present with the instructor and
  the other students?
- **RQ3:** How do the instructor and the student experience the robot's signals: the raised
  hand, gaze, gestures, moving to a bench?

## Hypotheses

- **H1:** More questions and hand raises per session through the robot than through the call.
- **H2:** Shorter instructor response time to the robot's raised hand than to a spoken "excuse me"
  over the call.
- **H3:** Higher co-presence and attentional engagement (Networked Minds) through the robot.

## Design

- **Within-subject:** each participant joins two live mini-labs remotely.
  - **Call:** a laptop on the bench runs a video call, with the camera facing the instructor's demo area.
  - **Robot:** the robot at the same bench position. The audio comes through the same call on the same laptop.

  Audio, bench position, instructor and lab content type are identical. Only the embodiment
  differs.
- Two mini-labs of matched difficulty, both on the ESP32:
  - Lab X: read a button with an interrupt and debounce it;
  - Lab Y: dim an LED with PWM from a potentiometer.

  Lab order and condition order are counterbalanced (2 × 2 Latin square).
- **In the room:** an instructor and two confederate "students" working at neighbouring benches.
  The confederates follow a script: one asks a question at a fixed time, and one has a working
  circuit the remote student can look at.
- **Participants:** 12 adults with basic programming experience. Nobody enrolled in a course
  taught by the researchers, to avoid any pressure to take part. Remote participation is
  simulated: the participant sits in another room.

## Procedure (about 60 minutes)

| Step | Time | What happens |
|---|---|---|
| 1 | 5 min | Information sheet, consent, demographics, prior experience with video calls and robots |
| 2 | 5 min | Training on the page: look, presets, gestures, hand, driving. Same length for the call condition (how to mute and unmute, and use the chat). |
| 3 | 15 min | Mini-lab 1, taught live; observer tally running |
| 4 | 5 min | Questionnaire |
| 5 | 15 min | Mini-lab 2, other condition |
| 6 | 5 min | Questionnaire (plus SUS after the robot condition) |
| 7 | 10 min | Interview with the participant; separate short interview with the instructor after each session day |

## Measures

| Measure | Source |
|---|---|
| Questions asked by the remote student | observer tally (live), checked against the call's audio |
| Hand raises, instructor response time | robot event log (`hand_raise`, `hand_ack`); in the call condition, the observer times from the student's "excuse me" or chat message to the instructor's response |
| Looks, gestures, driving | robot event log (robot condition only, descriptive) |
| Task completion | did the circuit work at the end; time to a working circuit |
| Co-presence, attentional engagement | Networked Minds Social Presence Inventory, two subscales |
| Usability | SUS, robot condition |
| Experience | interviews (participant, instructor) |

## Data and privacy

- **No video is recorded:** the robot does not record, and the call is not recorded. The call
  audio may be recorded only to check the observer tally, if the participant agrees separately.
  It is deleted after checking.
- Kept:
  - the robot event log;
  - observer tally sheets;
  - questionnaires;
  - interview audio until transcribed.
- Codes P01 … only. Confederates and the instructor are research staff who consent separately.
- Participants may stop at any time. The instructor's emergency-stop button and the robot's own
  safety limits are explained before the session.
- Ethics approval is required before any session.

## Staged plan

1. Bench bring-up and the safety checks in `docs/HARDWARE.md`.
2. Two dry runs with lab members: lab timing, confederate script, observer tally reliability
   (two observers, agreement checked).
3. Pilot, 12 participants.
4. Next: real remote students in a running lab course, over several weeks, with the instructor's
   perspective as a main outcome.
