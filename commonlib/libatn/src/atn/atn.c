#include "atn/atn.h"

#include <stdlib.h>

static int atn_reserve(atn *value, size_t needed) {
    atn_state **new_states;
    size_t new_capacity;
    size_t i;

    if (value->state_capacity >= needed) {
        return 0;
    }

    new_capacity = value->state_capacity == 0U ? 8U : value->state_capacity;
    while (new_capacity < needed) {
        new_capacity *= 2U;
    }

    new_states = (atn_state **)realloc(value->states, new_capacity * sizeof(*new_states));
    if (new_states == NULL) {
        return -1;
    }

    for (i = value->state_capacity; i < new_capacity; ++i) {
        new_states[i] = NULL;
    }

    value->states = new_states;
    value->state_capacity = new_capacity;
    return 0;
}

atn *atn_create(void) {
    return (atn *)calloc(1U, sizeof(atn));
}

void atn_destroy(atn *value) {
    size_t i;

    if (value == NULL) {
        return;
    }

    for (i = 0U; i < value->state_count; ++i) {
        atn_state_destroy(value->states[i]);
    }
    free(value->states);
    free(value);
}

int atn_add_state(atn *value, atn_state *state) {
    if (value == NULL || state == NULL) {
        return -1;
    }

    if (atn_reserve(value, state->state_number + 1U) != 0) {
        return -1;
    }

    if (value->states[state->state_number] != NULL) {
        return -1;
    }

    value->states[state->state_number] = state;
    if (state->state_number + 1U > value->state_count) {
        value->state_count = state->state_number + 1U;
    }
    if (value->start_state == NULL) {
        value->start_state = state;
    }
    return 0;
}

atn_state *atn_get_state(const atn *value, size_t state_number) {
    if (value == NULL || state_number >= value->state_count) {
        return NULL;
    }
    return value->states[state_number];
}

int atn_set_start_state(atn *value, atn_state *state) {
    if (value == NULL || state == NULL) {
        return -1;
    }
    value->start_state = state;
    return 0;
}
