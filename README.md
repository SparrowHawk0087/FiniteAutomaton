# FiniteAutomaton

A simple deterministic finite automaton (DFA) implementation in C++17.

## Features

- Add states and alphabet symbols.
- Set the initial state and add final states.
- Add deterministic transitions.
- Process an input symbol or a complete string.
- Record the sequence of transitions while processing an input string.
- Find reachable and unreachable states from the initial state.
- Get states, alphabet symbols, initial and final states, and the transition table.
- Check whether the automaton has every required transition.
- Print the automaton structure.
- Check whether an input string is accepted.

## Main methods

- `reset()` returns the automaton to its initial state.
- `processSymbol(char)` performs one transition. It returns `false` if the symbol is outside the alphabet or the transition is missing.
- `processInput(string)` resets the automaton and processes the whole string. It returns `true` when every symbol was processed; this does not necessarily mean that the string is accepted. If processing fails, the current state remains the last reached state.
- `processInputWithTrace(string, trace)` does the same and stores every successful transition as a `(from, symbol, to)` step. If processing fails, the trace contains the successful prefix and the current state remains the last reached state.
- `getReachableStates()` returns the states reachable from the initial state by following existing transitions. It uses breadth-first search and visits each state at most once.
- `getUnreachableStates()` returns all states not reached by that search. If no initial state is set, the reachable set is empty and every existing state is reported as unreachable.
- `getCurrentState()` returns the current state name. It returns an empty string if no initial state has been set.
- `getStates()` returns a constant reference to all states.
- `getAlphabet()` returns a constant reference to the alphabet.
- `getFinalStates()` returns a constant reference to the final states.
- `getInitialState()` returns a constant reference to the initial state name. It returns an empty string if no initial state has been set.
- `getTransitions()` returns a constant reference to the transition table. Each key consists of a pair `(state, symbol)`, and its value is the destination state.
- `isComplete()` returns `true` when every state has a transition for every symbol in the alphabet. It returns `false` when the state set is empty or at least one transition is missing. The initial state is checked separately.
- `isCurrentStateFinal()` returns `true` if the current state belongs to the set of final states. It returns `false` if no initial state is set or the current state is not final.
- `print(ostream&)` prints states, alphabet, initial and final states, current state, and transitions.
- `accepts(string)` checks whether the string is accepted without changing the current state.

## Build and run

1. Open `FiniteAutomaton.sln` in Visual Studio 2022.
2. Select the `Debug | x64` configuration.
3. Set `FiniteAutomaton` as the startup project.
4. Build and run with **Ctrl+F5**.

The demo shows the automaton structure, processes a binary string, and reports the reached state and whether the string is accepted. The example automaton accepts strings containing an even number of `1` symbols.

## Run tests

1. Set `FiniteAutomatonTests` as the startup project.
2. Build and run with **Ctrl+F5**.
3. Check the `Passed` and `Failed` counters. The test executable returns exit code `0` when all tests pass.

The test project compiles the same `FiniteAutomaton.cpp` implementation as the demo and keeps the test code separate from the application entry point.
