#ifndef DFA_STATE_H
#define DFA_STATE_H

#include <stddef.h>
#include "atn_config.h"

typedef struct dfa_edge {
    int symbol;
    struct dfa_state *target;
} dfa_edge;

struct dfa_state;

typedef struct dfa_state {
    size_t state_number;
    int prediction;
    int is_accept_state;
    atn_config_set *configs;
    dfa_edge *edges;
    size_t edge_count;
    size_t edge_capacity;
} dfa_state;

dfa_state *dfa_state_create(size_t state_number);
void dfa_state_destroy(dfa_state *state);
int dfa_state_set_edge(dfa_state *state, int symbol, dfa_state *target);
dfa_state *dfa_state_get_edge(const dfa_state *state, int symbol);

#endif
