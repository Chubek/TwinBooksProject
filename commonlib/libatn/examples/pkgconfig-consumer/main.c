#include <stdlib.h>

#include "atn/token.h"

int main(void) {
    token *value;

    value = token_create(2, "pkg-config", 1U, 1U);
    if (value == NULL) {
        return EXIT_FAILURE;
    }

    token_destroy(value);
    return EXIT_SUCCESS;
}
