/*
 * Tests for the shared utilities in aoc.h. CI runs them under AddressSanitizer
 * and UBSan, so memory errors in the utilities fail the build even before any
 * day exists.
 */
#include "aoc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int checks_run = 0;
static int checks_failed = 0;

static void expect(bool condition, const char *description) {
    checks_run++;
    if (!condition) {
        checks_failed++;
        printf("FAIL: %s\n", description);
    }
}

static void test_array_keeps_elements_while_growing(void) {
    AocArray numbers;
    aoc_array_init(&numbers, sizeof(int64_t));
    for (int64_t i = 0; i < 1000; i++) {
        int64_t square = i * i;
        aoc_array_push(&numbers, &square);
    }

    expect(numbers.length == 1000, "array holds every pushed element");
    bool all_match = true;
    for (size_t i = 0; i < numbers.length; i++) {
        int64_t expected = (int64_t)(i * i);
        if (*(int64_t *)aoc_array_at(&numbers, i) != expected) {
            all_match = false;
        }
    }
    expect(all_match, "array elements survive growth in order");
    aoc_array_free(&numbers);
}

static void test_array_clear_allows_reuse(void) {
    AocArray letters;
    aoc_array_init(&letters, sizeof(char));
    char letter = 'a';
    aoc_array_push(&letters, &letter);
    aoc_array_clear(&letters);
    expect(letters.length == 0, "clear empties the array");

    letter = 'b';
    aoc_array_push(&letters, &letter);
    expect(*(char *)aoc_array_at(&letters, 0) == 'b',
           "array can be reused after clear");
    aoc_array_free(&letters);
}

static void test_map_put_get_and_overwrite(void) {
    AocMap map;
    aoc_map_init(&map);
    int64_t value = 0;
    expect(!aoc_map_get(&map, "missing", 7, &value),
           "empty map does not find a key");

    aoc_map_put(&map, "alpha", 5, 1);
    aoc_map_put(&map, "beta", 4, 2);
    aoc_map_put(&map, "alpha", 5, 3);
    expect(map.count == 2, "overwriting a key does not add an entry");
    expect(aoc_map_get(&map, "alpha", 5, &value) && value == 3,
           "map returns the latest value for a key");
    expect(aoc_map_get(&map, "beta", 4, NULL),
           "map finds a key when value is NULL");
    expect(!aoc_map_get(&map, "alp", 3, NULL),
           "a prefix of a key is a different key");
    aoc_map_free(&map);
}

static void test_map_struct_keys_survive_growth(void) {
    /* Two int32_t fields have no padding, so the struct works as a key. */
    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    AocMap map;
    aoc_map_init(&map);
    for (int32_t x = -50; x < 50; x++) {
        for (int32_t y = -50; y < 50; y++) {
            Point point = {x, y};
            aoc_map_put(&map, &point, sizeof(point), (int64_t)x * 1000 + y);
        }
    }
    expect(map.count == 10000, "map holds every distinct key");

    bool all_found = true;
    for (int32_t x = -50; x < 50; x++) {
        for (int32_t y = -50; y < 50; y++) {
            Point point = {x, y};
            int64_t value = 0;
            bool found = aoc_map_get(&map, &point, sizeof(point), &value);
            if (!found || value != (int64_t)x * 1000 + y) {
                all_found = false;
            }
        }
    }
    expect(all_found, "map keeps every value while growing");
    aoc_map_free(&map);
}

static void test_map_next_visits_each_entry_once(void) {
    AocMap map;
    aoc_map_init(&map);
    aoc_map_put(&map, "a", 1, 1);
    aoc_map_put(&map, "b", 1, 10);
    aoc_map_put(&map, "c", 1, 100);

    int64_t sum = 0;
    size_t visited = 0;
    size_t cursor = 0;
    const AocMapEntry *entry;
    while ((entry = aoc_map_next(&map, &cursor)) != NULL) {
        sum += entry->value;
        visited++;
    }
    expect(visited == 3 && sum == 111, "iteration visits each entry once");
    aoc_map_free(&map);
}

static void test_split_lines_handles_crlf_and_blank_lines(void) {
    AocLines lines = aoc_split_lines("first\r\n\r\nthird\n");
    expect(lines.count == 3, "final newline does not add an empty line");
    expect(lines.count == 3 && strcmp(lines.items[0], "first") == 0 &&
               strcmp(lines.items[1], "") == 0 &&
               strcmp(lines.items[2], "third") == 0,
           "CRLF is removed and blank lines are kept");
    aoc_lines_free(&lines);
}

static void test_split_lines_edge_cases(void) {
    AocLines empty = aoc_split_lines("");
    expect(empty.count == 0, "empty text has no lines");
    aoc_lines_free(&empty);

    AocLines unterminated = aoc_split_lines("one\ntwo");
    expect(unterminated.count == 2 &&
               strcmp(unterminated.items[1], "two") == 0,
           "last line without a newline is kept");
    aoc_lines_free(&unterminated);
}

static void test_read_file_converts_crlf(void) {
    /* CTest runs this in the build folder, so the file stays out of the
     * source tree. */
    const char *path = "aoc_test_read_file.txt";
    FILE *file = fopen(path, "wb");
    expect(file != NULL, "can create a temporary file");
    if (file == NULL) {
        return;
    }
    fputs("12\r\n34\r\n", file);
    fclose(file);

    char *text = aoc_read_file(path);
    expect(text != NULL && strcmp(text, "12\n34\n") == 0,
           "read_file returns the contents with LF line endings");
    free(text);
    remove(path);
}

static void test_read_file_returns_null_when_missing(void) {
    expect(aoc_read_file("no_such_file_for_aoc_test.txt") == NULL,
           "read_file returns NULL for a missing file");
}

int main(void) {
    test_array_keeps_elements_while_growing();
    test_array_clear_allows_reuse();
    test_map_put_get_and_overwrite();
    test_map_struct_keys_survive_growth();
    test_map_next_visits_each_entry_once();
    test_split_lines_handles_crlf_and_blank_lines();
    test_split_lines_edge_cases();
    test_read_file_converts_crlf();
    test_read_file_returns_null_when_missing();

    if (checks_failed > 0) {
        printf("%d of %d checks failed\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed\n", checks_run);
    return EXIT_SUCCESS;
}
