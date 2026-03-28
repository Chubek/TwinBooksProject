#ifndef ERROR_STRATEGY_H
#define ERROR_STRATEGY_H

struct parser;
struct token;

typedef struct error_strategy {
    void (*report_error)(struct parser *parser, const struct token *offending_token, const char *message);
    int (*recover_inline)(struct parser *parser);
} error_strategy;

void error_strategy_init_default(error_strategy *strategy);

#endif
