#include "atn/atn_simulator.h"

#include <stdlib.h>

#include "atn/atn_transition.h"

typedef struct atn_search_context {
    const atn *network;
    const token_stream *stream;
    unsigned char *visiting;
    size_t slot_count;
    size_t state_span;
} atn_search_context;

static size_t atn_search_slot(const atn_search_context *search, size_t state_number, size_t position) {
    return (position * search->state_span) + state_number;
}

static int atn_symbol_matches(const atn_transition *transition, int symbol) {
    if (transition->type == ATN_TRANSITION_TOKEN) {
        return transition->symbol == symbol;
    }
    if (transition->type == ATN_TRANSITION_SET) {
        if (symbol < 0) {
            return 0;
        }
        return bitset_test(transition->symbols, (size_t)symbol) ? 1 : 0;
    }
    return 0;
}

static int atn_predict_from(
    const atn_state *state,
    size_t position,
    int alternative,
    atn_search_context *search) {
    size_t slot;
    size_t i;

    if (state == NULL) {
        return -1;
    }

    slot = atn_search_slot(search, state->state_number, position);
    if (slot >= search->slot_count || search->visiting[slot] != 0U) {
        return -1;
    }
    search->visiting[slot] = 1U;

    if (state->is_accept_state) {
        search->visiting[slot] = 0U;
        return alternative > 0 ? alternative : 1;
    }

    for (i = 0U; i < state->transition_count; ++i) {
        const atn_transition *transition;
        const token *lookahead;
        int next_alternative;
        int prediction;

        transition = state->transitions[i];
        if (transition == NULL || transition->target == NULL) {
            continue;
        }

        next_alternative = alternative;
        if (state->type == ATN_STATE_DECISION && alternative == 0) {
            next_alternative = (int)i + 1;
        }

        if (transition->type == ATN_TRANSITION_EPSILON) {
            prediction = atn_predict_from(transition->target, position, next_alternative, search);
            if (prediction > 0) {
                search->visiting[slot] = 0U;
                return prediction;
            }
            continue;
        }

        if (transition->type == ATN_TRANSITION_ACTION) {
            if (transition->action != NULL) {
                transition->action(transition->user_data);
            }
            prediction = atn_predict_from(transition->target, position, next_alternative, search);
            if (prediction > 0) {
                search->visiting[slot] = 0U;
                return prediction;
            }
            continue;
        }

        lookahead = token_stream_lt(search->stream, position + 1U);
        if (lookahead == NULL) {
            continue;
        }

        if (transition->type == ATN_TRANSITION_PREDICATE) {
            if (transition->predicate != NULL && transition->predicate(transition->user_data, lookahead)) {
                prediction = atn_predict_from(transition->target, position, next_alternative, search);
                if (prediction > 0) {
                    search->visiting[slot] = 0U;
                    return prediction;
                }
            }
            continue;
        }

        if (atn_symbol_matches(transition, lookahead->type)) {
            prediction = atn_predict_from(transition->target, position + 1U, next_alternative, search);
            if (prediction > 0) {
                search->visiting[slot] = 0U;
                return prediction;
            }
        }
    }

    search->visiting[slot] = 0U;
    return -1;
}

atn_simulator *atn_simulator_create(atn *network) {
    atn_simulator *simulator;

    if (network == NULL) {
        return NULL;
    }

    simulator = (atn_simulator *)calloc(1U, sizeof(*simulator));
    if (simulator == NULL) {
        return NULL;
    }
    simulator->network = network;
    return simulator;
}

void atn_simulator_destroy(atn_simulator *simulator) {
    if (simulator == NULL) {
        return;
    }
    free(simulator);
}

int atn_simulator_predict(atn_simulator *simulator, token_stream *stream, size_t decision_state_number) {
    atn_state *decision_state;
    atn_search_context search;
    size_t token_count;

    if (simulator == NULL || simulator->network == NULL || stream == NULL) {
        return -1;
    }

    decision_state = atn_get_state(simulator->network, decision_state_number);
    if (decision_state == NULL) {
        decision_state = simulator->network->start_state;
    }
    if (decision_state == NULL) {
        return -1;
    }

    token_count = token_stream_size(stream);
    search.network = simulator->network;
    search.stream = stream;
    search.state_span = simulator->network->state_count == 0U ? 1U : simulator->network->state_count;
    search.slot_count = (token_count + 1U) * search.state_span;
    search.visiting = (unsigned char *)calloc(search.slot_count, sizeof(unsigned char));
    if (search.visiting == NULL) {
        return -1;
    }

    decision_state = atn_get_state(simulator->network, decision_state_number);
    if (decision_state == NULL) {
        decision_state = simulator->network->start_state;
    }

    decision_state = decision_state != NULL ? decision_state : simulator->network->start_state;
    if (decision_state == NULL) {
        free(search.visiting);
        return -1;
    }

    {
        size_t mark;
        int prediction;

        mark = token_stream_mark(stream);
        prediction = atn_predict_from(decision_state, mark, 0, &search);
        free(search.visiting);
        return prediction;
    }
}
