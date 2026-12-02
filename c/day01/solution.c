#include "solution.h"

#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

int double_array(uint_least64_t **array, uint64_t *current_size) {
    uint_least64_t *temp = realloc(*array, *current_size * 2 * sizeof(uint_least64_t));
    if (temp == NULL) {
        free(*array);
        return 1;
    }
    for (uint64_t i = *current_size; i < *current_size * 2; i++) {
        temp[i] = 0;
    }
    *array = temp;
    *current_size = *current_size * 2;
    return 0;
}

int64_t part1(const char *input) {
    uint64_t size = 3;
    uint_least64_t *counts = calloc(size, sizeof(uint_least64_t));

    uint64_t number;
    int consumed;
    while (sscanf(input, "%" SCNu64 "%n", &number, &consumed) == 1) {
        input += consumed;
        // Need to allocate more memory
        if (number >= size) {
            while (size < number) {
                if (double_array(&counts, &size) == 1) {
                    return 1;
                }
            }
        }
        counts[number - 1]++;
    }

    uint_least16_t top_counts[] = {0, 1, 2};
    for (uint_fast64_t i = 0; i < size; i++) {
        for (int_fast64_t j = 0; j < 3; j++) {
            if (counts[i] > counts[top_counts[j]]) {
                const uint_least64_t replaced = top_counts[j];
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
    uint64_t size = 3;
    uint_least64_t *counts = calloc(size, sizeof(uint_least64_t));

    uint64_t number;
    int consumed;
    while (sscanf(input, "%" SCNu64 "%n", &number, &consumed) == 1) {
        input += consumed;
        // Need to allocate more memory
        if (number >= size) {
            while (size < number) {
                if (double_array(&counts, &size) == 1) {
                    return 1;
                }
            }
        }
        counts[number - 1]++;
    }

    // Fill out top 3
    uint_least16_t top_counts[] = {0, 1, 2};
    uint_fast8_t filled = 0;
    for (uint_fast64_t i = 0; i < size; i++) {
        if (filled == 3) {
            break;
        }
        if (counts[i] > 0) {
            top_counts[filled] = i;
            filled++;
        }
    }
    for (uint_fast64_t i = 0; i < size; i++) {
        for (int_fast64_t j = 0; j < 3; j++) {
            if (counts[i] < counts[top_counts[j]] && counts[i] > 0) {
                const uint_least64_t replaced = top_counts[j];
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
