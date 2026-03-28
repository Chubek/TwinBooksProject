#include "atn/token_stream.h"

#include <stdlib.h>

static int token_stream_reserve(token_stream *stream, size_t needed) {
    token **new_tokens;
    size_t new_capacity;

    if (stream->capacity >= needed) {
        return 0;
    }

    new_capacity = stream->capacity == 0U ? 8U : stream->capacity;
    while (new_capacity < needed) {
        new_capacity *= 2U;
    }

    new_tokens = (token **)realloc(stream->tokens, new_capacity * sizeof(*new_tokens));
    if (new_tokens == NULL) {
        return -1;
    }

    stream->tokens = new_tokens;
    stream->capacity = new_capacity;
    return 0;
}

token_stream *token_stream_create(void) {
    return (token_stream *)calloc(1U, sizeof(token_stream));
}

void token_stream_destroy(token_stream *stream) {
    size_t i;

    if (stream == NULL) {
        return;
    }

    for (i = 0U; i < stream->count; ++i) {
        token_destroy(stream->tokens[i]);
    }
    free(stream->tokens);
    free(stream);
}

int token_stream_push(token_stream *stream, token *value) {
    if (stream == NULL || value == NULL) {
        return -1;
    }

    if (token_stream_reserve(stream, stream->count + 1U) != 0) {
        return -1;
    }

    token_set_index(value, stream->count);
    stream->tokens[stream->count] = value;
    stream->count += 1U;
    return 0;
}

const token *token_stream_lt(const token_stream *stream, size_t offset) {
    size_t index;

    if (stream == NULL || offset == 0U) {
        return NULL;
    }

    index = stream->position + offset - 1U;
    if (index >= stream->count) {
        return NULL;
    }

    return stream->tokens[index];
}

int token_stream_la(const token_stream *stream, size_t offset) {
    const token *lookahead;

    lookahead = token_stream_lt(stream, offset);
    if (lookahead == NULL) {
        return -1;
    }

    return lookahead->type;
}

int token_stream_consume(token_stream *stream) {
    if (stream == NULL) {
        return -1;
    }
    if (stream->position >= stream->count) {
        return -1;
    }
    stream->position += 1U;
    return 0;
}

int token_stream_seek(token_stream *stream, size_t position) {
    if (stream == NULL) {
        return -1;
    }
    if (position > stream->count) {
        return -1;
    }
    stream->position = position;
    return 0;
}

size_t token_stream_mark(const token_stream *stream) {
    if (stream == NULL) {
        return 0U;
    }
    return stream->position;
}

size_t token_stream_size(const token_stream *stream) {
    if (stream == NULL) {
        return 0U;
    }
    return stream->count;
}
