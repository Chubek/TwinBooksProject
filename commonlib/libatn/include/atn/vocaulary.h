#ifndef VOCAULARY_H
#define VOCAULARY_H

#include <stddef.h>

typedef struct vocaulary {
    char **names;
    size_t count;
    size_t capacity;
} vocaulary;

vocaulary *vocaulary_create(void);
void vocaulary_destroy(vocaulary *value);
int vocaulary_set(vocaulary *value, size_t token_type, const char *name);
const char *vocaulary_get(const vocaulary *value, size_t token_type);

#endif
