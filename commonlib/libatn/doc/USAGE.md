# Usage

This page shows a minimal ATN setup and prediction call.

## Minimal Example

```c
#include "atn/atn.h"
#include "atn/atn_state.h"
#include "atn/atn_transition.h"
#include "atn/atn_simulator.h"
#include "atn/token.h"
#include "atn/token_stream.h"

/* Build ATN: decision -> token(1) -> token(2) -> stop */
atn *network = atn_create();
atn_state *s0 = atn_state_create(0U, ATN_STATE_DECISION, 0);
atn_state *s1 = atn_state_create(1U, ATN_STATE_BASIC, 0);
atn_state *s2 = atn_state_create(2U, ATN_STATE_RULE_STOP, 0);

atn_state_add_transition(s0, atn_transition_create_token(s1, 1));
atn_state_add_transition(s1, atn_transition_create_token(s2, 2));

atn_add_state(network, s0);
atn_add_state(network, s1);
atn_add_state(network, s2);
atn_set_start_state(network, s0);

token_stream *stream = token_stream_create();
token_stream_push(stream, token_create(1, "alpha", 1U, 1U));
token_stream_push(stream, token_create(2, "beta", 1U, 7U));

atn_simulator *sim = atn_simulator_create(network);
int alt = atn_simulator_predict(sim, stream, 0U);
/* alt == 1 means first decision alternative selected */
```

## Cleanup

```c
atn_simulator_destroy(sim);
token_stream_destroy(stream);
atn_destroy(network);
```

## Building and Running

### Build Library

```sh
cmake -S . -B build
cmake --build build -j
```

### Run Smoke Test

```sh
ctest --test-dir build --output-on-failure
```

### Generate Docs

```sh
cmake --build build --target docs
```
