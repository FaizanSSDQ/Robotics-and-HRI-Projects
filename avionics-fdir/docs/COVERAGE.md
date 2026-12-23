# Structural coverage

`make coverage` (gcc `--coverage`, `gcov -b -c`), from `tests/test_fdir.c` only. The Python
tests and the campaign are not counted.

| File | Lines | Branches executed | Branches taken |
|---|---|---|---|
| core/fdir.c | 100 % of 165 | 100 % of 146 | 99.32 % (145 of 146) |
| core/fdir_ana.c | 100 % of 50 | 100 % of 14 | 100 % of 14 |
| core/fdir_unit.c | 100 % of 84 | 100 % of 88 | 98.86 % (87 of 88) |

This is branch coverage, not MC/DC (DO-178C level A asks for MC/DC).

## The two untaken branches

**`fdir.c`, `latch()`: `if (!c->latched)` is never false.** Every caller checks `latched`
first. The guard is kept on purpose: if a future caller forgets, the first fault reason must
not be overwritten (FDIR-MON-07). Removing it would make the coverage 100 % and the code less
robust; I kept it and documented it here.

**`fdir_unit.c`: `bar->n_vote == 2u` is never false when reached.** The expression is
`valid && (n == 3 || n == 1 || (n == 2 && spread small))`. A valid set has 1, 2 or 3 channels
in the vote, so when the first two terms are false, `n` is 2. The check is written out so the
expression reads as the rule it implements.

## How the tests were checked

Coverage says a line ran, not that a test would notice it being wrong. Each of these changes
was made on purpose, and the tests failed:

| Change | Failing checks |
|---|---|
| Persistence resets instead of counting down | 1 |
| Tie-break picks the channel closer to the reference | 6 |
| Median replaced by the first channel | 6 |
| Stale monitor removed | 3 |
| NaN check removed from the range monitor | 2 |
| Tie-break margin removed (any ratio > 1 latches) | 1 |
| Coast limit removed | 2 |
| Last baro not trusted | 2 |
| `latched_at` returned for an unlatched channel | 1 |
