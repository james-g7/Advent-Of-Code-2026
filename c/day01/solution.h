/* Day 1 of Advent of Code 2026. */
#ifndef DAY01_SOLUTION_H
#define DAY01_SOLUTION_H

#include <stdint.h>

/* Each part takes the whole puzzle input as text and returns the answer. */
int64_t part1(const char *input);
int64_t part2(const char *input);

int double_array(uint_least64_t **array, uint64_t *current_size);

#endif /* DAY01_SOLUTION_H */
