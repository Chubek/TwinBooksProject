#include "atn/parser.h"

#include <stdlib.h>

parser *parser_create(token_stream *stream, vocaulary *vocabulary, atn_simulator *simulator) {
    parser *value;

    if (stream == NULL || simulator == NULL) {
        return NULL;
    }

    value = (parser *)calloc(1U, sizeof(*value));
    if (value == NULL) {
        return NULL;
    }

    value->stream = stream;
    value->vocabulary = vocabulary;
    value->simulator = simulator;
    error_strategy_init_default(&value->strategy);
    return value;
}

void parser_destroy(parser *value) {
    if (value == NULL) {
        return;
    }
    free(value);
}

int parser_predict(parser *value, size_t decision_state_number) {
    int prediction;

    if (value == NULL || value->simulator == NULL) {
        return -1;
    }

    prediction = atn_simulator_predict(value->simulator, value->stream, decision_state_number);
    if (prediction < 0 && value->strategy.recover_inline != NULL) {
        return value->strategy.recover_inline(value);
    }
    return prediction;
}

int parser_consume(parser *value) {
    if (value == NULL || value->stream == NULL) {
        return -1;
    }
    return token_stream_consume(value->stream);
}

const token *parser_current_token(const parser *value) {
    if (value == NULL || value->stream == NULL) {
        return NULL;
    }
    return token_stream_lt(value->stream, 1U);
}
