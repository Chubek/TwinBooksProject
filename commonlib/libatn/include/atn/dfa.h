#ifndef DFA_H
#define DFA_H

#include <stddef.h>
#include "dfa_state.h"

typedef struct dfa {
    dfa_state *start_state;
    dfa_state **states;
    size_t state_count;
    size_t state_capacity;
} dfa;

dfa *dfa_create(void);
void dfa_destroy(dfa *value);
int dfa_add_state(dfa *value, dfa_state *state);
dfa_state *dfa_find_state_by_prediction(const dfa *value, int prediction);

#endif
