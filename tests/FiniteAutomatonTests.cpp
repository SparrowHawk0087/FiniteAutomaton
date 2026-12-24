#include "AutomatonAlgorithms.h"
#include "EpsilonNFA.h"
#include "FiniteAutomaton.h"
#include "NondeterministicFiniteAutomaton.h"

#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <set>
#include <vector>
#include <utility>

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
    static_assert(std::is_abstract_v<AutomatonBase>,
        "AutomatonBase must define an interface for concrete automata");
    static_assert(std::is_base_of_v<AutomatonBase, FiniteAutomaton>,
        "DFA must inherit common automaton functionality");
    static_assert(std::is_base_of_v<AutomatonBase, NondeterministicFiniteAutomaton>,
        "NFA must inherit common automaton functionality");
    static_assert(std::is_base_of_v<NondeterministicFiniteAutomaton, EpsilonNFA>,
        "epsilon-NFA must extend NFA");

    static_assert(
        std::is_const_v<std::remove_reference_t<decltype(
            std::declval<const FiniteAutomaton&>().getTransitions()
        )>>,
        "getTransitions must return a const reference"
    );
    static_assert(std::is_same_v<
        decltype(std::declval<const FiniteAutomaton&>().getStates()),
        const std::set<std::string>&>,
        "getStates must return a const reference"
    );
    static_assert(std::is_same_v<
        decltype(std::declval<const FiniteAutomaton&>().getAlphabet()),
        const std::set<char>&>,
        "getAlphabet must return a const reference"
    );
    static_assert(std::is_same_v<
        decltype(std::declval<const FiniteAutomaton&>().getFinalStates()),
        const std::set<std::string>&>,
        "getFinalStates must return a const reference"
    );
    static_assert(std::is_same_v<
        decltype(std::declval<const FiniteAutomaton&>().getInitialState()),
        const std::string&>,
        "getInitialState must return a const reference"
    );


    static_assert(std::is_same_v<
        decltype(std::declval<const NondeterministicFiniteAutomaton&>().getStates()),
        const std::set<std::string>&>,
        "NFA getStates must return a const reference"
    );
    static_assert(std::is_same_v<
        decltype(std::declval<const NondeterministicFiniteAutomaton&>().getTransitions()),
        const NondeterministicFiniteAutomaton::TransitionTable&>,
        "NFA getTransitions must return a const reference"
    );

    FiniteAutomaton automaton = createEvenOnesAutomaton();
    const AutomatonBase& dfaAsBase = automaton;
    expect(dfaAsBase.accepts("11"),
        "DFA acceptance is available through the base-class interface");

    expect(automaton.accepts(""), "empty string is accepted when the initial state is final");
    expect(automaton.accepts("0"), "string with no ones is accepted");
    expect(automaton.accepts("11"), "string with two ones is accepted");
    expect(automaton.accepts("101"), "string with two ones is accepted");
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

    FiniteAutomaton runner = createEvenOnesAutomaton();
    expect(runner.getCurrentState() == "even", "initial state is current after it is set");
    expect(runner.processSymbol('1'), "one valid transition can be processed");
    expect(runner.getCurrentState() == "odd", "current state changes after a transition");
    expect(runner.processSymbol('0'), "second valid transition can be processed");
    expect(runner.getCurrentState() == "odd", "transition can lead back to the same state");
    expect(runner.reset(), "automaton can be reset");
    expect(runner.getCurrentState() == "even", "reset returns to the initial state");
    expect(runner.processInput("101"), "input with two ones can be processed");
    expect(runner.getCurrentState() == "even", "input 101 ends in the even state");
    expect(runner.isCurrentStateFinal(), "input 101 ends in a final state");
    expect(runner.processInput("1010"), "complete input can be processed");
    expect(runner.getCurrentState() == "even", "processInput leaves the final reached state");
    expect(runner.processInput("100"), "a valid path is processed even when it is not accepting");
    expect(runner.getCurrentState() == "odd", "non-accepting input leaves the correct current state");
    expect(!runner.accepts("100"), "non-accepting input is still rejected by accepts");
    expect(runner.getCurrentState() == "odd", "accepts does not change current state");
    expect(!runner.processInput("10a"), "input with an unknown symbol cannot be fully processed");
    expect(runner.getCurrentState() == "odd", "failed processing keeps the last reached state");

    FiniteAutomaton noInitial;
    noInitial.addState("q0");
    expect(noInitial.getCurrentState().empty(), "current state is empty before an initial state is set");
    expect(!noInitial.reset(), "reset fails if no initial state is set");
    expect(!noInitial.processSymbol('0'), "symbol cannot be processed before an initial state is set");

    std::ostringstream printed;
    runner.print(printed);
    const std::string expectedPrint =
        "States: {even, odd}\n"
        "Alphabet: {0, 1}\n"
        "Initial state: even\n"
        "Final states: {even}\n"
        "Current state: odd\n"
        "Transitions:\n"
        "  (even, 0) -> even\n"
        "  (even, 1) -> odd\n"
        "  (odd, 0) -> odd\n"
        "  (odd, 1) -> even\n";
    expect(printed.str() == expectedPrint, "print outputs the complete automaton structure");

    FiniteAutomaton empty;
    std::ostringstream emptyPrinted;
    empty.print(emptyPrinted);
    expect(emptyPrinted.str().find("<not set>") != std::string::npos, "print handles an automaton without an initial state");
    expect(emptyPrinted.str().find("<none>") != std::string::npos, "print handles an automaton without transitions");

    const auto& transitions = automaton.getTransitions();
    expect(transitions.size() == 4, "getTransitions returns all transitions");
    const auto transition = transitions.find(std::make_pair(std::string("even"), '1'));
    expect(transition != transitions.end(), "getTransitions allows lookup by state and symbol");
    expect(transition != transitions.end() && transition->second == "odd", "getTransitions returns the correct destination state");
    expect(empty.getTransitions().empty(), "getTransitions returns an empty table for an empty automaton");

    expect(automaton.isComplete(), "automaton with every state-symbol transition is complete");

    FiniteAutomaton partial;
    partial.addState("q0");
    partial.addState("q1");
    partial.addSymbol('0');
    partial.addSymbol('1');
    partial.setInitialState("q0");
    partial.addTransition("q0", '0', "q0");
    partial.addTransition("q0", '1', "q1");
    partial.addTransition("q1", '0', "q1");
    expect(!partial.isComplete(), "one missing state-symbol transition makes the automaton incomplete");

    FiniteAutomaton noTransitions;
    noTransitions.addState("q0");
    noTransitions.addSymbol('0');
    expect(!noTransitions.isComplete(), "automaton with no transitions is incomplete when alphabet is non-empty");

    FiniteAutomaton noStates;
    noStates.addSymbol('0');
    expect(!noStates.isComplete(), "automaton without states is incomplete");

    FiniteAutomaton noAlphabet;
    noAlphabet.addState("q0");
    expect(noAlphabet.isComplete(), "no alphabet symbols means there are no required transitions");

    FiniteAutomaton noInitialStateForCompleteness;
    noInitialStateForCompleteness.addState("q0");
    noInitialStateForCompleteness.addSymbol('0');
    noInitialStateForCompleteness.addTransition("q0", '0', "q0");
    expect(noInitialStateForCompleteness.isComplete(), "transition completeness does not depend on the initial state");

    expect(automaton.getStates().size() == 2, "getStates returns all states");
    expect(automaton.getStates().count("even") == 1, "getStates contains the even state");
    expect(automaton.getStates().count("odd") == 1, "getStates contains the odd state");
    expect(automaton.getAlphabet().size() == 2, "getAlphabet returns all symbols");
    expect(automaton.getAlphabet().count('0') == 1, "getAlphabet contains symbol zero");
    expect(automaton.getAlphabet().count('1') == 1, "getAlphabet contains symbol one");
    expect(automaton.getFinalStates().size() == 1, "getFinalStates returns all final states");
    expect(automaton.getFinalStates().count("even") == 1, "getFinalStates contains the even state");
    expect(automaton.getInitialState() == "even", "getInitialState returns the initial state");
    expect(empty.getStates().empty(), "getStates returns an empty set for an empty automaton");
    expect(empty.getAlphabet().empty(), "getAlphabet returns an empty alphabet for an empty automaton");
    expect(empty.getFinalStates().empty(), "getFinalStates returns an empty set for an empty automaton");
    expect(empty.getInitialState().empty(), "getInitialState returns an empty string when no initial state is set");

    FiniteAutomaton stateCheck = createEvenOnesAutomaton();
    expect(stateCheck.isCurrentStateFinal(), "initial state is final");
    expect(stateCheck.processSymbol('1'), "transition to non-final state succeeds");
    expect(!stateCheck.isCurrentStateFinal(), "current odd state is not final");
    expect(stateCheck.getCurrentState() == "odd", "checking finality does not change current state");
    expect(stateCheck.processSymbol('1'), "transition back to final state succeeds");
    expect(stateCheck.isCurrentStateFinal(), "current even state is final");
    expect(stateCheck.processInput("1"), "input ending in non-final state is processed");
    expect(!stateCheck.isCurrentStateFinal(), "processInput leaves current state non-final");
    expect(stateCheck.reset(), "state check automaton can be reset");
    expect(stateCheck.isCurrentStateFinal(), "reset restores a final initial state");

    FiniteAutomaton noInitialForFinality;
    noInitialForFinality.addState("q0");
    noInitialForFinality.addFinalState("q0");
    expect(!noInitialForFinality.isCurrentStateFinal(), "automaton without initial state has no current final state");

    FiniteAutomaton noFinalForFinality;
    noFinalForFinality.addState("q0");
    noFinalForFinality.setInitialState("q0");
    expect(!noFinalForFinality.isCurrentStateFinal(), "current state is not final when no final states exist");

    FiniteAutomaton partialRunner;
    expect(partialRunner.addState("q0"), "partial runner adds its initial state");
    expect(partialRunner.addState("q1"), "partial runner adds its second state");
    expect(partialRunner.addSymbol('0'), "partial runner adds zero to its alphabet");
    expect(partialRunner.addSymbol('1'), "partial runner adds one to its alphabet");
    expect(partialRunner.setInitialState("q0"), "partial runner sets its initial state");
    expect(partialRunner.addFinalState("q1"), "partial runner sets its final state");
    expect(partialRunner.addTransition("q0", '0', "q1"), "partial runner adds its only transition");
    expect(partialRunner.processSymbol('0'), "partial runner follows an existing transition");
    expect(partialRunner.getCurrentState() == "q1", "partial runner reaches the second state");
    expect(!partialRunner.processSymbol('1'), "missing transition for an alphabet symbol is rejected");
    expect(partialRunner.getCurrentState() == "q1", "missing transition does not change the current state");
    expect(!partialRunner.accepts("01"), "accepts rejects an input with a missing transition");
    expect(!partialRunner.processInput("01"), "processInput fails when a required transition is missing");
    expect(partialRunner.getCurrentState() == "q1", "failed processInput leaves the last reached state");
    expect(partialRunner.processInput(""), "empty input can be processed");
    expect(partialRunner.getCurrentState() == "q0", "processing empty input resets to the initial state");
    expect(!partialRunner.isCurrentStateFinal(), "empty input leaves the initial non-final state active");
    expect(partialRunner.setInitialState("q1"), "initial state can be changed to another existing state");
    expect(partialRunner.getCurrentState() == "q1", "changing the initial state also changes the current state");
    expect(partialRunner.isCurrentStateFinal(), "changed initial state can be final");
    expect(partialRunner.reset(), "reset succeeds after changing the initial state");
    expect(partialRunner.getCurrentState() == "q1", "reset uses the updated initial state");


    FiniteAutomaton traceRunner = createEvenOnesAutomaton();
    FiniteAutomaton::ExecutionTrace trace;

    expect(traceRunner.processInputWithTrace("101", trace),
        "trace runner processes a valid input");
    expect(trace.size() == 3, "trace contains one step for each processed symbol");
    expect(trace.size() == 3 &&
        trace[0].from == "even" && trace[0].symbol == '1' && trace[0].to == "odd",
        "first trace step records the transition even --1--> odd");
    expect(trace.size() == 3 &&
        trace[1].from == "odd" && trace[1].symbol == '0' && trace[1].to == "odd",
        "second trace step records the transition odd --0--> odd");
    expect(trace.size() == 3 &&
        trace[2].from == "odd" && trace[2].symbol == '1' && trace[2].to == "even",
        "third trace step records the transition odd --1--> even");
    expect(traceRunner.getCurrentState() == "even",
        "traced processing leaves the automaton in the final reached state");

    expect(traceRunner.processInputWithTrace("", trace),
        "empty input can be processed with a trace");
    expect(trace.empty(), "empty input produces an empty trace");
    expect(traceRunner.getCurrentState() == "even",
        "traced processing of empty input leaves the initial state current");

    expect(!traceRunner.processInputWithTrace("10a", trace),
        "traced processing stops at a symbol outside the alphabet");
    expect(trace.size() == 2,
        "failed trace contains only transitions completed before the invalid symbol");
    expect(traceRunner.getCurrentState() == "odd",
        "failed traced processing preserves the last reached state");

    FiniteAutomaton noInitialTrace;
    noInitialTrace.addState("q0");
    trace.push_back({"old", 'x', "entry"});
    expect(!noInitialTrace.processInputWithTrace("0", trace),
        "traced processing fails when no initial state is set");
    expect(trace.empty(), "trace is cleared when processing cannot start");

    FiniteAutomaton reachability;
    reachability.addState("q0");
    reachability.addState("q1");
    reachability.addState("q2");
    reachability.addState("q3");
    reachability.addSymbol('0');
    reachability.addSymbol('1');
    reachability.setInitialState("q0");
    reachability.addTransition("q0", '0', "q1");
    reachability.addTransition("q0", '1', "q2");
    reachability.addTransition("q1", '0', "q0");
    reachability.addTransition("q2", '1', "q2");

    const std::set<std::string> expectedReachable = {"q0", "q1", "q2"};
    const std::set<std::string> expectedUnreachable = {"q3"};
    expect(reachability.getReachableStates() == expectedReachable,
        "reachability analysis finds states connected to the initial state");
    expect(reachability.getUnreachableStates() == expectedUnreachable,
        "reachability analysis identifies isolated states");

    FiniteAutomaton noInitialReachability;
    noInitialReachability.addState("q0");
    noInitialReachability.addState("q1");
    expect(noInitialReachability.getReachableStates().empty(),
        "no states are reported reachable when the initial state is not set");
    const std::set<std::string> allStatesWithoutInitial = {"q0", "q1"};
    expect(noInitialReachability.getUnreachableStates() == allStatesWithoutInitial,
        "all states are unreachable when the initial state is not set");

    expect(empty.getReachableStates().empty(),
        "empty automaton has no reachable states");
    expect(empty.getUnreachableStates().empty(),
        "empty automaton has no unreachable states");

    FiniteAutomaton changingCompleteness;
    expect(changingCompleteness.addState("s"), "completeness test adds its first state");
    expect(changingCompleteness.addSymbol('0'), "completeness test adds its first symbol");
    expect(changingCompleteness.setInitialState("s"), "completeness test sets its initial state");
    expect(changingCompleteness.addTransition("s", '0', "s"), "completeness test adds its first transition");
    expect(changingCompleteness.isComplete(), "single-state automaton with one transition is complete");
    expect(changingCompleteness.addSymbol('1'), "adding a new alphabet symbol succeeds");
    expect(!changingCompleteness.isComplete(), "adding an alphabet symbol can make an automaton incomplete");
    expect(changingCompleteness.addTransition("s", '1', "s"), "transition for the new symbol can be added");
    expect(changingCompleteness.isComplete(), "adding the missing transition restores completeness");
    expect(changingCompleteness.addState("t"), "adding a new state succeeds");
    expect(!changingCompleteness.isComplete(), "adding a state without its transitions makes the automaton incomplete");


    NondeterministicFiniteAutomaton nfa;
    expect(!nfa.addState(""), "NFA rejects an empty state name");
    expect(nfa.addState("q0"), "NFA adds q0");
    expect(nfa.addState("q1"), "NFA adds q1");
    expect(nfa.addState("q2"), "NFA adds q2");
    expect(!nfa.addState("q0"), "NFA rejects a duplicate state");
    expect(nfa.addSymbol('a'), "NFA adds symbol a");
    expect(nfa.addSymbol('b'), "NFA adds symbol b");
    expect(!nfa.addSymbol('a'), "NFA rejects a duplicate alphabet symbol");
    expect(!nfa.setInitialState("missing"), "NFA rejects an unknown initial state");
    expect(nfa.setInitialState("q0"), "NFA sets its initial state");
    expect(nfa.hasInitialState(), "NFA reports that its initial state is set");
    expect(!nfa.addFinalState("missing"), "NFA rejects an unknown final state");
    expect(nfa.addFinalState("q2"), "NFA adds a final state");
    expect(!nfa.addFinalState("q2"), "NFA rejects a duplicate final state");

    expect(!nfa.addTransition("missing", 'a', "q1"),
        "NFA rejects a transition from an unknown state");
    expect(!nfa.addTransition("q0", 'x', "q1"),
        "NFA rejects a transition with a symbol outside the alphabet");
    expect(!nfa.addTransition("q0", 'a', "missing"),
        "NFA rejects a transition to an unknown state");
    expect(nfa.addTransition("q0", 'a', "q0"),
        "NFA adds the first transition for a state and symbol");
    expect(nfa.addTransition("q0", 'a', "q1"),
        "NFA allows a second destination for the same state and symbol");
    expect(!nfa.addTransition("q0", 'a', "q1"),
        "NFA rejects an identical duplicate transition");
    expect(nfa.addTransition("q0", 'b', "q0"), "NFA adds a loop transition");
    expect(nfa.addTransition("q1", 'b', "q2"), "NFA adds a branch to a final state");

    const NondeterministicFiniteAutomaton::StateSet startStates = {"q0"};
    const NondeterministicFiniteAutomaton::StateSet afterA = {"q0", "q1"};
    const NondeterministicFiniteAutomaton::StateSet afterB = {"q0", "q2"};
    expect(nfa.getNextStates(startStates, 'a') == afterA,
        "NFA returns multiple next states for one symbol");
    expect(nfa.getNextStates(afterA, 'b') == afterB,
        "NFA unites next states from all active states");
    expect(nfa.getNextStates(startStates, 'x').empty(),
        "NFA returns no next states for an unknown symbol");
    expect(nfa.getNextStates({"q1"}, 'a').empty(),
        "NFA returns an empty set when no transition exists");

    const AutomatonBase& nfaAsBase = nfa;
    expect(nfaAsBase.accepts("ab"),
        "NFA acceptance is available through the base-class interface");
    expect(nfa.accepts("ab"), "NFA accepts ab through one successful branch");
    expect(nfa.accepts("aab"), "NFA accepts aab");
    expect(nfa.accepts("bab"), "NFA accepts bab");
    expect(!nfa.accepts(""), "NFA rejects empty input when its initial state is non-final");
    expect(!nfa.accepts("a"), "NFA rejects a");
    expect(!nfa.accepts("ba"), "NFA rejects ba");
    expect(!nfa.accepts("aba"), "NFA rejects a string that does not end in ab");
    expect(!nfa.accepts("abb"), "NFA rejects a string with a symbol after ab");
    expect(!nfa.accepts("abx"), "NFA rejects a symbol outside its alphabet");

    NondeterministicFiniteAutomaton emptyInputAccepted;
    emptyInputAccepted.addState("start");
    emptyInputAccepted.setInitialState("start");
    emptyInputAccepted.addFinalState("start");
    expect(emptyInputAccepted.accepts(""),
        "NFA accepts empty input when its initial state is final");

    NondeterministicFiniteAutomaton nfaWithoutInitial;
    nfaWithoutInitial.addState("q0");
    nfaWithoutInitial.addFinalState("q0");
    expect(!nfaWithoutInitial.accepts(""),
        "NFA rejects input when no initial state is set");
    expect(!nfaWithoutInitial.hasInitialState(),
        "NFA reports a missing initial state");

    std::ostringstream nfaPrinted;
    nfa.print(nfaPrinted);
    expect(nfaPrinted.str().find("(q0, a) -> {q0, q1}") != std::string::npos,
        "NFA print shows a set of destinations");
    expect(nfa.getStates().size() == 3, "NFA state getter returns all states");
    expect(nfa.getAlphabet().size() == 2, "NFA alphabet getter returns all symbols");
    expect(nfa.getFinalStates().count("q2") == 1,
        "NFA final-state getter returns q2");
    expect(nfa.getInitialState() == "q0",
        "NFA initial-state getter returns q0");
    expect(nfa.getTransitions().at({"q0", 'a'}) == afterA,
        "NFA transition getter returns all destinations");


    const auto determinization = AutomatonAlgorithms::determinize(nfa);
    const FiniteAutomaton& convertedDfa = determinization.dfa;

    expect(convertedDfa.getStates().size() == 3,
        "subset construction creates the three reachable subsets for the sample NFA");
    expect(convertedDfa.getInitialState() == "D0",
        "determinized DFA uses D0 as its initial state");
    expect(determinization.stateSubsets.at("D0") ==
            NondeterministicFiniteAutomaton::StateSet({"q0"}),
        "D0 represents the initial NFA state");
    expect(determinization.stateSubsets.at("D1") ==
            NondeterministicFiniteAutomaton::StateSet({"q0", "q1"}),
        "D1 represents both destinations after reading a");
    expect(determinization.stateSubsets.at("D2") ==
            NondeterministicFiniteAutomaton::StateSet({"q0", "q2"}),
        "D2 represents the union of destinations after reading ab");
    expect(convertedDfa.getFinalStates() == std::set<std::string>({"D2"}),
        "a DFA subset is final when it contains at least one NFA final state");
    expect(convertedDfa.isComplete(),
        "subset construction creates a complete DFA for the sample NFA");
    expect(convertedDfa.getTransitions().size() == 6,
        "subset construction creates one transition per subset and alphabet symbol");
    expect(convertedDfa.accepts("ab"),
        "determinized DFA accepts an input accepted by the NFA");
    expect(convertedDfa.accepts("aab"),
        "determinized DFA accepts another input accepted by the NFA");
    expect(!convertedDfa.accepts("aba"),
        "determinized DFA rejects an input rejected by the NFA");

    auto compareShortInputs = [&](auto&& self,
                                  const std::string& prefix,
                                  int remaining) -> void {
        expect(nfa.accepts(prefix) == convertedDfa.accepts(prefix),
            "NFA and converted DFA agree on a generated input");
        if (remaining == 0) {
            return;
        }

        self(self, prefix + 'a', remaining - 1);
        self(self, prefix + 'b', remaining - 1);
    };
    compareShortInputs(compareShortInputs, "", 6);

    NondeterministicFiniteAutomaton sinkNfa;
    sinkNfa.addState("s0");
    sinkNfa.addState("s1");
    sinkNfa.addSymbol('0');
    sinkNfa.addSymbol('1');
    sinkNfa.setInitialState("s0");
    sinkNfa.addFinalState("s1");
    sinkNfa.addTransition("s0", '0', "s1");
    sinkNfa.addTransition("s1", '0', "s1");

    const auto sinkResult = AutomatonAlgorithms::determinize(sinkNfa);
    expect(sinkResult.dfa.isComplete(),
        "determinization creates a complete DFA when the NFA has missing transitions");

    std::string emptySubsetState;
    for (const auto& entry : sinkResult.stateSubsets) {
        if (entry.second.empty()) {
            emptySubsetState = entry.first;
            break;
        }
    }
    expect(!emptySubsetState.empty(),
        "determinization creates a state for the empty subset");
    if (!emptySubsetState.empty()) {
        const auto& dfaTransitions = sinkResult.dfa.getTransitions();
        expect(dfaTransitions.at({emptySubsetState, '0'}) == emptySubsetState,
            "empty-subset state loops to itself on zero");
        expect(dfaTransitions.at({emptySubsetState, '1'}) == emptySubsetState,
            "empty-subset state loops to itself on one");
        expect(!sinkResult.dfa.getFinalStates().count(emptySubsetState),
            "empty-subset state is not final");
    }

    NondeterministicFiniteAutomaton noInitialForDeterminization;
    noInitialForDeterminization.addState("q0");
    const auto noInitialResult =
        AutomatonAlgorithms::determinize(noInitialForDeterminization);
    expect(noInitialResult.dfa.getStates().empty(),
        "determinization returns an empty DFA when the NFA has no initial state");
    expect(noInitialResult.stateSubsets.empty(),
        "determinization has no subset mapping when the NFA has no initial state");

    NondeterministicFiniteAutomaton emptyAlphabetNfa;
    emptyAlphabetNfa.addState("only");
    emptyAlphabetNfa.setInitialState("only");
    emptyAlphabetNfa.addFinalState("only");
    const auto emptyAlphabetResult =
        AutomatonAlgorithms::determinize(emptyAlphabetNfa);
    expect(emptyAlphabetResult.dfa.getStates().size() == 1,
        "determinization keeps the initial subset when the alphabet is empty");
    expect(emptyAlphabetResult.dfa.isComplete(),
        "DFA with an empty alphabet is complete");
    expect(emptyAlphabetResult.dfa.accepts(""),
        "determinized DFA accepts empty input when the initial NFA state is final");


    EpsilonNFA epsilonNfa;
    expect(epsilonNfa.addState("q0"), "epsilon-NFA adds q0");
    expect(epsilonNfa.addState("q1"), "epsilon-NFA adds q1");
    expect(epsilonNfa.addState("q2"), "epsilon-NFA adds q2");
    expect(epsilonNfa.addState("q3"), "epsilon-NFA adds q3");
    expect(epsilonNfa.addState("q4"), "epsilon-NFA adds q4");
    expect(epsilonNfa.addSymbol('a'), "epsilon-NFA adds symbol a");
    expect(epsilonNfa.addSymbol('b'), "epsilon-NFA adds symbol b");
    expect(epsilonNfa.setInitialState("q0"), "epsilon-NFA sets its initial state");
    expect(epsilonNfa.addFinalState("q4"), "epsilon-NFA adds a final state");

    expect(!epsilonNfa.addEpsilonTransition("missing", "q1"),
        "epsilon-NFA rejects an epsilon transition from an unknown state");
    expect(!epsilonNfa.addEpsilonTransition("q0", "missing"),
        "epsilon-NFA rejects an epsilon transition to an unknown state");
    expect(epsilonNfa.addEpsilonTransition("q0", "q1"),
        "epsilon-NFA adds an epsilon transition");
    expect(!epsilonNfa.addEpsilonTransition("q0", "q1"),
        "epsilon-NFA rejects an identical epsilon transition");
    expect(epsilonNfa.addEpsilonTransition("q1", "q0"),
        "epsilon-NFA allows epsilon cycles");
    expect(epsilonNfa.addTransition("q1", 'a', "q2"),
        "epsilon-NFA adds an ordinary transition");
    expect(epsilonNfa.addEpsilonTransition("q2", "q3"),
        "epsilon-NFA adds another epsilon transition");
    expect(epsilonNfa.addEpsilonTransition("q3", "q2"),
        "epsilon-NFA allows a second epsilon cycle");
    expect(epsilonNfa.addEpsilonTransition("q3", "q4"),
        "epsilon-NFA adds an epsilon path to a final state");

    const EpsilonNFA::StateSet closureQ0 = {"q0", "q1"};
    const EpsilonNFA::StateSet closureQ2 = {"q2", "q3", "q4"};
    const EpsilonNFA::StateSet closureCombined = {
        "q0", "q1", "q2", "q3", "q4"
    };
    expect(epsilonNfa.epsilonClosure({"q0"}) == closureQ0,
        "epsilon-closure includes the starting state and follows the cycle");
    expect(epsilonNfa.epsilonClosure({"q2"}) == closureQ2,
        "epsilon-closure follows a chain and a cycle to the final state");
    expect(epsilonNfa.epsilonClosure({"q0", "q3"}) == closureCombined,
        "epsilon-closure unites closures of multiple states");
    expect(epsilonNfa.epsilonClosure({}).empty(),
        "epsilon-closure of an empty set is empty");
    expect(epsilonNfa.epsilonClosure({"missing"}).empty(),
        "epsilon-closure ignores states outside the automaton");

    expect(epsilonNfa.accepts("a"),
        "epsilon-NFA accepts a by using epsilon transitions before and after the symbol");
    expect(!epsilonNfa.accepts(""),
        "epsilon-NFA rejects empty input when no final state is in the initial closure");
    expect(!epsilonNfa.accepts("b"),
        "epsilon-NFA rejects a symbol without an available transition");
    expect(!epsilonNfa.accepts("ab"),
        "epsilon-NFA rejects when no transition is available after the input prefix");
    expect(!epsilonNfa.accepts("x"),
        "epsilon-NFA rejects a symbol outside the alphabet");

    const NondeterministicFiniteAutomaton& epsilonAsNfa = epsilonNfa;
    expect(epsilonAsNfa.accepts("a"),
        "epsilon-NFA acceptance is correctly dispatched through an NFA reference");

    const AutomatonBase& epsilonAsAutomaton = epsilonNfa;
    expect(epsilonAsAutomaton.accepts("a"),
        "epsilon-NFA acceptance is dispatched through the common base interface");

    const auto directEpsilonDeterminization =
        AutomatonAlgorithms::determinize(epsilonNfa);
    expect(directEpsilonDeterminization.dfa.accepts("a"),
        "direct epsilon-NFA determinization preserves an accepted word");
    expect(!directEpsilonDeterminization.dfa.accepts(""),
        "direct epsilon-NFA determinization preserves rejection of the empty word");
    expect(directEpsilonDeterminization.dfa.isComplete(),
        "direct epsilon-NFA determinization creates a complete DFA");

    std::ostringstream epsilonBasePrinted;
    epsilonAsAutomaton.print(epsilonBasePrinted);
    expect(epsilonBasePrinted.str().find("Epsilon transitions:") != std::string::npos,
        "epsilon-NFA printing is dispatched through the common base interface");

    expect(epsilonNfa.getEpsilonTransitions().at("q0") ==
            EpsilonNFA::StateSet({"q1"}),
        "epsilon transition getter returns destinations");
    std::ostringstream epsilonPrinted;
    epsilonNfa.print(epsilonPrinted);
    expect(epsilonPrinted.str().find("Epsilon transitions:") != std::string::npos,
        "epsilon-NFA print includes an epsilon-transition section");
    expect(epsilonPrinted.str().find("q0 -> {q1}") != std::string::npos,
        "epsilon-NFA print shows epsilon transitions");

    EpsilonNFA emptyEpsilonNfa;
    emptyEpsilonNfa.addState("start");
    emptyEpsilonNfa.setInitialState("start");
    emptyEpsilonNfa.addFinalState("start");
    expect(emptyEpsilonNfa.accepts(""),
        "epsilon-NFA accepts empty input when the initial state is final");

    EpsilonNFA epsilonOnlyAcceptance;
    epsilonOnlyAcceptance.addState("start");
    epsilonOnlyAcceptance.addState("finish");
    epsilonOnlyAcceptance.setInitialState("start");
    epsilonOnlyAcceptance.addFinalState("finish");
    epsilonOnlyAcceptance.addEpsilonTransition("start", "finish");
    expect(epsilonOnlyAcceptance.accepts(""),
        "epsilon-NFA accepts empty input when a final state is epsilon-reachable");

    EpsilonNFA noInitialEpsilonNfa;
    noInitialEpsilonNfa.addState("q0");
    noInitialEpsilonNfa.addFinalState("q0");
    expect(!noInitialEpsilonNfa.accepts(""),
        "epsilon-NFA rejects input when no initial state is set");

    NondeterministicFiniteAutomaton plainNfa;
    plainNfa.addState("q0");
    plainNfa.addState("q1");
    plainNfa.addSymbol('a');
    plainNfa.setInitialState("q0");
    plainNfa.addFinalState("q1");
    plainNfa.addTransition("q0", 'a', "q1");
    EpsilonNFA withoutEpsilonTransitions;
    withoutEpsilonTransitions.addState("q0");
    withoutEpsilonTransitions.addState("q1");
    withoutEpsilonTransitions.addSymbol('a');
    withoutEpsilonTransitions.setInitialState("q0");
    withoutEpsilonTransitions.addFinalState("q1");
    withoutEpsilonTransitions.addTransition("q0", 'a', "q1");
    expect(withoutEpsilonTransitions.accepts("a") == plainNfa.accepts("a"),
        "epsilon-NFA without epsilon transitions behaves like an ordinary NFA");


    const NondeterministicFiniteAutomaton epsilonFreeNfa =
        epsilonNfa.removeEpsilonTransitions();

    const std::set<std::string> expectedEpsilonFreeFinals = {
        "q2", "q3", "q4"
    };
    expect(epsilonFreeNfa.getStates() == epsilonNfa.getStates(),
        "epsilon removal preserves the state set");
    expect(epsilonFreeNfa.getAlphabet() == epsilonNfa.getAlphabet(),
        "epsilon removal preserves the alphabet");
    expect(epsilonFreeNfa.getInitialState() == epsilonNfa.getInitialState(),
        "epsilon removal preserves the initial state");
    expect(epsilonFreeNfa.getFinalStates() == expectedEpsilonFreeFinals,
        "epsilon removal recalculates final states using epsilon-closures");
    expect(epsilonFreeNfa.getTransitions().at({"q0", 'a'}) ==
            NondeterministicFiniteAutomaton::StateSet({"q2", "q3", "q4"}),
        "epsilon removal includes destinations reached before and after the symbol");
    expect(epsilonFreeNfa.getTransitions().at({"q1", 'a'}) ==
            NondeterministicFiniteAutomaton::StateSet({"q2", "q3", "q4"}),
        "epsilon removal computes transitions for every original state");
    expect(epsilonFreeNfa.getTransitions().count({"q2", 'a'}) == 0,
        "epsilon removal leaves a transition absent when no destination is reachable");

    auto compareEpsilonFreeInputs = [&](auto&& self,
                                        const std::string& prefix,
                                        int remaining) -> void {
        expect(epsilonNfa.accepts(prefix) == epsilonFreeNfa.accepts(prefix),
            "epsilon-NFA and converted NFA agree on a generated input");
        if (remaining == 0) {
            return;
        }

        self(self, prefix + 'a', remaining - 1);
        self(self, prefix + 'b', remaining - 1);
    };
    compareEpsilonFreeInputs(compareEpsilonFreeInputs, "", 6);

    const NondeterministicFiniteAutomaton convertedEpsilonOnlyAcceptance =
        epsilonOnlyAcceptance.removeEpsilonTransitions();
    expect(convertedEpsilonOnlyAcceptance.getFinalStates().count("start") != 0,
        "epsilon removal marks a state final when a final state is epsilon-reachable");
    expect(convertedEpsilonOnlyAcceptance.accepts(""),
        "epsilon removal preserves acceptance of the empty string");

    const auto directEpsilonOnlyDeterminization =
        AutomatonAlgorithms::determinize(epsilonOnlyAcceptance);
    expect(directEpsilonOnlyDeterminization.dfa.accepts(""),
        "direct determinization preserves empty-word acceptance through epsilon transitions");

    const NondeterministicFiniteAutomaton convertedWithoutEpsilon =
        withoutEpsilonTransitions.removeEpsilonTransitions();
    expect(convertedWithoutEpsilon.accepts("a") ==
            withoutEpsilonTransitions.accepts("a"),
        "epsilon removal preserves an automaton that has no epsilon transitions");

    const NondeterministicFiniteAutomaton convertedNoInitial =
        noInitialEpsilonNfa.removeEpsilonTransitions();
    expect(convertedNoInitial.getStates() == noInitialEpsilonNfa.getStates(),
        "epsilon removal preserves states when no initial state is set");
    expect(!convertedNoInitial.hasInitialState(),
        "epsilon removal leaves the initial state unset when it was absent");
    expect(!convertedNoInitial.accepts(""),
        "converted automaton without an initial state rejects the empty string");


    FiniteAutomaton equivalentStatesDfa;
    equivalentStatesDfa.addState("start");
    equivalentStatesDfa.addState("left");
    equivalentStatesDfa.addState("right");
    equivalentStatesDfa.addState("finish");
    equivalentStatesDfa.addState("unreachable");
    equivalentStatesDfa.addSymbol('0');
    equivalentStatesDfa.addSymbol('1');
    equivalentStatesDfa.setInitialState("start");
    equivalentStatesDfa.addFinalState("finish");
    equivalentStatesDfa.addTransition("start", '0', "left");
    equivalentStatesDfa.addTransition("start", '1', "right");
    equivalentStatesDfa.addTransition("left", '0', "finish");
    equivalentStatesDfa.addTransition("left", '1', "left");
    equivalentStatesDfa.addTransition("right", '0', "finish");
    equivalentStatesDfa.addTransition("right", '1', "right");
    equivalentStatesDfa.addTransition("finish", '0', "finish");
    equivalentStatesDfa.addTransition("finish", '1', "finish");
    equivalentStatesDfa.addTransition("unreachable", '0', "unreachable");
    equivalentStatesDfa.addTransition("unreachable", '1', "unreachable");

    const auto minimizedResult =
        AutomatonAlgorithms::minimizeDFA(equivalentStatesDfa);
    const FiniteAutomaton& minimizedDfa = minimizedResult.dfa;

    expect(minimizedDfa.getStates().size() == 3,
        "minimization merges equivalent states and removes unreachable states");
    expect(minimizedDfa.isComplete(),
        "minimization keeps a complete input DFA complete");
    expect(minimizedDfa.getUnreachableStates().empty(),
        "minimized DFA contains no unreachable states");
    expect(minimizedResult.stateGroups.size() == 3,
        "minimization returns a group mapping for every result state");

    bool leftAndRightMerged = false;
    for (const auto& group : minimizedResult.stateGroups) {
        if (group.second.count("left") != 0 &&
            group.second.count("right") != 0) {
            leftAndRightMerged = true;
        }
    }
    expect(leftAndRightMerged,
        "minimization merges left and right states with equivalent future behavior");
    expect(minimizedResult.stateGroups.begin()->first == "M0",
        "minimized states receive stable M identifiers");

    auto distinguishesStates = [&](auto&& self,
                                   const std::string& first,
                                   const std::string& second,
                                   int remaining) -> bool {
        const bool firstFinal =
            minimizedDfa.getFinalStates().count(first) != 0;
        const bool secondFinal =
            minimizedDfa.getFinalStates().count(second) != 0;

        if (firstFinal != secondFinal) {
            return true;
        }
        if (remaining == 0) {
            return false;
        }

        for (char symbol : minimizedDfa.getAlphabet()) {
            const auto firstTransition =
                minimizedDfa.getTransitions().find({first, symbol});
            const auto secondTransition =
                minimizedDfa.getTransitions().find({second, symbol});

            if (firstTransition == minimizedDfa.getTransitions().end() ||
                secondTransition == minimizedDfa.getTransitions().end()) {
                return false;
            }

            if (self(self, firstTransition->second,
                     secondTransition->second, remaining - 1)) {
                return true;
            }
        }

        return false;
    };

    bool everyPairIsDistinguishable = true;
    const auto& minimizedStates = minimizedDfa.getStates();
    for (auto first = minimizedStates.begin();
         first != minimizedStates.end();
         ++first) {
        auto second = first;
        ++second;

        for (; second != minimizedStates.end(); ++second) {
            if (!distinguishesStates(
                    distinguishesStates, *first, *second,
                    static_cast<int>(minimizedStates.size() *
                                     minimizedStates.size()))) {
                everyPairIsDistinguishable = false;
            }
        }
    }
    expect(everyPairIsDistinguishable,
        "every pair of distinct minimized states has a distinguishing input");

    auto compareMinimizedInputs = [&](auto&& self,
                                      const std::string& prefix,
                                      int remaining) -> void {
        expect(equivalentStatesDfa.accepts(prefix) == minimizedDfa.accepts(prefix),
            "original and minimized DFA agree on a generated input");
        if (remaining == 0) {
            return;
        }

        self(self, prefix + '0', remaining - 1);
        self(self, prefix + '1', remaining - 1);
    };
    compareMinimizedInputs(compareMinimizedInputs, "", 6);

    FiniteAutomaton partialDfa;
    partialDfa.addState("q0");
    partialDfa.addState("q1");
    partialDfa.addSymbol('0');
    partialDfa.addSymbol('1');
    partialDfa.setInitialState("q0");
    partialDfa.addFinalState("q1");
    partialDfa.addTransition("q0", '0', "q1");
    partialDfa.addTransition("q1", '0', "q1");

    const auto minimizedPartial = AutomatonAlgorithms::minimizeDFA(partialDfa);
    expect(!minimizedPartial.sinkState.empty(),
        "minimization reports the sink state added for an incomplete DFA");
    expect(minimizedPartial.dfa.isComplete(),
        "minimization completes an incomplete DFA");
    expect(minimizedPartial.dfa.getStates().size() == 3,
        "minimization keeps distinguishable initial, final, and sink states");
    expect(minimizedPartial.stateGroups.count(
            minimizedPartial.dfa.getInitialState()) == 1,
        "minimization includes a group for the initial state");

    auto comparePartialInputs = [&](auto&& self,
                                    const std::string& prefix,
                                    int remaining) -> void {
        expect(partialDfa.accepts(prefix) == minimizedPartial.dfa.accepts(prefix),
            "partial and minimized complete DFA agree on a generated input");
        if (remaining == 0) {
            return;
        }

        self(self, prefix + '0', remaining - 1);
        self(self, prefix + '1', remaining - 1);
    };
    comparePartialInputs(comparePartialInputs, "", 6);

    FiniteAutomaton noInitialDfa;
    noInitialDfa.addState("q0");
    const auto minimizedNoInitial =
        AutomatonAlgorithms::minimizeDFA(noInitialDfa);
    expect(minimizedNoInitial.dfa.getStates().empty(),
        "minimization returns an empty DFA when no initial state is set");
    expect(minimizedNoInitial.stateGroups.empty(),
        "minimization returns no state groups when no initial state is set");

    FiniteAutomaton emptyAlphabetDfa;
    emptyAlphabetDfa.addState("only");
    emptyAlphabetDfa.setInitialState("only");
    emptyAlphabetDfa.addFinalState("only");
    emptyAlphabetDfa.addState("unreachable");
    const auto minimizedEmptyAlphabet =
        AutomatonAlgorithms::minimizeDFA(emptyAlphabetDfa);
    expect(minimizedEmptyAlphabet.dfa.getStates().size() == 1,
        "minimization handles an empty alphabet and removes unreachable states");
    expect(minimizedEmptyAlphabet.dfa.accepts(""),
        "minimization preserves empty-input acceptance with an empty alphabet");

    FiniteAutomaton collisionDfa;
    collisionDfa.addState("__sink");
    collisionDfa.addState("initial");
    collisionDfa.addSymbol('a');
    collisionDfa.setInitialState("initial");
    const auto collisionResult =
        AutomatonAlgorithms::minimizeDFA(collisionDfa);
    expect(collisionResult.sinkState == "__sink1",
        "minimization avoids collisions when naming the generated sink state");


    const auto pipelineNfa = epsilonNfa.removeEpsilonTransitions();
    const auto pipelineDeterminization =
        AutomatonAlgorithms::determinize(pipelineNfa);
    const auto pipelineMinimization =
        AutomatonAlgorithms::minimizeDFA(pipelineDeterminization.dfa);

    expect(pipelineNfa.accepts("a") == epsilonNfa.accepts("a"),
        "full pipeline: epsilon removal preserves an accepted word");
    expect(pipelineDeterminization.dfa.accepts("a") == epsilonNfa.accepts("a"),
        "full pipeline: determinization preserves an accepted word");
    expect(pipelineMinimization.dfa.accepts("a") == epsilonNfa.accepts("a"),
        "full pipeline: minimization preserves an accepted word");
    expect(!pipelineMinimization.dfa.accepts(""),
        "full pipeline: rejects the empty word when it is not in the original language");
    expect(pipelineMinimization.dfa.getStates().size() == 3,
        "full pipeline: produces the expected three-state minimal DFA");
    expect(pipelineDeterminization.dfa.isComplete(),
        "full pipeline: determinization produces a complete DFA");
    expect(pipelineMinimization.dfa.isComplete(),
        "full pipeline: minimization keeps the resulting DFA complete");
    expect(pipelineMinimization.dfa.getUnreachableStates().empty(),
        "full pipeline: the final DFA has no unreachable states");

    auto compareFullPipeline = [&](auto&& self,
                                   const std::string& prefix,
                                   int remaining) -> void {
        const bool originalResult = epsilonNfa.accepts(prefix);
        expect(
            pipelineNfa.accepts(prefix) == originalResult &&
            pipelineDeterminization.dfa.accepts(prefix) == originalResult &&
            pipelineMinimization.dfa.accepts(prefix) == originalResult,
            "full pipeline: all four automata agree on a generated input"
        );

        if (remaining == 0) {
            return;
        }

        self(self, prefix + 'a', remaining - 1);
        self(self, prefix + 'b', remaining - 1);
    };
    compareFullPipeline(compareFullPipeline, "", 6);

    const auto emptyWordPipelineNfa =
        epsilonOnlyAcceptance.removeEpsilonTransitions();
    const auto emptyWordPipelineDfa =
        AutomatonAlgorithms::determinize(emptyWordPipelineNfa);
    const auto emptyWordPipelineMinimized =
        AutomatonAlgorithms::minimizeDFA(emptyWordPipelineDfa.dfa);
    expect(epsilonOnlyAcceptance.accepts(""),
        "full pipeline edge case: source epsilon-NFA accepts the empty word");
    expect(emptyWordPipelineNfa.accepts(""),
        "full pipeline edge case: epsilon-free NFA accepts the empty word");
    expect(emptyWordPipelineDfa.dfa.accepts(""),
        "full pipeline edge case: determinized DFA accepts the empty word");
    expect(emptyWordPipelineMinimized.dfa.accepts(""),
        "full pipeline edge case: minimized DFA accepts the empty word");

    std::cout << "Passed: " << testsPassed << '\n';
    std::cout << "Failed: " << testsFailed << '\n';

    return testsFailed == 0 ? 0 : 1;
}
