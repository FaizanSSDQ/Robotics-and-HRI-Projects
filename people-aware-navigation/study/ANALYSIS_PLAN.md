# Analysis plan

Written before data collection. Pilot: report descriptives and effect sizes with confidence
intervals; tests are reported but treated as exploratory.

## Primary

- **H1, pass comfort:** per participant, mean of the 6 pass ratings in each condition. Paired
  comparison social vs baseline: Wilcoxon signed-rank test, effect size r, and the median
  difference with a bootstrap 95 % CI. A linear mixed model (rating ~ condition + order +
  pass number, random intercept per participant) is the planned model for a later, larger study.

## Secondary

- RoSAS discomfort and Godspeed perceived safety: paired Wilcoxon, effect size r.
- **H2:** closest distance, sideways step and speed ratio (near / far) per pass, averaged per
  participant and condition; paired comparisons as above.
- **H3:** robot time per leg and time spent yielding: paired comparison; reported next to the
  simulation's prediction.
- Order effect: condition × order shown in a plot; if large, the first condition only is
  analysed as a between-subject comparison as a check.

## Exploratory

- Interviews: short thematic analysis (two coders on 25 % of transcripts, then one coder),
  themes such as predictability, politeness, hesitation, being in the way.
- Passing side: which side participants passed on, against their stated corridor habit.

## Exclusions, decided now

- Passes where the experimenter pressed the emergency stop: analysed separately, never dropped
  silently.
- Passes where the tracker lost the participant for more than 1 s within 2 m of the robot:
  the walking measures for that pass are left out; the rating is kept.

## Data

Simulation results (`results/sim_results.csv`) are produced by `tools/run_experiments.py` and
are not study data. No participant data exists yet; none will be invented or used as an example.
