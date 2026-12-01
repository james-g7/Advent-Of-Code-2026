#include "aoc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- Checked allocation ---- */

static void exit_out_of_memory(size_t size) {
    fprintf(stderr, "aoc: out of memory (asked for %zu bytes)\n", size);
    exit(EXIT_FAILURE);
}

/* The standard functions may return NULL for a size of zero. */
static size_t at_least_one(size_t size) {
    return size > 0 ? size : 1;
}

void *aoc_malloc(size_t size) {
    void *pointer = malloc(at_least_one(size));
    if (pointer == NULL) {
        exit_out_of_memory(size);
    }
    return pointer;
}

void *aoc_calloc(size_t count, size_t size) {
    void *pointer = calloc(at_least_one(count), at_least_one(size));
    if (pointer == NULL) {
        exit_out_of_memory(size);
    }
    return pointer;
}

void *aoc_realloc(void *pointer, size_t size) {
    void *resized = realloc(pointer, at_least_one(size));
    if (resized == NULL) {
        exit_out_of_memory(size);
    }
    return resized;
}

/* ---- Dynamic array ---- */

enum { ARRAY_INITIAL_CAPACITY = 8 };

void aoc_array_init(AocArray *array, size_t element_size) {
    array->data = NULL;
    array->length = 0;
    array->capacity = 0;
    array->element_size = element_size;
}

/* Doubles the capacity, so a run of pushes takes linear time overall. */
static void array_grow(AocArray *array) {
    size_t new_capacity = array->capacity == 0 ? ARRAY_INITIAL_CAPACITY
                                               : array->capacity * 2;
    if (new_capacity > SIZE_MAX / array->element_size) {
        exit_out_of_memory(SIZE_MAX);
    }
    array->data = aoc_realloc(array->data, new_capacity * array->element_size);
    array->capacity = new_capacity;
}

void aoc_array_push(AocArray *array, const void *element) {
    if (array->length == array->capacity) {
        array_grow(array);
    }
    unsigned char *bytes = array->data;
    memcpy(bytes + array->length * array->element_size, element,
           array->element_size);
    array->length++;
}

void *aoc_array_at(const AocArray *array, size_t index) {
    if (index >= array->length) {
        fprintf(stderr, "aoc_array_at: index %zu is out of range (length %zu)\n",
                index, array->length);
        abort();
    }
    unsigned char *bytes = array->data;
    return bytes + index * array->element_size;
}

void aoc_array_clear(AocArray *array) {
    array->length = 0;
}

void aoc_array_free(AocArray *array) {
    free(array->data);
    aoc_array_init(array, array->element_size);
}

/* ---- Hash map ---- */

/* Must be a power of two, so the hash can be reduced with a bit mask. */
enum { MAP_INITIAL_CAPACITY = 16 };

/* FNV-1a: short, and spreads both text and packed integers well enough. */
static uint64_t hash_bytes(const unsigned char *bytes, size_t length) {
    uint64_t hash = UINT64_C(14695981039346656037);
    for (size_t i = 0; i < length; i++) {
        hash ^= bytes[i];
        hash *= UINT64_C(1099511628211);
    }
    return hash;
}

static bool key_equals(const AocMapEntry *entry, const unsigned char *key,
                       size_t key_length) {
    return entry->key_length == key_length &&
           memcmp(entry->key, key, key_length) == 0;
}

/*
 * Returns the entry holding key or, if the key is absent, the empty entry
 * where it belongs. The map is never more than half full, so the probe always
 * reaches an empty entry.
 */
static AocMapEntry *find_entry(const AocMap *map, const unsigned char *key,
                               size_t key_length) {
    size_t mask = map->capacity - 1;
    size_t index = (size_t)(hash_bytes(key, key_length) & mask);
    while (map->entries[index].occupied &&
           !key_equals(&map->entries[index], key, key_length)) {
        index = (index + 1) & mask;
    }
    return &map->entries[index];
}

/* Doubles the capacity and moves every entry to its slot in the new table. */
static void map_grow(AocMap *map) {
    AocMapEntry *old_entries = map->entries;
    size_t old_capacity = map->capacity;

    map->capacity =
        old_capacity == 0 ? MAP_INITIAL_CAPACITY : old_capacity * 2;
    map->entries = aoc_calloc(map->capacity, sizeof(AocMapEntry));
    for (size_t i = 0; i < old_capacity; i++) {
        if (old_entries[i].occupied) {
            AocMapEntry *slot = find_entry(map, old_entries[i].key,
                                           old_entries[i].key_length);
            *slot = old_entries[i];
        }
    }
    free(old_entries);
}

