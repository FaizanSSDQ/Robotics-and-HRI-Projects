# Study protocol: social vs neutral feedback during arm exercises

**Status:** designed, not yet run. No participant data has been collected. The files in
`study/data/` are synthetic and exist only to test the analysis script.

- [1. Motivation](#1-motivation)
- [2. Research questions and hypotheses](#2-research-questions-and-hypotheses)
- [3. Design](#3-design)
- [4. Participants](#4-participants)
- [5. Apparatus](#5-apparatus)
- [6. Procedure](#6-procedure)
- [7. Measures](#7-measures)
- [8. Ethics and safety](#8-ethics-and-safety)
- [9. Staged plan towards clinical use](#9-staged-plan-towards-clinical-use)
- [10. Limitations](#10-limitations)

## 1. Motivation

After a stroke, recovery of arm function depends on many repetitions of simple exercises,
done at home between therapy sessions. Adherence is low: the exercises are repetitive, there is no
one to say whether a repetition was good, and motivation fades. Socially assistive robots
have been proposed as companions that give feedback and encouragement. Two questions are
still open for low-cost home devices:

- does the *social* part (a face, gestures, a voice-like tone) matter, or would the same
  information as plain numbers work just as well?
- can a cheap wearable measure repetitions well enough for the robot's feedback to be
  correct? Wrong praise or wrong correction would damage trust.

This study isolates the social presentation: both conditions use the same arm band, the
same repetition scoring and the same rules for *when* feedback is given. Only *how* it is
given differs.

## 2. Research questions and hypotheses

| | Question | Measure | Expectation |
|---|---|---|---|
| RQ1 | Does social feedback change motivation? | IMI interest / enjoyment | higher with social feedback |
| RQ2 | Does it change movement quality? | range as % of target, share of good repetitions, repetition duration | no worse; possibly a larger range |
| RQ3 | How is the robot perceived? | Godspeed likeability, animacy, perceived intelligence; SUS | higher likeability and animacy with social feedback, similar usability |
| RQ4 | What feedback helps, annoys or feels patronising, and why? | semi-structured interview | themes, including language and cultural expectations of encouragement |
| RQ5 | Is the band's scoring trustworthy enough? | repetitions counted by the band vs by the experimenter | at least 95 % agreement |

## 3. Design

- **Within-subject**, two conditions:
  - **Social:** expressive face, head nod and tilt, arm wave and cheer, chimes, varied coaching sentences.
  - **Neutral:** repetition counter, live range bar, factual text ("Rep 4/10 86 deg 96 %"), one beep.
- **Counterbalanced order**: odd participant numbers start with social, even with neutral.
- Each condition: one set of 10 elbow flexions, target 90°, minimum duration 1.5 s.
- Two minutes of rest between conditions.

## 4. Participants

- **Pilot:** 10 to 12 healthy adults aged 18 or older, without arm or shoulder pain. Recruited
  from the university community.
- **Exclusion:** current arm, shoulder or neck injury; any condition where arm exercise is
  not advised; previous participation.
- Participants are not patients. The pilot tests feasibility, usability and the study
  procedure, not clinical benefit.

## 5. Apparatus

- Arm band (nRF52840 DK + BMI270 in a strap) on the dominant forearm.
- Companion robot on the table, 50 cm in front of the participant, at eye level when seated.
- Laptop with a serial terminal capturing the robot's log, and the questionnaires.
- Chair without armrests. Table at elbow height for the start position.

## 6. Procedure

| Step | Time | What happens |
|---|---|---|
| 1 | 5 min | Welcome, information sheet, consent form, demographics (age range, handedness, prior experience with robots) |
| 2 | 3 min | Band fitted on the forearm; experimenter demonstrates elbow flexion to 90° and back, slowly |
| 3 | 1 min | Arm relaxed on the table; `rest` captures the rest pose; `pid Pxx` |
| 4 | 2 min | Practice: 3 repetitions without the robot's feedback (`demo` off, robot screen hidden) |
| 5 | 4 min | Condition A (`cond social` or `cond neutral`, `start 0 90 10 15`) |
| 6 | 5 min | Questionnaires for condition A: IMI, Godspeed, SUS, Borg CR10 |
| 7 | 2 min | Rest |
| 8 | 4 min | Condition B |
| 9 | 5 min | Questionnaires for condition B |
| 10 | 10 min | Interview (see INTERVIEW_GUIDE.md), debriefing |

About 45 minutes in total. The experimenter counts repetitions on a tally sheet during
both sets (RQ5) and notes any problems.

**Experimenter script (start of each set):** "The robot will now guide you through ten
slow movements. Move at a pace that is comfortable for you, and stop at any time if
something hurts."

## 7. Measures

| Type | Measure | Source |
|---|---|---|
| Objective | repetitions, mean range (% of target), share of good repetitions, mean duration, too-fast count, idle prompts, set time | robot log (`tools/analyze_session.py`) |
| Objective | counting agreement band vs experimenter | tally sheet |
| Subjective | Intrinsic Motivation Inventory, interest / enjoyment subscale (7 items, 1–7) | QUESTIONNAIRES.md |
| Subjective | Godspeed: likeability, animacy, perceived intelligence (semantic differential, 1–5) | QUESTIONNAIRES.md |
| Subjective | System Usability Scale (10 items, score 0–100) | QUESTIONNAIRES.md |
| Subjective | perceived effort, Borg CR10 (0–10) | QUESTIONNAIRES.md |
| Qualitative | interview, audio recorded only with consent | INTERVIEW_GUIDE.md |

## 8. Ethics and safety

- Run only after approval by the institution's research ethics board.
- Written informed consent (CONSENT_FORM.md); participants may stop at any time without giving a reason.
- **Pseudonymous IDs** (P01, P02, ...) in every log and questionnaire. The key linking IDs
  to names is kept separately and destroyed after the study.
- No video recording. Audio of the interview is recorded only if the participant agrees separately.
- Comfortable range only; the target is a goal, not a requirement. Stop immediately at any pain.
- The robot's sentences never blame the participant. They were reviewed for tone before the study.

## 9. Staged plan towards clinical use

1. **Pilot with healthy adults** (this protocol): feasibility, usability, measurement agreement.
2. **Expert review:** interviews with physiotherapists and occupational therapists about the
   coaching rules, targets and tone; adapt the rules.
3. **Patients:** stroke survivors at home, only with a clinical partner, therapist-set targets and
   separate ethics approval. Multi-week adherence becomes the main outcome.

## 10. Limitations

- Healthy adults move differently from stroke survivors; the results say little about clinical benefit.
- One short session per condition measures novelty as much as motivation; a longer
  deployment is needed for adherence.
- A single forearm sensor cannot detect compensation by the trunk or shoulder.
- The neutral condition still has a device on the table; it is not a "no feedback" control.
