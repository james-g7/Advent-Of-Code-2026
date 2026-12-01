#include "solution.h"

#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

int64_t part1(const char *input) {
    uint_least16_t *counts = calloc(INT16_MAX, sizeof(uint_least16_t));

    int64_t number;
    int consumed;
    while (sscanf(input, "%" SCNd64 "%n", &number, &consumed) == 1) {
        input += consumed;
        number = number - 1;
        counts[number]++;
    }

    uint_least16_t top_counts[] = {0, 1, 2};

    for (int_fast16_t i = 0; i < INT16_MAX; i++) {

        for (int_fast16_t j = 0; j < 3; j++) {
            if (counts[i] > counts[top_counts[j]]) {
                const uint_least16_t replaced = top_counts[j];
                top_counts[j] = i;
                if (j == 0) {
                    top_counts[2] = top_counts[1];
                    top_counts[1] = replaced;
                }
                if (j == 1) {
                    top_counts[2] = replaced;
                }
                break;
            }
        }
    }

    free(counts);
    return (top_counts[0] + 1) * (top_counts[1] + 1) * (top_counts[2] + 1);
}

int64_t part2(const char *input) {
    (void)input; /* TODO: Remove this line once part 2 uses its input. */
    return 0;
}
