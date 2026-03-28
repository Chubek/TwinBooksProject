#ifndef TOKEN_H
#define TOKEN_H

#include <stddef.h>

/**
 * @brief Token abstraction consumed by the ATN runtime.
 */
typedef struct token {
    int type;
    char *text;
    size_t index;
    size_t line;
    size_t column;
} token;

/**
 * @brief Create a token with owned text.
 *
 * @param type Token type identifier.
 * @param text Token text, copied if non-NULL.
 * @param line Source line number.
 * @param column Source column number.
 * @return New token pointer or NULL on failure.
 */
token *token_create(int type, const char *text, size_t line, size_t column);

/**
 * @brief Deep-copy a token instance.
 *
 * @param source Token to copy.
 * @return Copied token or NULL on failure.
 */
token *token_clone(const token *source);

/**
 * @brief Update token stream index metadata.
 *
 * @param value Token instance.
 * @param index New token index.
 */
void token_set_index(token *value, size_t index);

/**
 * @brief Destroy a token and its owned text.
 *
 * @param value Token to destroy.
 */
void token_destroy(token *value);

#endif
