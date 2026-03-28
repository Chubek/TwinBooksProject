#ifndef HASHMAP_H
#define HASHMAP_H

#include <stddef.h>

typedef struct hashmap_entry {
    char *key;
    void *value;
    struct hashmap_entry *next;
} hashmap_entry;

typedef struct hashmap {
    hashmap_entry **buckets;
    size_t bucket_count;
    size_t size;
} hashmap;

hashmap *hashmap_create(size_t bucket_count);
void hashmap_destroy(hashmap *map, void (*value_destructor)(void *value));
int hashmap_put(hashmap *map, const char *key, void *value);
void *hashmap_get(const hashmap *map, const char *key);
int hashmap_contains(const hashmap *map, const char *key);
void *hashmap_remove(hashmap *map, const char *key);
size_t hashmap_size(const hashmap *map);

#endif
