#include "atn/token.h"

#include <stdlib.h>
#include <string.h>

static char *token_strdup(const char *source) {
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

token *token_create(int type, const char *text, size_t line, size_t column) {
    token *value;

    value = (token *)calloc(1U, sizeof(*value));
    if (value == NULL) {
        return NULL;
    }

    value->type = type;
    value->text = token_strdup(text);
    if (text != NULL && value->text == NULL) {
        free(value);
        return NULL;
    }
    value->line = line;
    value->column = column;
    value->index = 0U;
    return value;
}

token *token_clone(const token *source) {
    token *copy;

    if (source == NULL) {
        return NULL;
    }

    copy = token_create(source->type, source->text, source->line, source->column);
    if (copy == NULL) {
        return NULL;
    }
    copy->index = source->index;
    return copy;
}

void token_set_index(token *value, size_t index) {
    if (value == NULL) {
        return;
    }
    value->index = index;
}

void token_destroy(token *value) {
    if (value == NULL) {
        return;
    }
    free(value->text);
    free(value);
}
