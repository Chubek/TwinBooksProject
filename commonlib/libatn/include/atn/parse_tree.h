#ifndef PARSE_TREE_H
#define PARSE_TREE_H

#include <stddef.h>
#include "token.h"

typedef enum parse_tree_node_type {
    PARSE_TREE_RULE = 0,
    PARSE_TREE_TERMINAL = 1
} parse_tree_node_type;

typedef struct parse_tree {
    parse_tree_node_type type;
    char *rule_name;
    token *terminal;
    struct parse_tree **children;
    size_t child_count;
    size_t child_capacity;
} parse_tree;

parse_tree *parse_tree_create_rule(const char *rule_name);
parse_tree *parse_tree_create_terminal(const token *source_token);
void parse_tree_destroy(parse_tree *tree);
int parse_tree_add_child(parse_tree *parent, parse_tree *child);

#endif
