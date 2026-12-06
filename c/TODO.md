# C day checklist

The steps for one day in C. `N` is the day number and `NN` is the same number with two digits, such as `3` and `03`. The commands run from the repository root and need CMake, Ninja and MinGW on `PATH` (see Prerequisites in the [README](../README.md)).

## Set up

- [ ] Create the day: `python aoc.py new c N`. This makes `c/dayNN/` and `inputs/dayNN/`, and never overwrites anything.
- [ ] Save the puzzle input as `inputs/dayNN/input.txt`.
- [ ] Save the example from the puzzle text as `inputs/dayNN/example.txt`.

## Part 1

- [ ] In `c/dayNN/solution_test.c`, replace `AOC_TODO` in `expected_part1` with the example answer.
- [ ] Write `part1` in `c/dayNN/solution.c` and delete its `(void)input;` line. The helpers in [`common/aoc.h`](common/aoc.h) cover splitting lines, dynamic arrays, hash maps and checked allocation.
- [ ] Free everything `part1` allocates, with `free`, `aoc_lines_free`, `aoc_array_free` or `aoc_map_free`.
- [ ] Pass the example: `python aoc.py test c N`.
- [ ] Get the answer with `python aoc.py run c N` and submit it.

## Part 2

- [ ] Replace `AOC_TODO` in `expected_part2` with the example answer. If part 2 has its own example, save it as `inputs/dayNN/example2.txt` and change part 2's file name in the test to `example2.txt`.
- [ ] Write `part2`, delete its `(void)input;` line and free what it allocates.
- [ ] Pass both examples: `python aoc.py test c N`.
- [ ] Get the answer with `python aoc.py run c N` and submit it.

## Before committing

- [ ] Build everything and run every C test: `python aoc.py test c`. Warnings are errors, so this also covers `python aoc.py lint c`.
- [ ] Check line endings and that no inputs are tracked: `python aoc.py lint files`.
- [ ] Fill in the day's row in the Progress table in the [README](../README.md): `C`, the stars, and the time and memory complexity.
- [ ] Optional: add a write-up, copying the template from the comment under Write-ups in the [README](../README.md).
- [ ] Store the examples for CI: `python aoc.py upload-examples`.
- [ ] Commit `c/dayNN/` and `README.md`, then push.
- [ ] Check that CI passes. The gcc and clang jobs run the tests under AddressSanitizer and UBSan, which MinGW does not have, so CI is where memory bugs show up.
