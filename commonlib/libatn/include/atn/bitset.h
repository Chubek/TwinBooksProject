#ifndef BITSET_H
#define BITSET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct bitset {
    uint64_t *words;
    size_t bit_count;
    size_t word_count;
} bitset;

bitset *bitset_create(size_t bit_count);
bitset *bitset_clone(const bitset *source);
void bitset_destroy(bitset *value);
int bitset_set(bitset *value, size_t bit_index);
int bitset_clear(bitset *value, size_t bit_index);
bool bitset_test(const bitset *value, size_t bit_index);
int bitset_union(bitset *destination, const bitset *source);
void bitset_reset(bitset *value);

#endif
