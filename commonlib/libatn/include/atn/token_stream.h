#ifndef TOKEN_STREAM_H
#define TOKEN_STREAM_H

#include <stddef.h>
#include "token.h"

/**
 * @brief Owned sequence of input tokens with cursor state.
 */
typedef struct token_stream {
    token **tokens;
    size_t count;
    size_t capacity;
    size_t position;
} token_stream;

/** @brief Allocate an empty token stream. */
token_stream *token_stream_create(void);
/** @brief Destroy stream and all owned tokens. */
void token_stream_destroy(token_stream *stream);
/** @brief Append token to stream ownership. */
int token_stream_push(token_stream *stream, token *value);
/** @brief Get lookahead token by 1-based offset. */
const token *token_stream_lt(const token_stream *stream, size_t offset);
/** @brief Get lookahead token type by 1-based offset. */
int token_stream_la(const token_stream *stream, size_t offset);
/** @brief Advance stream cursor by one token. */
int token_stream_consume(token_stream *stream);
/** @brief Seek stream cursor to absolute position. */
int token_stream_seek(token_stream *stream, size_t position);
/** @brief Return current cursor position. */
size_t token_stream_mark(const token_stream *stream);
/** @brief Return total token count. */
size_t token_stream_size(const token_stream *stream);

#endif
