# Analysis plan (written before data collection)

## Data

| Source | File | Unit |
|---|---|---|
| Robot log | serial capture, one text file per participant | one row per event |
| Questionnaires | `study/data/survey.csv` | participant × condition |
| Tally sheet | `study/data/tally.csv` | participant × condition: repetitions counted by the experimenter |
| Interviews | transcripts (not in the repository) | participant |

## Quantitative

- **Per set** (from the log): repetitions, mean range as % of target, share of good repetitions,
  mean duration, too-fast count, idle prompts, set time. `tools/analyze_session.py` computes them.
- **Comparison** social vs neutral, paired by participant: **Wilcoxon signed-rank test**
  (small sample, ordinal questionnaire scores), exact p for n ≤ 20, effect size r = Z / √n.
  Report medians and interquartile ranges per condition.
- **Order effect:** compare the first and the second set regardless of condition with the same test.
  If there is a strong order effect, report the conditions separately for each order group.
- **Measurement agreement (RQ5):** repetitions counted by the band vs the tally sheet.
  Report the percentage agreement and every disagreement with its cause.
- A pilot of 10 to 12 people is for effect-size estimates and feasibility. p-values are
  reported but not used to claim an effect.

## Qualitative

Reflexive thematic analysis of the interviews (INTERVIEW_GUIDE.md). Integrate it with the numbers:
for each research question, show where the interviews explain, confirm or contradict the measures.

## What would change the design

- Agreement below 95 % → improve the detector before any further study.
- Feedback repeatedly described as patronising or wrong → revise the rules and wording, then a second pilot.
- No difference in motivation but a clear preference in the interviews → longer home deployment
  (novelty and habituation need weeks, not minutes).
