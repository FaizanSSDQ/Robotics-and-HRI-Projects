"""Requirements traceability: docs/REQUIREMENTS.md <-> tests/test_fdir.c <-> its output.

    ./build/test_fdir > build/test_output.txt
    python tools/trace.py build/test_output.txt       # writes docs/TRACE.md

A requirement passes when every test tagged with it printed PASS. FDIR-ROB-03 and ROB-04 are
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (77 of 85 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#
if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "build", "test_output.txt")))
