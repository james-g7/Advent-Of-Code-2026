#include "check.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#include "aoc.h"

int aoc_check_example(const char *name, AocSolver solve, const char *path,
                      int64_t expected) {
    /* Check the answer first, so a new day's stub reports the TODO. */
    if (expected == AOC_TODO) {
        printf("SKIP %s: TODO: add expected example answers\n", name);
        return AOC_CHECK_SKIPPED;
    }

    char *input = aoc_read_file(path);
    if (input == NULL) {
        printf("SKIP %s: missing %s\n", name, path);
        return AOC_CHECK_SKIPPED;
    }
    int64_t actual = solve(input);
    free(input);

    if (actual != expected) {
        printf("FAIL %s: got %" PRId64 ", want %" PRId64 "\n", name, actual,
               expected);
        return AOC_CHECK_FAILED;
    }
    printf("PASS %s: %" PRId64 "\n", name, actual);
    return AOC_CHECK_PASSED;
}

int aoc_check_combine(int first, int second) {
    if (first == AOC_CHECK_FAILED || second == AOC_CHECK_FAILED) {
        return AOC_CHECK_FAILED;
    }
    if (first == AOC_CHECK_SKIPPED || second == AOC_CHECK_SKIPPED) {
        return AOC_CHECK_SKIPPED;
    }
    return AOC_CHECK_PASSED;
}
