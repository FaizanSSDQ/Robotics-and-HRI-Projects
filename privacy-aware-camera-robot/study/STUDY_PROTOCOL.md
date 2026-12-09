# Study protocol: can bystanders tell what a camera robot is sending?

Version 0.1, written before any data collection. Pilot with healthy adults.

## Research questions

- **RQ1:** How accurately can a person next to the robot tell what the remote viewer can see
  (nothing, a head count, blurred video, their face)?
- **RQ2:** Does adding a physical lens shutter and head posture to the light (condition B)
  improve that accuracy, speed and confidence, compared with the light alone (condition A)?
- **RQ3:** How comfortable do people feel with each condition, and how do they experience
  being *asked* for consent by a robot?

## Hypotheses

- **H1:** Comprehension accuracy is higher in B than in A.
- **H2:** The largest gain is for SHUTTER versus PRESENCE. With the light alone, "off" and
  "counting people" are easy to confuse, while a closed shutter and a bowed head are not.
- **H3:** Privacy comfort is higher in B than in A.

RQ3 is exploratory, with no hypothesis.

## Design

- Within-subject, two conditions:
  - **A:** light only. The shutter stays open and the head does not bow.
  - **B:** light + shutter + posture.
- The privacy rules, timings and web viewer are identical in both. Only the signals differ.
- Condition order is counterbalanced (AB / BA, alternating by participant number).
- Two different mode scripts (S1, S2) prevent learning the order. Each covers every mode
  twice, and script order is counterbalanced against condition.
- Pilot sample: 12 to 16 adults. The pilot estimates effect sizes and tests the procedure; it is
  not powered for confirmatory tests.

## Setting

- A lab bench, with the robot about 1 m from the participant, at the side.
- The remote viewer is in another room and is a member of the research team acting as a
  "teaching assistant" who checks the participant's circuit through the robot.
- The participant does not see the viewer screen during the conditions.

## Procedure (about 45 minutes)

| Step | Time | What happens |
|---|---|---|
| 1 | 5 min | Information sheet, questions, consent form, demographics |
| 2 | 5 min | Training: the experimenter shows each mode once with its light, and explains the button. In B, the shutter and posture are shown too. The participant tries the button. |
| 3 | 12 min | **Condition 1.** Bench task: assemble a small LED circuit from a diagram. The robot follows the mode script. At 8 probe points a tablet chimes and asks the probe question. One consent request happens during the condition; the participant may accept or decline. |
| 4 | 4 min | Questionnaire for condition 1 |
| 5 | 12 min | **Condition 2**, same structure with the other script and a second circuit |
| 6 | 4 min | Questionnaire for condition 2 |
| 7 | 8 min | Semi-structured interview; debrief |

## Measures

| Measure | When | Source |
|---|---|---|
| **Comprehension accuracy** (primary) | 8 probes per condition | tablet answer vs robot state logged by `privacy_client.py watch` |
| Response time | each probe | tablet |
| Confidence (1–5) | each probe | tablet |
| Privacy comfort (5 items, 7-point) | after each condition | QUESTIONNAIRES.md, study-specific, reliability reported |
| Godspeed perceived safety (3 items) | after each condition | QUESTIONNAIRES.md |
| Consent decision and time to decide | once per condition | robot audit log |
| Button use outside probes | continuous | robot audit log |
| Interview | end | INTERVIEW section of QUESTIONNAIRES.md |

The robot state at each probe is taken from the CSV written by `privacy_client.py watch`. It is
never reconstructed from the script, because the participant may change the mode with the
button. Probes where the participant changed the mode within the previous 10 s are
analysed separately, because they knew the answer.

## Data and privacy

- **No video is recorded by the study.** The viewer laptop shows the stream but does not store
  it. Redaction is set to solid fill for the study.
- Data kept:
  - probe answers;
  - questionnaire answers;
  - the robot's status CSV and audit log (states only, no images);
  - interview audio, transcribed and then deleted.
- Participants are identified by a code (P01 …). The key linking codes to names is stored
  separately and deleted after the study.
- Participants may close the camera with the button at any time without explanation, or stop
  the session.
- Ethics approval from the institutional review board is required before any session.

## Staged plan

1. Bench bring-up: all modes, light, shutter and posture checked from the participant's seat.
2. Two dry runs with lab members (not analysed): probe timing, script length, tablet.
3. Pilot, 12–16 participants.
4. Revise. A larger study would add a recorded-stream scenario, a deployment in a real
   teaching lab over several weeks, and bystanders who are not the robot's "target".
