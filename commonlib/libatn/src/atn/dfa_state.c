#include "atn/dfa_state.h"

#include <stdlib.h>

static int dfa_state_reserve_edges(dfa_state *state, size_t needed) {
    dfa_edge *new_edges;
    size_t new_capacity;

    if (state->edge_capacity >= needed) {
        return 0;
    }

    new_capacity = state->edge_capacity == 0U ? 4U : state->edge_capacity;
    while (new_capacity < needed) {
        new_capacity *= 2U;
    }

    new_edges = (dfa_edge *)realloc(state->edges, new_capacity * sizeof(*new_edges));
    if (new_edges == NULL) {
        return -1;
    }

    state->edges = new_edges;
    state->edge_capacity = new_capacity;
    return 0;
}

dfa_state *dfa_state_create(size_t state_number) {
    dfa_state *state;

    state = (dfa_state *)calloc(1U, sizeof(*state));
    if (state == NULL) {
        return NULL;
    }

    state->state_number = state_number;
    state->prediction = -1;
    state->configs = atn_config_set_create();
    if (state->configs == NULL) {
        free(state);
        return NULL;
    }
    return state;
}

void dfa_state_destroy(dfa_state *state) {
    if (state == NULL) {
        return;
    }
    atn_config_set_destroy(state->configs);
    free(state->edges);
    free(state);
}

int dfa_state_set_edge(dfa_state *state, int symbol, dfa_state *target) {
    size_t i;

    if (state == NULL) {
        return -1;
    }

    for (i = 0U; i < state->edge_count; ++i) {
        if (state->edges[i].symbol == symbol) {
            state->edges[i].target = target;
            return 0;
        }
    }

    if (dfa_state_reserve_edges(state, state->edge_count + 1U) != 0) {
        return -1;
    }

    state->edges[state->edge_count].symbol = symbol;
    state->edges[state->edge_count].target = target;
    state->edge_count += 1U;
    return 0;
}

dfa_state *dfa_state_get_edge(const dfa_state *state, int symbol) {
    size_t i;

    if (state == NULL) {
        return NULL;
    }

    for (i = 0U; i < state->edge_count; ++i) {
        if (state->edges[i].symbol == symbol) {
            return state->edges[i].target;
        }
    }
    return NULL;
}
