#include "solution.h"

#include <string.h>

#include "aoc.h"

int64_t part1(const char *input) {
    uint_fast64_t grid_width = 0;
    const uint_fast64_t  str_len = strlen(input);
    for (uint_fast64_t i = 0; i < str_len; i++) {
        if (input[i] == '\n') {
            break;
        }
        grid_width++;
    }

    int64_t total_squares = 0;
    const uint_fast64_t max_index = (grid_width + 1) * grid_width - 2;
    for (uint_fast64_t i = 1; i <= max_index + 1; i++) {
        const uint_fast64_t x = i % (grid_width + 1);
        if (x == grid_width || x == 0) {
            continue;
        }
        const uint_fast64_t index = i - 1;
        if (input[index] == '#') {
            const uint_fast64_t top_left = index;
            const uint_fast64_t max_top_row = (index / (grid_width + 1)) * (grid_width + 1) + grid_width - 1;
            for (uint_fast64_t j = top_left + 1; j <= max_top_row; j++) {
                if (input[j] == '#') {
                    const uint_fast64_t top_right = j;
                    const uint_fast64_t side_len = top_right - top_left + 1;
                    const uint_fast64_t bottom_row = (side_len - 1) * (grid_width + 1);
                    const uint_fast64_t bottom_left = top_left + bottom_row;
                    const uint_fast64_t bottom_right = top_right + bottom_row;
                    if (bottom_left > max_index || bottom_right > max_index) {
                        continue;
                    }
                    if (input[bottom_left] == '#' && input[bottom_right] == '#') {
                        total_squares++;
                    }
                }
            }
        }
    }
    return total_squares;
}

int64_t part2(const char *input) {
    (void)input; /* TODO: Remove this line once part 2 uses its input. */
    return 0;
}
