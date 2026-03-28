#include "atn/atn_state.h"

#include <stdlib.h>

#include "atn/atn_transition.h"

static int atn_state_reserve(atn_state *state, size_t needed) {
    struct atn_transition **new_transitions;
    size_t new_capacity;

    if (state->transition_capacity >= needed) {
        return 0;
    }

    new_capacity = state->transition_capacity == 0U ? 4U : state->transition_capacity;
    while (new_capacity < needed) {
        new_capacity *= 2U;
    }

    new_transitions = (struct atn_transition **)realloc(
        state->transitions, new_capacity * sizeof(*new_transitions));
    if (new_transitions == NULL) {
        return -1;
    }

    state->transitions = new_transitions;
    state->transition_capacity = new_capacity;
    return 0;
}

atn_state *atn_state_create(size_t state_number, atn_state_type type, int rule_index) {
    atn_state *state;

    state = (atn_state *)calloc(1U, sizeof(*state));
    if (state == NULL) {
        return NULL;
    }

    state->state_number = state_number;
    state->type = type;
    state->rule_index = rule_index;
    state->is_accept_state = type == ATN_STATE_RULE_STOP;
    return state;
}

void atn_state_destroy(atn_state *state) {
    size_t i;

    if (state == NULL) {
        return;
    }

    for (i = 0U; i < state->transition_count; ++i) {
        atn_transition_destroy(state->transitions[i]);
    }
    free(state->transitions);
    free(state);
}

int atn_state_add_transition(atn_state *state, struct atn_transition *transition) {
    if (state == NULL || transition == NULL) {
        return -1;
    }
    if (atn_state_reserve(state, state->transition_count + 1U) != 0) {
        return -1;
    }
    state->transitions[state->transition_count] = transition;
    state->transition_count += 1U;
    return 0;
}
