#ifndef ATN_SIMULATOR_H
#define ATN_SIMULATOR_H

#include "atn.h"
#include "atn_config.h"
#include "token_stream.h"

/**
 * @brief Runtime ATN interpreter used for prediction.
 */
typedef struct atn_simulator {
    atn *network;
} atn_simulator;

/**
 * @brief Create a simulator bound to an ATN graph.
 *
 * @param network ATN graph to interpret.
 * @return New simulator or NULL on failure.
 */
atn_simulator *atn_simulator_create(atn *network);

/**
 * @brief Destroy a simulator instance.
 *
 * @param simulator Simulator to destroy.
 */
void atn_simulator_destroy(atn_simulator *simulator);

/**
 * @brief Predict the alternative reachable from a decision state.
 *
 * @param simulator Runtime simulator.
 * @param stream Input token stream.
 * @param decision_state_number Decision state to start from.
 * @return Predicted alternative index (>0), or -1 if no viable path exists.
 */
int atn_simulator_predict(atn_simulator *simulator, token_stream *stream, size_t decision_state_number);

#endif
