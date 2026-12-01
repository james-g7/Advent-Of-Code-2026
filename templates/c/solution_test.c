/* Checks day {{DAY_NUMBER}} against the example answers from the puzzle. */
#include "check.h"
#include "solution.h"

/*
 * TODO: Replace AOC_TODO with the expected answers for the example. If part 2
 * has its own example, change its file name below to example2.txt.
 */
static const int64_t expected_part1 = AOC_TODO;
static const int64_t expected_part2 = AOC_TODO;

int main(void) {
    int part1_result = aoc_check_example("Part 1", part1,
                                         AOC_INPUT_DIR "/example.txt",
                                         expected_part1);
    int part2_result = aoc_check_example("Part 2", part2,
                                         AOC_INPUT_DIR "/example.txt",
                                         expected_part2);
    return aoc_check_combine(part1_result, part2_result);
}
