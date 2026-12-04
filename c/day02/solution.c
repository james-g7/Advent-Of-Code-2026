#include "solution.h"

#include <string.h>
#include <inttypes.h>

#include "aoc.h"

int64_t part1(const char *input) {
    int64_t distance_travelled = 0;
    uint_fast8_t cur = 0;

    for (uint_fast64_t i = 0; i < strlen(input); i++) {
        const char c[2] = { input[i], '\0' };
        const uint_fast8_t dest = strcspn("roygbv", c);
        distance_travelled += ((dest - cur + 5) % 6) + 1;
        cur = dest;
    }
    return distance_travelled;
}

int64_t part2(const char *input) {
    (void)input; /* TODO: Remove this line once part 2 uses its input. */
    return 0;
}
