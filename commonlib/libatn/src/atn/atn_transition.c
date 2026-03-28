#include "atn/atn_transition.h"

#include <stdlib.h>

static atn_transition *atn_transition_create_base(atn_transition_type type, struct atn_state *target) {
    atn_transition *value;

    value = (atn_transition *)calloc(1U, sizeof(*value));
    if (value == NULL) {
        return NULL;
    }
    value->type = type;
    value->target = target;
    value->symbol = -1;
    return value;
}

atn_transition *atn_transition_create_epsilon(struct atn_state *target) {
    return atn_transition_create_base(ATN_TRANSITION_EPSILON, target);
}

atn_transition *atn_transition_create_token(struct atn_state *target, int symbol) {
    atn_transition *value;

    value = atn_transition_create_base(ATN_TRANSITION_TOKEN, target);
    if (value == NULL) {
        return NULL;
    }
    value->symbol = symbol;
    return value;
}

atn_transition *atn_transition_create_set(struct atn_state *target, const bitset *symbols) {
    atn_transition *value;

    value = atn_transition_create_base(ATN_TRANSITION_SET, target);
    if (value == NULL) {
        return NULL;
    }

    value->symbols = bitset_clone(symbols);
    if (symbols != NULL && value->symbols == NULL) {
        free(value);
        return NULL;
    }
    return value;
}

atn_transition *atn_transition_create_predicate(struct atn_state *target, atn_predicate_fn predicate, void *user_data) {
    atn_transition *value;

    value = atn_transition_create_base(ATN_TRANSITION_PREDICATE, target);
    if (value == NULL) {
        return NULL;
    }
    value->predicate = predicate;
    value->user_data = user_data;
    return value;
}

atn_transition *atn_transition_create_action(struct atn_state *target, atn_action_fn action, void *user_data) {
    atn_transition *value;

    value = atn_transition_create_base(ATN_TRANSITION_ACTION, target);
    if (value == NULL) {
        return NULL;
    }
    value->action = action;
    value->user_data = user_data;
    return value;
}

void atn_transition_destroy(atn_transition *value) {
    if (value == NULL) {
        return;
    }
    bitset_destroy(value->symbols);
    free(value);
}
