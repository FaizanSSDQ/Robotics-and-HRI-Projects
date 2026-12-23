"""ctypes binding to the C FDIR core (core/*.c built as a shared library).

The node calls the same C code the unit tests and the campaign run, not a Python copy.
Build the library first (`make lib` at the repo root writes build/libfdir.so, or .dll on
Windows) and point the node at it with the `lib_path` parameter or the FDIR_LIB variable.
"""
import ctypes
#
# ------------------------------------------------------------------
#  © 2026 Faizan Saleem Siddiqui. All rights reserved.
#  Request Full Access to Author: Faizan Saleem Siddiqui
#  Email: faizansaleemsdq@yahoo.com
#  (87 of 97 lines of this file are hidden by the author)
# ------------------------------------------------------------------
#

    def ana_alt(self):
        return self.lib.fdir_api_ana_alt(self.h)
