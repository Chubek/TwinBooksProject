#include "atn/error_strategy.h"

#include <stddef.h>

static void error_strategy_default_report_error(
    struct parser *parser,
    const struct token *offending_token,
    const char *message) {
    (void)parser;
    (void)offending_token;
    (void)message;
}

static int error_strategy_default_recover_inline(struct parser *parser) {
    (void)parser;
    return -1;
}

void error_strategy_init_default(error_strategy *strategy) {
    if (strategy == NULL) {
        return;
    }
    strategy->report_error = error_strategy_default_report_error;
    strategy->recover_inline = error_strategy_default_recover_inline;
}
