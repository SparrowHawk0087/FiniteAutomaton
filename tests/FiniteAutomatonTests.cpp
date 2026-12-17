#include "FiniteAutomaton.h"

#include <iostream>
#include <string>

namespace {
int testsPassed = 0;
int testsFailed = 0;

void expect(bool condition, const std::string& testName) {
    if (condition) {
        ++testsPassed;
    } else {
        ++testsFailed;
        std::cerr << "FAILED: " << testName << '\n';
    }
}

FiniteAutomaton createEvenOnesAutomaton() {
    FiniteAutomaton automaton;

    automaton.addState("even");
    automaton.addState("odd");
    automaton.addSymbol('0');
    automaton.addSymbol('1');
    automaton.setInitialState("even");
    automaton.addFinalState("even");
    automaton.addTransition("even", '0', "even");
    automaton.addTransition("even", '1', "odd");
    automaton.addTransition("odd", '0', "odd");
    automaton.addTransition("odd", '1', "even");

    return automaton;
}
}

int main() {
    FiniteAutomaton automaton = createEvenOnesAutomaton();

    expect(automaton.accepts(""), "empty string is accepted when the initial state is final");
    expect(automaton.accepts("0"), "string with no ones is accepted");
    expect(automaton.accepts("11"), "string with two ones is accepted");
    expect(automaton.accepts("1010"), "string with two ones is accepted");
    expect(!automaton.accepts("1"), "string with one one is rejected");
    expect(!automaton.accepts("1011"), "string with three ones is rejected");
    expect(!automaton.accepts("10a"), "symbol outside the alphabet is rejected");

    FiniteAutomaton incomplete;
    incomplete.addState("start");
    incomplete.addSymbol('0');
    incomplete.setInitialState("start");
    incomplete.addFinalState("start");
    expect(!incomplete.accepts("0"), "missing transition causes rejection");

    FiniteAutomaton noInitialState;
    noInitialState.addState("start");
    noInitialState.addFinalState("start");
    expect(!noInitialState.accepts(""), "automaton without an initial state rejects input");

    FiniteAutomaton validation;
    expect(!validation.addState(""), "empty state name is rejected");
    expect(validation.addState("q0"), "new state is added");
    expect(!validation.addState("q0"), "duplicate state is rejected");
    expect(validation.addState("q1"), "second state is added");
    expect(validation.addSymbol('0'), "new alphabet symbol is added");
    expect(!validation.addSymbol('0'), "duplicate alphabet symbol is rejected");
    expect(!validation.setInitialState("missing"), "unknown initial state is rejected");
    expect(!validation.addFinalState("missing"), "unknown final state is rejected");
    expect(!validation.addTransition("missing", '0', "q1"), "transition from unknown state is rejected");
    expect(!validation.addTransition("q0", '1', "q1"), "transition with unknown symbol is rejected");
    expect(!validation.addTransition("q0", '0', "missing"), "transition to unknown state is rejected");
    expect(validation.addTransition("q0", '0', "q1"), "valid transition is added");
    expect(!validation.addTransition("q0", '0', "q0"), "second transition for the same state and symbol is rejected");

    std::cout << "Passed: " << testsPassed << '\n';
    std::cout << "Failed: " << testsFailed << '\n';

    return testsFailed == 0 ? 0 : 1;
}
