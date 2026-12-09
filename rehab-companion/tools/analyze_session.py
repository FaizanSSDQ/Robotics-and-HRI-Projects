#!/usr/bin/env python3
"""
analyze_session.py -- from the robot's serial log and the questionnaires to
the tables of the study report. Standard library only.

  python analyze_session.py --log logs/*.txt                 performance per set
  python analyze_session.py --log logs/*.txt --survey study/data/survey.csv
                                                              + paired comparison
  python analyze_session.py --demo                            runs on the clearly
                                                              labelled synthetic
                                                              example files

Performance per set comes from the LOG lines the companion prints:
  LOG,ms,participant,condition,session,event,rep,rom,duration,peak,peaks,flags,reason,face,text
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (179 of 199 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
            print(f"| {m} | {n} | {ms:.1f} | {mn:.1f} | {w:.1f} | {p:.3f} | {r:.2f} |")
        print("\nWith a pilot of this size, report medians and effect sizes; p-values are indicative only.")


if __name__ == "__main__":
    main()
