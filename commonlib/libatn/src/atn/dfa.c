#include "atn/dfa.h"

#include <stdlib.h>

static int dfa_reserve_states(dfa *value, size_t needed) {
    dfa_state **new_states;
    size_t new_capacity;

    if (value->state_capacity >= needed) {
        return 0;
    }

    new_capacity = value->state_capacity == 0U ? 8U : value->state_capacity;
    while (new_capacity < needed) {
        new_capacity *= 2U;
    }

    new_states = (dfa_state **)realloc(value->states, new_capacity * sizeof(*new_states));
    if (new_states == NULL) {
        return -1;
    }

    value->states = new_states;
    value->state_capacity = new_capacity;
    return 0;
}

dfa *dfa_create(void) {
    return (dfa *)calloc(1U, sizeof(dfa));
}

void dfa_destroy(dfa *value) {
    size_t i;

    if (value == NULL) {
        return;
    }

    for (i = 0U; i < value->state_count; ++i) {
        dfa_state_destroy(value->states[i]);
    }
    free(value->states);
    free(value);
}

int dfa_add_state(dfa *value, dfa_state *state) {
    if (value == NULL || state == NULL) {
        return -1;
    }

    if (dfa_reserve_states(value, value->state_count + 1U) != 0) {
        return -1;
    }

    value->states[value->state_count] = state;
    value->state_count += 1U;
    if (value->start_state == NULL) {
        value->start_state = state;
    }
    return 0;
}

dfa_state *dfa_find_state_by_prediction(const dfa *value, int prediction) {
    size_t i;

    if (value == NULL) {
        return NULL;
    }

    for (i = 0U; i < value->state_count; ++i) {
        if (value->states[i] != NULL && value->states[i]->prediction == prediction) {
            return value->states[i];
        }
    }
    return NULL;
}
