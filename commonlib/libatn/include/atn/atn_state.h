#ifndef ATN_STATE_H
#define ATN_STATE_H

#include <stdbool.h>
#include <stddef.h>

struct atn_transition;

typedef enum atn_state_type {
    ATN_STATE_BASIC = 0,
    ATN_STATE_RULE_START = 1,
    ATN_STATE_RULE_STOP = 2,
    ATN_STATE_DECISION = 3
} atn_state_type;

typedef struct atn_state {
    size_t state_number;
    int rule_index;
    atn_state_type type;
    bool is_accept_state;
    size_t transition_count;
    size_t transition_capacity;
    struct atn_transition **transitions;
} atn_state;

atn_state *atn_state_create(size_t state_number, atn_state_type type, int rule_index);
void atn_state_destroy(atn_state *state);
int atn_state_add_transition(atn_state *state, struct atn_transition *transition);

#endif
