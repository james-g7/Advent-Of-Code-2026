/*
 * Shared utilities for the C solutions: checked allocation, a dynamic array,
 * a hash map and input reading.
 *
 * Errors: every function here that allocates memory checks the result. If an
 * allocation fails it prints a message to stderr and exits the program, so
 * callers never have to check for NULL from these functions.
 *
 * Ownership: each section says who owns the memory it hands out and how to
 * free it.
 *
 * Portability: only standard C99 is used, with no POSIX functions such as
 * getline or strdup, so this builds with MinGW on Windows as well as with gcc
 * and clang on Linux.
 */
#ifndef AOC_H
#define AOC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Checked allocation: malloc, calloc and realloc that exit with a message
 * instead of returning NULL. A size of zero is treated as one byte, because
 * the standard functions may return NULL for zero. The caller owns the result
 * and frees it with free().
 */
void *aoc_malloc(size_t size);
void *aoc_calloc(size_t count, size_t size);
void *aoc_realloc(void *pointer, size_t size);

/*
 * Dynamic array
 *
 * A growable array of fixed-size elements. The element size is chosen when
 * the array is initialised, so the same code stores ints, structs or
 * pointers:
 *
 *     AocArray numbers;
 *     aoc_array_init(&numbers, sizeof(int64_t));
 *     int64_t value = 42;
 *     aoc_array_push(&numbers, &value);
 *     int64_t first = *(int64_t *)aoc_array_at(&numbers, 0);
 *     aoc_array_free(&numbers);
 *
 * The array owns its storage, and aoc_array_push copies each element in.
 * A pointer from aoc_array_at is valid until the next push, which may move
 * the storage. The elements are contiguous in data, so qsort can sort them.
 */
typedef struct {
    void *data;
    size_t length;
    size_t capacity;
    size_t element_size;
} AocArray;

void aoc_array_init(AocArray *array, size_t element_size);

/* Appends a copy of the element_size bytes at element. */
void aoc_array_push(AocArray *array, const void *element);

/* Returns a pointer to element index. Aborts if index is out of range. */
void *aoc_array_at(const AocArray *array, size_t index);

/* Removes every element but keeps the storage for reuse. */
void aoc_array_clear(AocArray *array);

/* Frees the storage. The array is left empty and can be used again. */
void aoc_array_free(AocArray *array);

/*
 * Hash map
 *
 * Maps byte-string keys to int64_t values, using open addressing with linear
 * probing. A key is any run of bytes, so it can be a name (pass strlen as the
 * length) or a packed struct such as two int32_t coordinates. A struct used
 * as a key must have no padding, because padding bytes count as part of it.
 *
 *     AocMap seen;
 *     aoc_map_init(&seen);
 *     aoc_map_put(&seen, "abc", 3, 1);
 *     int64_t value;
 *     if (aoc_map_get(&seen, "abc", 3, &value)) { ... }
 *     aoc_map_free(&seen);
 *
 * The map copies each key in and owns the copies. Entries cannot be removed,
 * which keeps probing simple. Free with aoc_map_free.
 */
typedef struct {
    unsigned char *key;
    size_t key_length;
    int64_t value;
    bool occupied;
} AocMapEntry;

typedef struct {
    AocMapEntry *entries;
    size_t capacity;
    size_t count;
} AocMap;

void aoc_map_init(AocMap *map);

/* Sets the value for key, adding the key if it is new. */
void aoc_map_put(AocMap *map, const void *key, size_t key_length,
                 int64_t value);

/*
 * Returns whether key is in the map. If it is and value is not NULL, stores
 * its value there.
 */
bool aoc_map_get(const AocMap *map, const void *key, size_t key_length,
                 int64_t *value);

/*
 * Iterates over the entries in no particular order. Set *cursor to 0 before
 * the first call. Returns NULL when there are no more entries. The map must
 * not change during the loop.
 *
 *     size_t cursor = 0;
 *     const AocMapEntry *entry;
 *     while ((entry = aoc_map_next(&map, &cursor)) != NULL) { ... }
 */
const AocMapEntry *aoc_map_next(const AocMap *map, size_t *cursor);

/* Frees the entries and keys. The map is left empty and can be used again. */
void aoc_map_free(AocMap *map);

/*
 * Input reading
 */

/*
 * Reads a whole file into a NUL-terminated buffer, converting Windows line
 * endings ("\r\n") to "\n". Returns NULL if the file cannot be opened or
 * read; errno then says why. The caller owns the buffer and frees it with
 * free().
 */
char *aoc_read_file(const char *path);

/*
 * The lines of a text. Lines are split at "\n", and a "\r" before the "\n"
 * is removed, so text with Windows line endings splits the same way. A final
 * newline does not make an empty last line, but blank lines inside the text
 * are kept, because puzzle inputs often use them to separate sections.
 *
 * aoc_split_lines copies the text, so the original is left unchanged. The
 * AocLines value owns that copy (storage) and the array of pointers into it
 * (items). Free both with aoc_lines_free.
 */
typedef struct {
    char **items;
    size_t count;
    char *storage;
} AocLines;

AocLines aoc_split_lines(const char *text);
void aoc_lines_free(AocLines *lines);

#endif /* AOC_H */
