#include "atn/prdiction_context.h"

#include <stdlib.h>

prdiction_context *prdiction_context_create(size_t return_state, prdiction_context *parent) {
    prdiction_context *context;

    context = (prdiction_context *)calloc(1U, sizeof(*context));
    if (context == NULL) {
        return NULL;
    }

    context->return_state = return_state;
    context->parent = prdiction_context_retain(parent);
    context->reference_count = 1U;
    return context;
}

prdiction_context *prdiction_context_retain(prdiction_context *context) {
    if (context == NULL) {
        return NULL;
    }
    context->reference_count += 1U;
    return context;
}

void prdiction_context_release(prdiction_context *context) {
    if (context == NULL) {
        return;
    }
    if (context->reference_count == 0U) {
        return;
    }
    context->reference_count -= 1U;
    if (context->reference_count == 0U) {
        prdiction_context_release(context->parent);
        free(context);
    }
}

int prdiction_context_equals(const prdiction_context *left, const prdiction_context *right) {
    if (left == right) {
        return 1;
    }
    if (left == NULL || right == NULL) {
        return 0;
    }
    if (left->return_state != right->return_state) {
        return 0;
    }
    return prdiction_context_equals(left->parent, right->parent);
}

size_t prdiction_context_hash(const prdiction_context *context) {
    size_t hash;

    if (context == NULL) {
        return 2166136261U;
    }

    hash = 2166136261U;
    hash ^= context->return_state + 0x9e3779b97f4a7c15ULL + (hash << 6U) + (hash >> 2U);
    hash ^= prdiction_context_hash(context->parent) + 0x9e3779b97f4a7c15ULL + (hash << 6U) + (hash >> 2U);
    return hash;
}
