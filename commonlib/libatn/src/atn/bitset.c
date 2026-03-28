#include "atn/bitset.h"

#include <stdlib.h>
#include <string.h>

static size_t bitset_word_count(size_t bit_count) {
    return (bit_count + 63U) / 64U;
}

bitset *bitset_create(size_t bit_count) {
    bitset *value;

    value = (bitset *)calloc(1U, sizeof(*value));
    if (value == NULL) {
        return NULL;
    }

    value->word_count = bitset_word_count(bit_count);
    value->bit_count = bit_count;
    if (value->word_count == 0U) {
        return value;
    }

    value->words = (uint64_t *)calloc(value->word_count, sizeof(uint64_t));
    if (value->words == NULL) {
        free(value);
        return NULL;
    }

    return value;
}

bitset *bitset_clone(const bitset *source) {
    bitset *copy;

    if (source == NULL) {
        return NULL;
    }

    copy = bitset_create(source->bit_count);
    if (copy == NULL) {
        return NULL;
    }

    if (source->word_count > 0U) {
        memcpy(copy->words, source->words, source->word_count * sizeof(uint64_t));
    }
    return copy;
}

void bitset_destroy(bitset *value) {
    if (value == NULL) {
        return;
    }
    free(value->words);
    free(value);
}

int bitset_set(bitset *value, size_t bit_index) {
    size_t word_index;
    size_t bit_offset;

    if (value == NULL || bit_index >= value->bit_count) {
        return -1;
    }

    word_index = bit_index / 64U;
    bit_offset = bit_index % 64U;
    value->words[word_index] |= ((uint64_t)1U << bit_offset);
    return 0;
}

int bitset_clear(bitset *value, size_t bit_index) {
    size_t word_index;
    size_t bit_offset;

    if (value == NULL || bit_index >= value->bit_count) {
        return -1;
    }

    word_index = bit_index / 64U;
    bit_offset = bit_index % 64U;
    value->words[word_index] &= ~((uint64_t)1U << bit_offset);
    return 0;
}

bool bitset_test(const bitset *value, size_t bit_index) {
    size_t word_index;
    size_t bit_offset;

    if (value == NULL || bit_index >= value->bit_count) {
        return false;
    }

    word_index = bit_index / 64U;
    bit_offset = bit_index % 64U;
    return (value->words[word_index] & ((uint64_t)1U << bit_offset)) != 0U;
}

int bitset_union(bitset *destination, const bitset *source) {
    size_t i;

    if (destination == NULL || source == NULL) {
        return -1;
    }
    if (destination->word_count != source->word_count) {
        return -1;
    }

    for (i = 0U; i < destination->word_count; ++i) {
        destination->words[i] |= source->words[i];
    }
    return 0;
}

void bitset_reset(bitset *value) {
    if (value == NULL || value->word_count == 0U) {
        return;
    }
    memset(value->words, 0, value->word_count * sizeof(uint64_t));
}
