# Analysis plan

Written before data collection. Deviations will be reported as such.

## Data preparation

- For every probe, the true state is the robot's logged mode at the tablet timestamp. Clocks are
  synchronised at the start of each session; the tolerance is ±1 s.
- A probe is excluded when the state changed within 2 s before it, because the answer would be
  ambiguous.
- Probes where the participant pressed the button within the previous 10 s are flagged as
  *self-changed* and analysed separately.
- A participant is excluded only when the session is incomplete (fewer than 6 valid probes in a
  condition). The number of exclusions is reported.

## RQ1 and H1: comprehension accuracy

- **Primary:** mixed-effects logistic regression at the probe level:

  `correct ~ condition + true_mode + order + (1 | participant)`

  Report the odds ratio for condition B vs A with a 95 % CI.
- **Supporting:** per-participant accuracy per condition; paired Wilcoxon signed-rank test;
  matched-pairs rank-biserial effect size.
- With 12–16 participants, a non-converging model falls back to the Wilcoxon test. This is
  decided now, not after seeing the data.

## H2: which modes are confused

- 4 × 4 confusion matrices (true state vs answer), one per condition, reported as counts.
- Planned contrast: SHUTTER/PRESENCE confusions in A vs B (McNemar test at the participant
  level, or descriptive if fewer than 10 discordant pairs).

## H3: comfort and safety

- Privacy comfort and Godspeed perceived safety: paired Wilcoxon, B vs A, with rank-biserial
  effect sizes.
- Cronbach's α for the comfort items, per condition.

## Secondary

- Response time (correct probes only): log-transformed; mixed model or paired comparison of
  participant medians.
- Confidence vs accuracy: are people confidently wrong in A? Calibration plot per condition.
- Consent: proportion accepting, time to decide, and the consent experience items, descriptive.

## Qualitative (RQ3)

Thematic analysis of the interviews (see QUESTIONNAIRES.md). Themes are reported with the
number of participants who raised each one. No percentages, given the sample size.

## Reporting

- All tests two-sided, α = 0.05.
- The pilot is not powered: effect sizes and intervals are the main result, and p-values are
  reported but not used to claim confirmation.
- Analysis code and anonymised probe-level data are released with the paper, if participants
  consent to data sharing.
