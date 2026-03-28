#include "atn/atn_config.h"

#include <stdlib.h>

atn_config atn_config_make(atn_state *state, int alternative, prdiction_context *context) {
    atn_config config;

    config.state = state;
    config.alternative = alternative;
    config.context = prdiction_context_retain(context);
    return config;
}

void atn_config_dispose(atn_config *config) {
    if (config == NULL) {
        return;
    }
    prdiction_context_release(config->context);
    config->context = NULL;
}

int atn_config_equals(const atn_config *left, const atn_config *right) {
    if (left == right) {
        return 1;
    }
    if (left == NULL || right == NULL) {
        return 0;
    }
    return left->state == right->state &&
           left->alternative == right->alternative &&
           prdiction_context_equals(left->context, right->context);
}

static int atn_config_set_reserve(atn_config_set *set, size_t needed) {
    atn_config *new_items;
    size_t new_capacity;

    if (set->capacity >= needed) {
        return 0;
    }

    new_capacity = set->capacity == 0U ? 8U : set->capacity;
    while (new_capacity < needed) {
        new_capacity *= 2U;
    }

    new_items = (atn_config *)realloc(set->items, new_capacity * sizeof(*new_items));
    if (new_items == NULL) {
        return -1;
    }

    set->items = new_items;
    set->capacity = new_capacity;
    return 0;
}

atn_config_set *atn_config_set_create(void) {
    return (atn_config_set *)calloc(1U, sizeof(atn_config_set));
}

void atn_config_set_destroy(atn_config_set *set) {
    size_t i;

    if (set == NULL) {
        return;
    }

    for (i = 0U; i < set->count; ++i) {
        atn_config_dispose(&set->items[i]);
    }
    free(set->items);
    free(set);
}

int atn_config_set_add(atn_config_set *set, atn_config config) {
    size_t i;

    if (set == NULL) {
        return -1;
    }

    for (i = 0U; i < set->count; ++i) {
        if (atn_config_equals(&set->items[i], &config)) {
            atn_config_dispose(&config);
            return 0;
        }
    }

    if (atn_config_set_reserve(set, set->count + 1U) != 0) {
        atn_config_dispose(&config);
        return -1;
    }
    set->items[set->count] = config;
    set->count += 1U;
    return 0;
}

void atn_config_set_clear(atn_config_set *set) {
    size_t i;

    if (set == NULL) {
        return;
    }

    for (i = 0U; i < set->count; ++i) {
        atn_config_dispose(&set->items[i]);
    }
    set->count = 0U;
}
