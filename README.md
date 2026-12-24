# FiniteAutomaton

A C++17 implementation of deterministic and nondeterministic finite automata.

## Features

- Add states and alphabet symbols.
- Set the initial state and add final states.
- Add deterministic transitions in a DFA.
- Add multiple possible destinations for the same state and input symbol in an NFA.
- Process NFA input by tracking the set of all currently reachable states.
- Process an input symbol or a complete string.
- Record the sequence of transitions while processing an input string.
- Find reachable and unreachable states from the initial state.
- Get states, alphabet symbols, initial and final states, and the transition table.
- Check whether the automaton has every required transition.
- Print the automaton structure.
- Check whether an input string is accepted by a DFA or NFA.
- Convert an NFA into an equivalent complete DFA using subset construction.
- Add epsilon transitions and calculate epsilon-closures in an epsilon-NFA.
- Remove epsilon transitions while preserving the accepted language.
- Minimize a DFA by merging equivalent states and removing unreachable states.
- Demonstrate and test the complete epsilon-NFA → NFA → DFA → minimal DFA conversion pipeline.

## Shared automaton structure

The abstract `AutomatonBase` class stores the components common to finite automata: states, alphabet, initial state, and final states. It also implements adding these elements, their getters, and printing the common part of an automaton. Its virtual `accepts()` and `print()` methods provide a common interface for working with a DFA, NFA, or epsilon-NFA through a base-class reference.

Both `FiniteAutomaton` (DFA) and `NondeterministicFiniteAutomaton` (NFA) inherit from this class. Their transition tables remain different: a DFA stores one destination state per state-symbol pair, while an NFA stores a set of possible destination states. `EpsilonNFA` continues to extend the NFA with epsilon transitions.

The DFA overrides `setInitialState()` so setting the initial state also resets its current execution state. The NFA and epsilon-NFA override the virtual printing operation, so epsilon transitions remain visible even when the object is accessed through a base-class reference. The base class also provides protected membership checks for states, alphabet symbols, and final states, so validation is shared without merging the different transition-table implementations.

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

## Nondeterministic finite automaton

The `NondeterministicFiniteAutomaton` class stores a set of destination states for each pair `(state, symbol)`. Calling `addTransition()` multiple times with the same source state and symbol adds alternative destinations. An identical transition is rejected.

- `getNextStates(states, symbol)` returns the union of destinations reachable from the supplied set of states by the symbol.
- `accepts(string)` starts with the initial state, updates the active-state set for every input symbol, and accepts when at least one active state is final after the whole input is processed.
- An empty active-state set or a symbol outside the alphabet causes rejection.
- The class does not implement epsilon transitions; use `EpsilonNFA` for automata with epsilon transitions.

## Epsilon-NFA

The `EpsilonNFA` class extends `NondeterministicFiniteAutomaton` with transitions that do not consume an input symbol.

- `addEpsilonTransition(from, to)` adds an epsilon transition between existing states.
- `epsilonClosure(states)` returns the supplied valid states and all states reachable through zero or more epsilon transitions. It uses a queue and a visited set, so epsilon cycles are handled safely.
- `accepts(string)` starts with the epsilon-closure of the initial state. After every input symbol it computes ordinary NFA destinations and then their epsilon-closure. A string is accepted when at least one active state is final after all input symbols have been read.
- The empty string is accepted when the initial state's epsilon-closure contains a final state.
- The acceptance method overrides the base NFA method, so calls through an NFA reference still use epsilon-NFA semantics.

## Removing epsilon transitions

The `EpsilonNFA::removeEpsilonTransitions()` method returns an equivalent ordinary `NondeterministicFiniteAutomaton`.

For every state q, the method first calculates its epsilon-closure E(q). The new transition function is:

`delta'(q, a) = E(union of delta(p, a) for every p in E(q))`

The new set of final states is:

`F' = { q in Q | E(q) intersects F }`

The original state set, alphabet, and initial state are preserved. Recalculating final states is essential because a state can reach an original final state using only epsilon transitions, including without consuming any input symbol.

## NFA to DFA conversion

The `AutomatonAlgorithms::determinize()` function applies subset construction to an ordinary NFA. An overload accepts `EpsilonNFA` directly: it first removes epsilon transitions, then applies the same subset construction. The explicit epsilon-NFA → NFA → DFA pipeline remains available when each intermediate automaton should be inspected.

Subset construction works as follows:

- The initial DFA state represents the singleton set containing the NFA initial state.
- A DFA transition is the union of all NFA destinations for the current subset and input symbol.
- A DFA state is final if its subset contains at least one NFA final state.
- Each discovered subset receives an identifier `D0`, `D1`, and so on. `DeterminizationResult::stateSubsets` stores the corresponding NFA state sets.
- The empty subset is included when a transition has no destination. It becomes a non-final sink state with loops on every alphabet symbol, so the resulting DFA is complete.
- If the NFA has no initial state, the function returns an empty DFA and an empty subset mapping.

## DFA minimization

The `AutomatonAlgorithms::minimizeDFA()` function applies Moore's partition-refinement algorithm.

- Unreachable states are removed first.
- If a reachable state has a missing transition, a unique non-final sink state is added. Its transitions loop to itself for every alphabet symbol.
- The states are initially partitioned into final and non-final groups.
- Each group is repeatedly split according to the partition reached by every input symbol until no group can be split further.
- Every final partition becomes one state in the minimized DFA. Result names use `M0`, `M1`, and so on.
- `MinimizationResult::stateGroups` maps each new state to its source-state group. When a sink state was needed, its generated name is also included in the corresponding group and exposed through `sinkState`.
- The result is a complete DFA equivalent to the input DFA.

## Full conversion pipeline

The demo in `demonstrateEpsilonNFA()` shows the full sequence:

1. Build an epsilon-NFA.
2. Remove epsilon transitions with `removeEpsilonTransitions()`.
3. Convert the resulting NFA to a DFA with `determinize()`.
4. Minimize the DFA with `minimizeDFA()`.

The integration tests compare the accepted language at all four stages for every input over the example alphabet `{a, b}` up to length 6, including the empty word. A separate case checks that acceptance of the empty word through epsilon transitions is preserved throughout the entire sequence.

## Build and run

1. Open `FiniteAutomaton.sln` in Visual Studio 2022.
2. Select the `Debug | x64` configuration.
3. Set `FiniteAutomaton` as the startup project.
4. Build and run with **Ctrl+F5**.

The demo shows a DFA that accepts binary strings containing an even number of `1` symbols, an NFA that accepts strings ending in `ab`, its determinized DFA, and an epsilon-NFA with an epsilon-cycle.

## Run tests

1. Set `FiniteAutomatonTests` as the startup project.
2. Build and run with **Ctrl+F5**.
3. Check the `Passed` and `Failed` counters. The test executable returns exit code `0` when all tests pass.

The test project compiles the same DFA, NFA, epsilon-NFA, and automaton-algorithm implementation files as the demo and keeps the test code separate from the application entry point.
