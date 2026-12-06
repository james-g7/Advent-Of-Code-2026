#include "solution.h"

#include <string.h>
#include <inttypes.h>

#include "aoc.h"

int64_t part1(const char *input) {
    int64_t distance_travelled = 0;
    uint_fast8_t cur = 0;

    const uint_fast64_t str_len = strlen(input);
    for (uint_fast64_t i = 0; i < str_len; i++) {
        const char c[2] = { input[i], '\0' };
        const uint_fast8_t dest = strcspn("roygbv", c);
        distance_travelled += ((dest - cur + 5) % 6) + 1;
        cur = dest;
    }
    return distance_travelled;
}

int64_t part2(const char *input) {
    uint_fast64_t counts[] = {0,0,0,0,0,0};
    const uint_fast64_t str_len = strlen(input);
    for (uint_fast64_t i = 0; i < str_len; i++) {
        const char c[2] = { input[i], '\0' };
        const uint_fast8_t dest = strcspn("roygbv", c);
        counts[dest]++;
    }

    int_fast64_t distance_travelled = 0;
    uint_fast8_t cur = 0;
    for (uint_fast64_t i = 0; i < str_len; i++) {
        for (uint_fast8_t j = 0; j < 6; j++) {
            const uint_fast8_t dest = (cur - j + 6) % 6;
            if (counts[dest] > 0) {
                distance_travelled += ((dest - cur + 5) % 6) + 1;
                counts[dest]--;
                cur = dest;
                break;
            }
        }
    }
    return distance_travelled;
}
