#include "atn/parse_rule_context.h"

#include <stdlib.h>

parse_rule_context *parse_rule_context_create(parse_rule_context *parent, int invoking_state, const char *rule_name) {
    parse_rule_context *context;

    context = (parse_rule_context *)calloc(1U, sizeof(*context));
    if (context == NULL) {
        return NULL;
    }

    context->parent = parent;
    context->invoking_state = invoking_state;
    context->tree = parse_tree_create_rule(rule_name);
    if (context->tree == NULL && rule_name != NULL) {
        free(context);
        return NULL;
    }
    return context;
}

void parse_rule_context_destroy(parse_rule_context *context) {
    if (context == NULL) {
        return;
    }
    parse_tree_destroy(context->tree);
    free(context);
}
