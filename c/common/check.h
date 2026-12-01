/*
 * A small test harness for the day tests. Each day's solution_test.c checks
 * both parts against the puzzle's example answers:
 *
 *     static const int64_t expected_part1 = 1234;
 *     ...
 *     int part1_result = aoc_check_example("Part 1", part1,
 *                                          AOC_INPUT_DIR "/example.txt",
 *                                          expected_part1);
 *
 * A check is skipped rather than failed when its expected answer is still
 * AOC_TODO or its example file is missing. Example files are gitignored, so
 * CI only has them when the AOC_EXAMPLES secret is set (see README.md).
 */
#ifndef AOC_CHECK_H
#define AOC_CHECK_H

#include <stdint.h>

/* Marks an expected answer that has not been filled in yet. */
#define AOC_TODO INT64_MIN

/*
 * Results, which are also the test program's exit code. CMakeLists.txt tells
 * CTest that 77 means skipped.
 */
#define AOC_CHECK_PASSED 0
#define AOC_CHECK_FAILED 1
#define AOC_CHECK_SKIPPED 77

/* A solution part: takes the whole puzzle input and returns the answer. */
typedef int64_t (*AocSolver)(const char *input);

/*
 * Runs solve on the example file at path and compares the answer with
 * expected. Prints one line saying what happened and returns one of the
 * AOC_CHECK_ results.
 */
int aoc_check_example(const char *name, AocSolver solve, const char *path,
                      int64_t expected);

/* Combines two results: any failure fails, otherwise any skip skips. */
int aoc_check_combine(int first, int second);

#endif /* AOC_CHECK_H */
