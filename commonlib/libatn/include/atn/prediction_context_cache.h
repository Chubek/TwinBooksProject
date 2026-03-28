#ifndef PREDICTION_CONTEXT_CACHE_H
#define PREDICTION_CONTEXT_CACHE_H

#include <stddef.h>
#include "prdiction_context.h"

typedef struct prediction_context_cache_entry {
    prdiction_context *context;
    struct prediction_context_cache_entry *next;
} prediction_context_cache_entry;

typedef struct prediction_context_cache {
    prediction_context_cache_entry **buckets;
    size_t bucket_count;
    size_t count;
} prediction_context_cache;

prediction_context_cache *prediction_context_cache_create(size_t bucket_count);
void prediction_context_cache_destroy(prediction_context_cache *cache);
prdiction_context *prediction_context_cache_get(prediction_context_cache *cache, prdiction_context *context);

#endif
