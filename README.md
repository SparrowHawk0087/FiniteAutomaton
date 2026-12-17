# FiniteAutomaton

A simple deterministic finite automaton (DFA) implementation in C++17.

## Features

- Add states and alphabet symbols.
- Set the initial state and add final states.
- Add deterministic transitions.
- Process an input symbol or a complete string.
- Get the current state and print the automaton structure.
- Check whether an input string is accepted.

## Main methods

- `reset()` returns the automaton to its initial state.
- `processSymbol(char)` performs one transition. It returns `false` if the symbol is outside the alphabet or the transition is missing.
- `processInput(string)` resets the automaton and processes the whole string. It returns `true` when every symbol was processed; this does not necessarily mean that the string is accepted. If processing fails, the current state remains the last reached state.
- `getCurrentState()` returns the current state name. It returns an empty string if no initial state has been set.
- `print(ostream&)` prints states, alphabet, initial and final states, current state, and transitions.
- `accepts(string)` checks whether the string is accepted without changing the current state.

## Build and run

```bash
cmake -S . -B build
cmake --build build
./build/finite_automaton_demo
```

The demo shows the automaton structure, processes a binary string, and reports the reached state and whether the string is accepted. The example automaton accepts strings containing an even number of `1` symbols.

## Run tests

```bash
ctest --test-dir build --output-on-failure
```
