# LibATN: The Library Providing Augmented Transition Networks

**Part of th TwinBooks Project, See PROJECT.md**

ATNs, or *Augment Transition Networks*, began their life as a toolset for natural language processing experts. A volume fo the "Symbolic Computation" journal, edited by Encarancacao and Hayes, introduced ATNs as such:

> Augmented Transition Network Grammars are at present the most widely used method for analyzing natural languages. Despite the increasing popularity of this method, no extensible paper has been written on them... ATNs are derived from state automata. Like a fininte state automaton, an ATN conssists of a collection of labeled states and *arcs*, with each transition carrying out a command.

It was not until Terance Parr used ATNs in his ALL(*) parser that, ATNs gained provennace. ALL(*) parsers are a form of LL(k) parer, except they use ATNs as a form of adaptive lookaeah.

This lookahead is achieved by *interpretation* of the network. Similar to how GLR parsers fork every possible ambiguous rule, ALL(*) 'emulate' the lookahead using ATNs.

This probejct is a C library that offers ATNs. These can be plugged into any application that needs it, chiefly, parsers. Not necessarily ALL(*) or LL(k), we can use adaptive lookahead in GLL parsers, or GLR parsers as well.

This library offers plug-and-play ATNs. You can just define the callbak for  an ATN, and have it predit the lookahead.

LLMs must view `AGENTS.md`.

## Build and Install

Configure and build:

```sh
cmake -S . -B build
cmake --build build -j
```

Install to the default prefix (`/usr/local`) or a custom prefix:

```sh
cmake --install build
cmake --install build --prefix /your/prefix
```

## Use with CMake

`libatn` installs a CMake package config so downstream projects can use:

```cmake
find_package(libatn CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE libatn::libatn)
```

If installed in a non-default prefix, set `CMAKE_PREFIX_PATH`:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/your/prefix
```

## Use with pkg-config

`libatn` also installs `libatn.pc`. Query flags with:

```sh
pkg-config --cflags --libs libatn
```

For non-default prefixes:

```sh
PKG_CONFIG_PATH=/your/prefix/lib/pkgconfig pkg-config --cflags --libs libatn
```

## Consumer Examples

This repository includes minimal downstream consumer examples:

- `examples/cmake-consumer` uses `find_package(libatn CONFIG REQUIRED)`.
- `examples/pkgconfig-consumer` uses `pkg-config --cflags --libs libatn`.
