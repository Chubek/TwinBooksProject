#include "atn/parse_tree.h"

#include <stdlib.h>
#include <string.h>

static char *parse_tree_strdup(const char *source) {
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

static int parse_tree_reserve_children(parse_tree *parent, size_t needed) {
    parse_tree **new_children;
    size_t new_capacity;

    if (parent->child_capacity >= needed) {
        return 0;
    }

    new_capacity = parent->child_capacity == 0U ? 4U : parent->child_capacity;
    while (new_capacity < needed) {
        new_capacity *= 2U;
    }

    new_children = (parse_tree **)realloc(parent->children, new_capacity * sizeof(*new_children));
    if (new_children == NULL) {
        return -1;
    }

    parent->children = new_children;
    parent->child_capacity = new_capacity;
    return 0;
}

parse_tree *parse_tree_create_rule(const char *rule_name) {
    parse_tree *tree;

    tree = (parse_tree *)calloc(1U, sizeof(*tree));
    if (tree == NULL) {
        return NULL;
    }

    tree->type = PARSE_TREE_RULE;
    tree->rule_name = parse_tree_strdup(rule_name);
    if (rule_name != NULL && tree->rule_name == NULL) {
        free(tree);
        return NULL;
    }
    return tree;
}

parse_tree *parse_tree_create_terminal(const token *source_token) {
    parse_tree *tree;

    tree = (parse_tree *)calloc(1U, sizeof(*tree));
    if (tree == NULL) {
        return NULL;
    }
    tree->type = PARSE_TREE_TERMINAL;
    tree->terminal = token_clone(source_token);
    if (source_token != NULL && tree->terminal == NULL) {
        free(tree);
        return NULL;
    }
    return tree;
}

void parse_tree_destroy(parse_tree *tree) {
    size_t i;

    if (tree == NULL) {
        return;
    }

    for (i = 0U; i < tree->child_count; ++i) {
        parse_tree_destroy(tree->children[i]);
    }
    free(tree->children);
    free(tree->rule_name);
    token_destroy(tree->terminal);
    free(tree);
}

int parse_tree_add_child(parse_tree *parent, parse_tree *child) {
    if (parent == NULL || child == NULL) {
        return -1;
    }
    if (parse_tree_reserve_children(parent, parent->child_count + 1U) != 0) {
        return -1;
    }
    parent->children[parent->child_count] = child;
    parent->child_count += 1U;
    return 0;
}
