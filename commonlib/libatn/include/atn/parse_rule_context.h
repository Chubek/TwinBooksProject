#ifndef PARSE_RULE_CONTEXT_H
#define PARSE_RULE_CONTEXT_H

#include "parse_tree.h"

typedef struct parse_rule_context {
    struct parse_rule_context *parent;
    int invoking_state;
    parse_tree *tree;
} parse_rule_context;

parse_rule_context *parse_rule_context_create(parse_rule_context *parent, int invoking_state, const char *rule_name);
void parse_rule_context_destroy(parse_rule_context *context);

#endif
