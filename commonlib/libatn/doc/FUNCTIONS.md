# API Function Index

This index groups the public API by module.

## Graph Construction

- `atn_create`, `atn_destroy`, `atn_add_state`, `atn_get_state`, `atn_set_start_state`
- `atn_state_create`, `atn_state_destroy`, `atn_state_add_transition`
- `atn_transition_create_epsilon`, `atn_transition_create_token`, `atn_transition_create_set`
- `atn_transition_create_predicate`, `atn_transition_create_action`, `atn_transition_destroy`

## Prediction Runtime

- `atn_simulator_create`, `atn_simulator_destroy`, `atn_simulator_predict`
- `atn_config_make`, `atn_config_dispose`, `atn_config_equals`
- `atn_config_set_create`, `atn_config_set_destroy`, `atn_config_set_add`, `atn_config_set_clear`
- `prdiction_context_create`, `prdiction_context_retain`, `prdiction_context_release`
- `prdiction_context_equals`, `prdiction_context_hash`
- `prediction_context_cache_create`, `prediction_context_cache_destroy`, `prediction_context_cache_get`

## DFA Cache

- `dfa_create`, `dfa_destroy`, `dfa_add_state`, `dfa_find_state_by_prediction`
- `dfa_state_create`, `dfa_state_destroy`, `dfa_state_set_edge`, `dfa_state_get_edge`

## Tokens and Streams

- `token_create`, `token_clone`, `token_set_index`, `token_destroy`
- `token_stream_create`, `token_stream_destroy`, `token_stream_push`
- `token_stream_lt`, `token_stream_la`, `token_stream_consume`
- `token_stream_seek`, `token_stream_mark`, `token_stream_size`
- `vocaulary_create`, `vocaulary_destroy`, `vocaulary_set`, `vocaulary_get`

## Parser and Trees

- `parser_create`, `parser_destroy`, `parser_predict`, `parser_consume`, `parser_current_token`
- `error_strategy_init_default`
- `parse_tree_create_rule`, `parse_tree_create_terminal`, `parse_tree_destroy`, `parse_tree_add_child`
- `parse_rule_context_create`, `parse_rule_context_destroy`

## Utilities

- `bitset_create`, `bitset_clone`, `bitset_destroy`
- `bitset_set`, `bitset_clear`, `bitset_test`, `bitset_union`, `bitset_reset`
- `hashmap_create`, `hashmap_destroy`, `hashmap_put`, `hashmap_get`
- `hashmap_contains`, `hashmap_remove`, `hashmap_size`
