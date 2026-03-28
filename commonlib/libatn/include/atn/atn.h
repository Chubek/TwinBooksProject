#ifndef ATN_H
#define ATN_H

#include <stddef.h>
#include "atn_state.h"

/**
 * @brief Static Augmented Transition Network graph.
 */
typedef struct atn {
    atn_state **states;
    size_t state_count;
    size_t state_capacity;
    atn_state *start_state;
} atn;

/**
 * @brief Allocate a new empty ATN graph.
 *
 * @return Pointer to a new graph, or NULL on allocation failure.
 */
atn *atn_create(void);

/**
 * @brief Destroy an ATN graph and all owned states/transitions.
 *
 * @param value Graph instance to destroy.
 */
void atn_destroy(atn *value);

/**
 * @brief Insert a state into the ATN by its state number.
 *
 * @param value Graph instance.
 * @param state State to insert.
 * @return 0 on success, -1 on error.
 */
int atn_add_state(atn *value, atn_state *state);

/**
 * @brief Lookup a state by state number.
 *
 * @param value Graph instance.
 * @param state_number Target state number.
 * @return Matching state pointer or NULL if absent.
 */
atn_state *atn_get_state(const atn *value, size_t state_number);

/**
 * @brief Set the graph start state.
 *
 * @param value Graph instance.
 * @param state Start state.
 * @return 0 on success, -1 on error.
 */
int atn_set_start_state(atn *value, atn_state *state);

#endif