void aoc_map_init(AocMap *map) {
    map->entries = NULL;
    map->capacity = 0;
    map->count = 0;
}

void aoc_map_put(AocMap *map, const void *key, size_t key_length,
                 int64_t value) {
    /* Keep the map at most half full so probe sequences stay short. */
    if (2 * (map->count + 1) > map->capacity) {
        map_grow(map);
    }
    AocMapEntry *entry = find_entry(map, key, key_length);
    if (!entry->occupied) {
        entry->key = aoc_malloc(key_length);
        memcpy(entry->key, key, key_length);
        entry->key_length = key_length;
        entry->occupied = true;
        map->count++;
    }
    entry->value = value;
}

bool aoc_map_get(const AocMap *map, const void *key, size_t key_length,
                 int64_t *value) {
    if (map->count == 0) {
        return false;
    }
    const AocMapEntry *entry = find_entry(map, key, key_length);
    if (!entry->occupied) {
        return false;
    }
    if (value != NULL) {
        *value = entry->value;
    }
    return true;
}

const AocMapEntry *aoc_map_next(const AocMap *map, size_t *cursor) {
    while (*cursor < map->capacity) {
        const AocMapEntry *entry = &map->entries[*cursor];
        (*cursor)++;
        if (entry->occupied) {
            return entry;
        }
    }
    return NULL;
}

void aoc_map_free(AocMap *map) {
    for (size_t i = 0; i < map->capacity; i++) {
        if (map->entries[i].occupied) {
            free(map->entries[i].key);
        }
    }
    free(map->entries);
    aoc_map_init(map);
}

/* ---- Input reading ---- */

/* Removes, in place, every '\r' that comes just before a '\n'. */
static void convert_crlf_to_lf(char *text) {
    char *write = text;
    for (const char *read = text; *read != '\0'; read++) {
        bool is_crlf = read[0] == '\r' && read[1] == '\n';
        if (!is_crlf) {
            *write = *read;
            write++;
        }
    }
    *write = '\0';
}

char *aoc_read_file(const char *path) {
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        return NULL;
    }

    /* Read in chunks rather than asking for the size first, which also works
     * for pipes. One byte is always kept free for the NUL. */
    size_t capacity = 4096;
    size_t length = 0;
    char *text = aoc_malloc(capacity);
    for (;;) {
        if (length + 1 == capacity) {
            capacity *= 2;
            text = aoc_realloc(text, capacity);
        }
        size_t bytes_read = fread(text + length, 1, capacity - length - 1, file);
        if (bytes_read == 0) {
            break;
        }
        length += bytes_read;
    }

    bool failed = ferror(file) != 0;
    fclose(file);
    if (failed) {
        free(text);
        return NULL;
    }
    text[length] = '\0';
    convert_crlf_to_lf(text);
    return text;
}

AocLines aoc_split_lines(const char *text) {
    AocLines lines;
    size_t text_length = strlen(text);
    lines.storage = aoc_malloc(text_length + 1);
    memcpy(lines.storage, text, text_length + 1);

    /* Count the newlines first, so the pointer array is allocated once. */
    size_t max_lines = 1;
    for (size_t i = 0; i < text_length; i++) {
        if (text[i] == '\n') {
            max_lines++;
        }
    }
    lines.items = aoc_malloc(max_lines * sizeof(char *));
    lines.count = 0;

    char *line = lines.storage;
    while (*line != '\0') {
        char *newline = strchr(line, '\n');
        char *line_end = newline != NULL ? newline : line + strlen(line);
        if (line_end > line && line_end[-1] == '\r') {
            line_end[-1] = '\0';
        }
        *line_end = '\0';
        lines.items[lines.count] = line;
        lines.count++;
        if (newline == NULL) {
            break;
        }
        line = newline + 1;
    }
    return lines;
}

void aoc_lines_free(AocLines *lines) {
    free(lines->items);
    free(lines->storage);
    lines->items = NULL;
    lines->storage = NULL;
    lines->count = 0;
}
