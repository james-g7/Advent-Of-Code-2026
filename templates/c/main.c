/*
 * Prints the answers for day {{DAY_NUMBER}}. Reads the file named by the first
 * argument, or inputs/day{{DAY}}/input.txt when there is none.
 */
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#include "aoc.h"
#include "solution.h"

int main(int argc, char **argv) {
    /* CMakeLists.txt sets AOC_INPUT_DIR to this day's inputs folder. */
    const char *path = argc > 1 ? argv[1] : AOC_INPUT_DIR "/input.txt";
    char *input = aoc_read_file(path);
    if (input == NULL) {
        perror(path);
        return EXIT_FAILURE;
    }

    printf("Part 1: %" PRId64 "\n", part1(input));
    printf("Part 2: %" PRId64 "\n", part2(input));
    free(input);
    return EXIT_SUCCESS;
}
