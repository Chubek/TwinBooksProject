#ifndef ATN_TRANSITION_H
#define ATN_TRANSITION_H

#include "atn_callbac.h"
#include "bitset.h"

struct atn_state;

typedef enum atn_transition_type {
    ATN_TRANSITION_EPSILON = 0,
    ATN_TRANSITION_TOKEN = 1,
    ATN_TRANSITION_SET = 2,
    ATN_TRANSITION_PREDICATE = 3,
    ATN_TRANSITION_ACTION = 4
} atn_transition_type;

typedef struct atn_transition {
    atn_transition_type type;
    struct atn_state *target;
    int symbol;
    bitset *symbols;
    atn_predicate_fn predicate;
    atn_action_fn action;
    void *user_data;
} atn_transition;

atn_transition *atn_transition_create_epsilon(struct atn_state *target);
atn_transition *atn_transition_create_token(struct atn_state *target, int symbol);
atn_transition *atn_transition_create_set(struct atn_state *target, const bitset *symbols);
atn_transition *atn_transition_create_predicate(struct atn_state *target, atn_predicate_fn predicate, void *user_data);
atn_transition *atn_transition_create_action(struct atn_state *target, atn_action_fn action, void *user_data);
void atn_transition_destroy(atn_transition *value);

#endif
