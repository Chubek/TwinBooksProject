#ifndef PARSER_H
#define PARSER_H

#include "atn_simulator.h"
#include "error_strategy.h"
#include "token_stream.h"
#include "vocaulary.h"

typedef struct parser {
    token_stream *stream;
    vocaulary *vocabulary;
    atn_simulator *simulator;
    error_strategy strategy;
    void *user_data;
} parser;

parser *parser_create(token_stream *stream, vocaulary *vocabulary, atn_simulator *simulator);
void parser_destroy(parser *value);
int parser_predict(parser *value, size_t decision_state_number);
int parser_consume(parser *value);
const token *parser_current_token(const parser *value);

#endif
