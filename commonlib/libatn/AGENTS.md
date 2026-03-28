# AGENTS.md — Directions for LLM Agents Working on LibATN

This file contains operational rules and expectations for **LLM agents modifying or extending LibATN**.

Agents must read this file before making changes.

LibATN is a **portable ISO C11 library implementing Augmented Transition Networks (ATNs)**.  
Its purpose is to allow external applications — primarily parsers — to construct and interpret ATNs for adaptive lookahead and grammar analysis.

LibATN **does not implement a full parser generator**.  
Instead, it provides the **ATN runtime and supporting structures** that other programs can use.

The design goal is **clarity, portability, and correctness of the ATN model**.

---

# Core Concept

An **ATN (Augmented Transition Network)** is a directed graph of states connected by arcs.

Each arc:

• checks a condition (token, set, epsilon, etc.)  
• optionally performs a command or callback  
• moves execution to another state

Compared to a DFA:

DFA transition:
```
(state, symbol) → state
```

ATN transition:
```
(state, condition) → {command(s)} → state
```

Because ATNs allow epsilon transitions, rule calls, and actions, they can represent **context‑free grammar behavior**.

LibATN interprets the network to perform **lookahead prediction**.

---

# What LibATN Is Responsible For

LibATN provides:

• ATN graph structures  
• transition types  
• ATN configuration tracking  
• runtime ATN simulation  
• DFA caching of prediction results  
• prediction context tracking  
• token and token stream abstraction  
• parser runtime helpers  

LibATN **does not define a grammar language** and **does not generate code**.

Applications using LibATN must:

• construct ATNs  
• provide tokens  
• define callbacks or semantic actions

---

# How LibATN Is Intended To Be Used

Typical workflow:

1. A client program constructs an ATN representing a grammar rule network.
2. Tokens are supplied via `token_stream`.
3. `atn_simulator` interprets the ATN starting at a decision state.
4. Possible paths are explored via `atn_config` sets.
5. Results are cached into `dfa` structures for faster prediction.
6. The predicted alternative is returned to the caller.

This enables **adaptive LL(k) prediction** similar to ALL(*) parsing.

The library may also be used for:

• GLR or GLL lookahead probes  
• grammar analysis tools  
• DSL interpreters  
• experimental parsing algorithms

---

# Design Principles

Agents must preserve these principles:

### 1. ISO C11 Only

The library must compile with a strict ISO C11 compiler.

Do not introduce:

• compiler extensions  
• C++ code  
• platform‑specific dependencies

Allowed headers are from the C standard library only.

---

### 2. Clear Separation of Responsibilities

Each module has a single responsibility.

Examples:

ATN structures:
```
atn_state
atn_transition
atn
```

Runtime prediction:
```
atn_simulator
atn_config
prediction_context
```

Caching:
```
dfa
dfa_state
```

Utility containers:
```
bitset
hashmap
```

Do not mix responsibilities between modules.

---

### 3. Deterministic Behavior

LibATN must be deterministic.

Agents must not add:

• randomness  
• time‑dependent logic  
• hidden global state

Prediction results must depend only on:

• the ATN  
• the input token stream  
• the prediction context

---

### 4. Reentrancy

Core logic must be **reentrant and thread‑safe** when used with separate instances.

Avoid global mutable state.

---

### 5. Memory Ownership Must Be Clear

Every structure must document:

• who allocates it  
• who frees it

Agents must not introduce memory leaks.

---

# Expected Behavior From Agents

Agents working on LibATN should:

• keep the architecture minimal  
• maintain naming consistency  
• add documentation for new APIs  
• avoid speculative or unused abstractions  
• keep algorithms readable rather than clever

Agents should prefer **explicit code over macros** unless performance requires otherwise.

---

# Mistakes Agents Must Avoid

Do not introduce:

### Architecture violations

Examples:

• storing DFA prediction state inside ATN nodes  
• embedding token logic inside ATN structures

ATN is the **static network**, DFA is the **runtime cache**.

---

### Non‑portable code

Do not add:

```
windows.h
unistd.h
pthread.h
```

These do not belong in the core library.

---

### Header/source mismatches

Each public header must have a corresponding implementation file.

---

### Unclear naming

Use descriptive names:

Good:
```
prediction_context
atn_config
token_stream
```

Bad:
```
ctx
node2
helper_tmp
```

---

### Silent structural changes

Do not change public struct layouts or APIs without updating:

• documentation
• examples
• dependent modules

---

# Project File Structure

```
include/atn/
```

Public API headers.

These define the library interface used by applications.

Important components:

```
atn.h
atn_state.h
atn_transition.h
atn_config.h
atn_simulator.h
dfa.h
dfa_state.h
prediction_context.h
prediction_context_cache.h
token.h
token_stream.h
parser.h
parse_rule_context.h
parse_tree.h
error_strategy.h
bitset.h
hashmap.h
vocabulary.h
```

---

```
src/atn/
```

Implementations of the above modules.

Files correspond roughly 1:1 with headers.

---

```
doc/
```

Documentation, guides, and generated API references.

---

```
scripts/
```

Build helpers for:

• compiling the library  
• generating documentation  
• packaging releases

---

# Coding Style

Follow these conventions:

Indentation:
```
4 spaces
```

Braces:
```
if (condition) {
    ...
}
```

Struct naming:
```
snake_case
```

Constants:
```
UPPER_CASE
```

Avoid excessive macros.

Prefer inline functions where possible.

---

# When Agents Are Unsure

If a modification affects:

• ATN semantics  
• prediction correctness  
• DFA caching behavior  

Agents should **not guess**.

Instead they should:

1. review documentation in `doc/`
2. examine related modules
3. maintain consistency with the existing implementation

---

# Final Rule

LibATN is a **low‑level parsing infrastructure library**.

Agents must prioritize:

correctness  
clarity  
portability  

over cleverness or premature optimization.
