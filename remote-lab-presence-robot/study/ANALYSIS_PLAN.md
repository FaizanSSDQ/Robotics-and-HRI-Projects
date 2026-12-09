# Analysis plan

Written before data collection. Deviations will be reported as such.

## Primary: participation (H1)

- **Outcome:** questions + attention requests by the remote student per session, from the
  observer tally. The robot's hand raises count as attention requests.
- **Test:** paired comparison robot vs call.
  - Wilcoxon signed-rank test, with the matched-pairs rank-biserial effect size.
  - Secondary model: Poisson mixed model `count ~ condition + lab + order + (1 | participant)`.
    If it does not converge or is over-dispersed, the Wilcoxon test is the reported result.
    This is decided now, not after seeing the data.

## H2: response time

- **Robot:** `hand_raise` → `hand_ack` from the event log.
- **Call:** request → instructor response, from the observer's timer.
- Median per participant per condition, compared with the Wilcoxon test.
- Requests that are never answered are counted separately and reported, not dropped.

  The measurement method differs between conditions (log vs observer), so this comparison is
  reported with that caveat. In the dry runs the observer also times robot hands, to estimate the
  offset between the two methods.

## H3: social presence

Co-presence and attentional engagement subscale means: Wilcoxon, robot vs call, with effect
sizes and α per condition.

## Secondary and descriptive

- Robot use: looks per minute (preset vs click), gestures per minute, driving share, safety stops
  (`session_metrics.py`).
- Task completion: McNemar test on working / not working (descriptive if fewer than 10 discordant
  pairs); time to a working circuit.
- SUS: mean and range.
- Session question items: medians per condition.
- Lab X vs Lab Y difficulty check: completion rates by lab, regardless of condition.

## Qualitative

Thematic analysis of the participant and instructor interviews. Themes are reported with the
number of people who raised each one.

## Reporting

- Two-sided tests, α = 0.05.
- This is a pilot: the main results are effect sizes and intervals, and the sample size for a
  follow-up study is computed from them.
- Exclusions: a session with a technical failure longer than 3 minutes (network down, robot
  reset) is excluded from H1 and H2, and every exclusion is reported.
