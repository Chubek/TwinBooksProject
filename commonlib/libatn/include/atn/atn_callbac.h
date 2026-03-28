#ifndef ATN_CALLBAC_H
#define ATN_CALLBAC_H

#include <stdbool.h>

struct token;

typedef bool (*atn_predicate_fn)(void *user_data, const struct token *lookahead);
typedef void (*atn_action_fn)(void *user_data);
typedef bool (*token_matcher_fn)(void *user_data, const struct token *lookahead, int expected_type);

#endif
