#ifndef ATN_CONFIG_H
#define ATN_CONFIG_H

#include <stddef.h>
#include "atn_state.h"
#include "prdiction_context.h"

typedef struct atn_config {
    atn_state *state;
    int alternative;
    prdiction_context *context;
} atn_config;

typedef struct atn_config_set {
    atn_config *items;
    size_t count;
    size_t capacity;
} atn_config_set;

atn_config atn_config_make(atn_state *state, int alternative, prdiction_context *context);
void atn_config_dispose(atn_config *config);
int atn_config_equals(const atn_config *left, const atn_config *right);

atn_config_set *atn_config_set_create(void);
void atn_config_set_destroy(atn_config_set *set);
int atn_config_set_add(atn_config_set *set, atn_config config);
void atn_config_set_clear(atn_config_set *set);

#endif
