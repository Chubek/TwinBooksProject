#include <stdio.h>
#include <stdlib.h>

#include "atn/atn.h"
#include "atn/atn_simulator.h"
#include "atn/atn_state.h"
#include "atn/atn_transition.h"
#include "atn/token.h"
#include "atn/token_stream.h"

static int build_token_stream(token_stream **out_stream) {
    token_stream *stream;
    token *first;
    token *second;

    stream = token_stream_create();
    if (stream == NULL) {
        return -1;
    }

    first = token_create(1, "alpha", 1U, 1U);
    second = token_create(2, "beta", 1U, 7U);
    if (first == NULL || second == NULL) {
        token_destroy(first);
        token_destroy(second);
        token_stream_destroy(stream);
        return -1;
    }

    if (token_stream_push(stream, first) != 0 || token_stream_push(stream, second) != 0) {
        token_stream_destroy(stream);
        return -1;
    }

    *out_stream = stream;
    return 0;
}

int main(void) {
    atn *network;
    atn_state *s0;
    atn_state *s1;
    atn_state *s2;
    atn_transition *t01;
    atn_transition *t12;
    token_stream *stream;
    atn_simulator *simulator;
    int prediction;

    network = atn_create();
    if (network == NULL) {
        return EXIT_FAILURE;
    }

    s0 = atn_state_create(0U, ATN_STATE_DECISION, 0);
    s1 = atn_state_create(1U, ATN_STATE_BASIC, 0);
    s2 = atn_state_create(2U, ATN_STATE_RULE_STOP, 0);
    if (s0 == NULL || s1 == NULL || s2 == NULL) {
        atn_state_destroy(s0);
        atn_state_destroy(s1);
        atn_state_destroy(s2);
        atn_destroy(network);
        return EXIT_FAILURE;
    }

    t01 = atn_transition_create_token(s1, 1);
    t12 = atn_transition_create_token(s2, 2);
    if (t01 == NULL || t12 == NULL) {
        atn_transition_destroy(t01);
        atn_transition_destroy(t12);
        atn_state_destroy(s0);
        atn_state_destroy(s1);
        atn_state_destroy(s2);
        atn_destroy(network);
        return EXIT_FAILURE;
    }

    if (atn_state_add_transition(s0, t01) != 0 || atn_state_add_transition(s1, t12) != 0) {
        atn_destroy(network);
        return EXIT_FAILURE;
    }

    if (atn_add_state(network, s0) != 0 || atn_add_state(network, s1) != 0 || atn_add_state(network, s2) != 0) {
        atn_destroy(network);
        return EXIT_FAILURE;
    }

    if (atn_set_start_state(network, s0) != 0) {
        atn_destroy(network);
        return EXIT_FAILURE;
    }

    if (build_token_stream(&stream) != 0) {
        atn_destroy(network);
        return EXIT_FAILURE;
    }

    simulator = atn_simulator_create(network);
    if (simulator == NULL) {
        token_stream_destroy(stream);
        atn_destroy(network);
        return EXIT_FAILURE;
    }

    prediction = atn_simulator_predict(simulator, stream, 0U);
    if (prediction != 1) {
        fprintf(stderr, "smoke prediction failed: expected 1 got %d\n", prediction);
        atn_simulator_destroy(simulator);
        token_stream_destroy(stream);
        atn_destroy(network);
        return EXIT_FAILURE;
    }

    atn_simulator_destroy(simulator);
    token_stream_destroy(stream);
    atn_destroy(network);
    return EXIT_SUCCESS;
}
