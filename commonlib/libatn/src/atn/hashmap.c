#include "atn/hashmap.h"

#include <stdlib.h>
#include <string.h>

static char *hashmap_strdup(const char *source) {
    size_t length;
    char *copy;

    if (source == NULL) {
        return NULL;
    }

    length = strlen(source);
    copy = (char *)malloc(length + 1U);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, source, length + 1U);
    return copy;
}

static size_t hashmap_hash(const char *text) {
    const unsigned char *ptr;
    size_t hash;

    hash = 1469598103934665603ULL;
    ptr = (const unsigned char *)text;
    while (*ptr != '\0') {
        hash ^= (size_t)(*ptr);
        hash *= 1099511628211ULL;
        ++ptr;
    }
    return hash;
}

static size_t hashmap_bucket_index(const hashmap *map, const char *key) {
    return hashmap_hash(key) % map->bucket_count;
}

hashmap *hashmap_create(size_t bucket_count) {
    hashmap *map;

    if (bucket_count == 0U) {
        bucket_count = 64U;
    }

    map = (hashmap *)calloc(1U, sizeof(*map));
    if (map == NULL) {
        return NULL;
    }

    map->buckets = (hashmap_entry **)calloc(bucket_count, sizeof(*map->buckets));
    if (map->buckets == NULL) {
        free(map);
        return NULL;
    }

    map->bucket_count = bucket_count;
    return map;
}

void hashmap_destroy(hashmap *map, void (*value_destructor)(void *value)) {
    size_t i;

    if (map == NULL) {
        return;
    }

    for (i = 0U; i < map->bucket_count; ++i) {
        hashmap_entry *entry;
        hashmap_entry *next;

        entry = map->buckets[i];
        while (entry != NULL) {
            next = entry->next;
            free(entry->key);
            if (value_destructor != NULL) {
                value_destructor(entry->value);
            }
            free(entry);
            entry = next;
        }
    }

    free(map->buckets);
    free(map);
}

int hashmap_put(hashmap *map, const char *key, void *value) {
    size_t bucket_index;
    hashmap_entry *entry;
    hashmap_entry *created;

    if (map == NULL || key == NULL) {
        return -1;
    }

    bucket_index = hashmap_bucket_index(map, key);
    entry = map->buckets[bucket_index];
    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            entry->value = value;
            return 0;
        }
        entry = entry->next;
    }

    created = (hashmap_entry *)calloc(1U, sizeof(*created));
    if (created == NULL) {
        return -1;
    }

    created->key = hashmap_strdup(key);
    if (created->key == NULL) {
        free(created);
        return -1;
    }

    created->value = value;
    created->next = map->buckets[bucket_index];
    map->buckets[bucket_index] = created;
    map->size += 1U;
    return 0;
}

void *hashmap_get(const hashmap *map, const char *key) {
    size_t bucket_index;
    hashmap_entry *entry;

    if (map == NULL || key == NULL || map->bucket_count == 0U) {
        return NULL;
    }

    bucket_index = hashmap_bucket_index(map, key);
    entry = map->buckets[bucket_index];
    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            return entry->value;
        }
        entry = entry->next;
    }
    return NULL;
}

int hashmap_contains(const hashmap *map, const char *key) {
    return hashmap_get(map, key) != NULL ? 1 : 0;
}

void *hashmap_remove(hashmap *map, const char *key) {
    size_t bucket_index;
    hashmap_entry *entry;
    hashmap_entry *previous;

    if (map == NULL || key == NULL || map->bucket_count == 0U) {
        return NULL;
    }

    bucket_index = hashmap_bucket_index(map, key);
    previous = NULL;
    entry = map->buckets[bucket_index];
    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            void *value;
            if (previous == NULL) {
                map->buckets[bucket_index] = entry->next;
            } else {
                previous->next = entry->next;
            }
            value = entry->value;
            free(entry->key);
            free(entry);
            map->size -= 1U;
            return value;
        }
        previous = entry;
        entry = entry->next;
    }

    return NULL;
}

size_t hashmap_size(const hashmap *map) {
    if (map == NULL) {
        return 0U;
    }
    return map->size;
}
