#include "atn/prediction_context_cache.h"

#include <stdlib.h>

static size_t prediction_context_cache_bucket(
    const prediction_context_cache *cache,
    const prdiction_context *context) {
    return prdiction_context_hash(context) % cache->bucket_count;
}

prediction_context_cache *prediction_context_cache_create(size_t bucket_count) {
    prediction_context_cache *cache;

    if (bucket_count == 0U) {
        bucket_count = 128U;
    }

    cache = (prediction_context_cache *)calloc(1U, sizeof(*cache));
    if (cache == NULL) {
        return NULL;
    }

    cache->buckets = (prediction_context_cache_entry **)calloc(
        bucket_count, sizeof(*cache->buckets));
    if (cache->buckets == NULL) {
        free(cache);
        return NULL;
    }

    cache->bucket_count = bucket_count;
    return cache;
}

void prediction_context_cache_destroy(prediction_context_cache *cache) {
    size_t i;

    if (cache == NULL) {
        return;
    }

    for (i = 0U; i < cache->bucket_count; ++i) {
        prediction_context_cache_entry *entry;
        prediction_context_cache_entry *next;

        entry = cache->buckets[i];
        while (entry != NULL) {
            next = entry->next;
            prdiction_context_release(entry->context);
            free(entry);
            entry = next;
        }
    }

    free(cache->buckets);
    free(cache);
}

prdiction_context *prediction_context_cache_get(prediction_context_cache *cache, prdiction_context *context) {
    prediction_context_cache_entry *entry;
    size_t bucket;

    if (cache == NULL || context == NULL) {
        return NULL;
    }

    bucket = prediction_context_cache_bucket(cache, context);
    entry = cache->buckets[bucket];
    while (entry != NULL) {
        if (prdiction_context_equals(entry->context, context)) {
            prdiction_context_release(context);
            return prdiction_context_retain(entry->context);
        }
        entry = entry->next;
    }

    entry = (prediction_context_cache_entry *)calloc(1U, sizeof(*entry));
    if (entry == NULL) {
        return context;
    }

    entry->context = prdiction_context_retain(context);
    entry->next = cache->buckets[bucket];
    cache->buckets[bucket] = entry;
    cache->count += 1U;
    return context;
}
