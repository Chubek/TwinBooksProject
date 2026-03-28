#ifndef PRDICTION_CONTEXT_H
#define PRDICTION_CONTEXT_H

#include <stddef.h>

typedef struct prdiction_context {
    size_t return_state;
    struct prdiction_context *parent;
    size_t reference_count;
} prdiction_context;

prdiction_context *prdiction_context_create(size_t return_state, prdiction_context *parent);
prdiction_context *prdiction_context_retain(prdiction_context *context);
void prdiction_context_release(prdiction_context *context);
int prdiction_context_equals(const prdiction_context *left, const prdiction_context *right);
size_t prdiction_context_hash(const prdiction_context *context);

#endif
