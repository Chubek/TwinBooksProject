# LibATN Guide

LibATN is a low-level runtime for **Augmented Transition Networks (ATNs)** written in portable ISO C11.
It provides the data structures and execution logic needed to perform adaptive parser lookahead.

## What LibATN Provides

- ATN graph objects (`atn`, `atn_state`, `atn_transition`)
- Runtime prediction machinery (`atn_simulator`, `atn_config`, `prdiction_context`)
- DFA cache structures (`dfa`, `dfa_state`)
- Token abstractions (`token`, `token_stream`, `vocaulary`)
- Parse helpers (`parser`, `parse_tree`, `parse_rule_context`)
- Utility containers (`bitset`, `hashmap`)

## Core Model

ATN edges are richer than DFA transitions. In LibATN, a transition can:

- consume a token symbol,
- match a set of symbols,
- advance without consuming input (epsilon),
- evaluate a predicate callback,
- execute an action callback.

This allows LibATN to represent control flow commonly used for grammar lookahead.

## Typical Flow

1. Build ATN states and transitions.
2. Place states in an `atn` and choose a start/decision state.
3. Load tokens into a `token_stream`.
4. Run `atn_simulator_predict(...)` to obtain an alternative.
5. Optionally consume tokens and continue with parser logic.

## Ownership and Lifetime

The library uses explicit ownership patterns:

- `token_stream_destroy` destroys owned `token` items.
- `atn_destroy` destroys owned `atn_state` items.
- `atn_state_destroy` destroys owned `atn_transition` items.
- `parse_tree_destroy` recursively destroys child nodes.
- Prediction contexts use retain/release (`prdiction_context_retain` / `prdiction_context_release`).

## Error Handling Conventions

Most mutating functions return `0` on success and `-1` on failure.
Pointers return `NULL` when allocation or lookup fails.

## Portability

LibATN is designed for strict ISO C11 and avoids platform-specific APIs.
