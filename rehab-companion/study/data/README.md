# Study data

**No real participant data is stored in this repository.**

| File | What it is |
|---|---|
| `example_synthetic_log.txt` | **Synthetic.** Generated to test `tools/analyze_session.py`; the same format as the robot's serial log |
| `example_synthetic_survey.csv` | **Synthetic.** Generated questionnaire scores in the format of `survey.csv` |

Run `python tools/analyze_session.py --demo` to see the analysis output on these files.

Real data (when the pilot runs) stays on the researcher's encrypted storage, under
pseudonymous IDs, as described in the study protocol and the consent form.
