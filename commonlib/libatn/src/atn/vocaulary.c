#include "atn/vocaulary.h"

#include <stdlib.h>
#include <string.h>

static char *vocaulary_strdup(const char *source) {
    size_t length;
    char *copy;

    if (source == NULL) {
        return NULL;
    }
    length = strlen(source);
    copy = (char *)malloc(length + 1U);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, source, length + 1U);
    return copy;
}

static int vocaulary_reserve(vocaulary *value, size_t needed) {
    char **new_names;
    size_t new_capacity;
    size_t i;

    if (value->capacity >= needed) {
        return 0;
    }

    new_capacity = value->capacity == 0U ? 8U : value->capacity;
    while (new_capacity < needed) {
        new_capacity *= 2U;
    }

    new_names = (char **)realloc(value->names, new_capacity * sizeof(*new_names));
    if (new_names == NULL) {
        return -1;
    }

    for (i = value->capacity; i < new_capacity; ++i) {
        new_names[i] = NULL;
    }

    value->names = new_names;
    value->capacity = new_capacity;
    return 0;
}

vocaulary *vocaulary_create(void) {
    return (vocaulary *)calloc(1U, sizeof(vocaulary));
}

void vocaulary_destroy(vocaulary *value) {
    size_t i;

    if (value == NULL) {
        return;
    }

    for (i = 0U; i < value->count; ++i) {
        free(value->names[i]);
    }
    free(value->names);
    free(value);
}

int vocaulary_set(vocaulary *value, size_t token_type, const char *name) {
    char *copy;

    if (value == NULL || name == NULL) {
        return -1;
    }

    if (vocaulary_reserve(value, token_type + 1U) != 0) {
        return -1;
    }

    copy = vocaulary_strdup(name);
    if (copy == NULL) {
        return -1;
    }

    free(value->names[token_type]);
    value->names[token_type] = copy;
    if (token_type >= value->count) {
        value->count = token_type + 1U;
    }
    return 0;
}

const char *vocaulary_get(const vocaulary *value, size_t token_type) {
    if (value == NULL || token_type >= value->count) {
        return NULL;
    }
    return value->names[token_type];
}
