# FiniteAutomaton

A simple deterministic finite automaton (DFA) implementation in C++17.

## Features

- Add states and alphabet symbols.
- Set the initial state and add final states.
- Add deterministic transitions.
- Check whether an input string is accepted.

The automaton is allowed to have missing transitions. If processing an input symbol has no matching transition, or the symbol is outside the alphabet, the input is rejected.

## Build and run

```bash
cmake -S . -B build
cmake --build build
./build/finite_automaton_demo
```

The demo accepts a binary string and checks whether it contains an even number of `1` symbols.

## Run tests

```bash
ctest --test-dir build --output-on-failure
```
