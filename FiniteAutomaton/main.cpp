#include "AutomatonAlgorithms.h"
#include "EpsilonNFA.h"
#include "FiniteAutomaton.h"
#include "NondeterministicFiniteAutomaton.h"

#include <iostream>
#include <string>

namespace {
void printStateSet(
    const NondeterministicFiniteAutomaton::StateSet& states
) {
    std::cout << "{";
    for (auto it = states.begin(); it != states.end(); ++it) {
        if (it != states.begin()) {
            std::cout << ", ";
        }
        std::cout << *it;
    }
    std::cout << "}";
}

void demonstrateNFA() {
    NondeterministicFiniteAutomaton nfa;

    nfa.addState("q0");
    nfa.addState("q1");
    nfa.addState("q2");

    nfa.addSymbol('a');
    nfa.addSymbol('b');

    nfa.setInitialState("q0");
    nfa.addFinalState("q2");

    nfa.addTransition("q0", 'a', "q0");
    nfa.addTransition("q0", 'a', "q1");
    nfa.addTransition("q0", 'b', "q0");
    nfa.addTransition("q1", 'b', "q2");

    std::cout << "\nNFA: accepts strings ending in \"ab\".\n";
    nfa.print(std::cout);

    std::cout << "Possible states after reading 'a': ";
    printStateSet(nfa.getNextStates({"q0"}, 'a'));
    std::cout << "\n";

    const std::string exampleInput = "aab";
    std::cout << "Example input: " << exampleInput << '\n';
    std::cout << "Result: "
              << (nfa.accepts(exampleInput) ? "accepted" : "rejected")
              << '\n';
    const auto determinization = AutomatonAlgorithms::determinize(nfa);

    std::cout << "\nDFA created from the NFA:\n";
    determinization.dfa.print(std::cout);

    std::cout << "Subset mapping:\n";
    for (const auto& entry : determinization.stateSubsets) {
        std::cout << "  " << entry.first << " = ";
        printStateSet(entry.second);
        std::cout << '\n';
    }

    std::cout << "The converted DFA "
              << (determinization.dfa.accepts(exampleInput) ? "accepts" : "rejects")
              << " the example input.\n";

}

void demonstrateEpsilonNFA() {
    EpsilonNFA automaton;

    automaton.addState("q0");
    automaton.addState("q1");
    automaton.addState("q2");
    automaton.addState("q3");

    automaton.addSymbol('a');

    automaton.setInitialState("q0");
    automaton.addFinalState("q3");

    automaton.addEpsilonTransition("q0", "q1");
    automaton.addEpsilonTransition("q1", "q0");
    automaton.addTransition("q1", 'a', "q2");
    automaton.addEpsilonTransition("q2", "q3");

    std::cout << "\nEpsilon-NFA example:\n";
    automaton.print(std::cout);

    std::cout << "Epsilon-closure of {q0}: ";
    printStateSet(automaton.epsilonClosure({"q0"}));
    std::cout << '\n';

    const std::string exampleInput = "a";
    std::cout << "Example input: " << exampleInput << '\n';
    std::cout << "Result: "
              << (automaton.accepts(exampleInput) ? "accepted" : "rejected")
              << '\n';

    const auto epsilonFreeNfa = automaton.removeEpsilonTransitions();
    std::cout << "\nEquivalent NFA without epsilon transitions:\n";
    epsilonFreeNfa.print(std::cout);
    std::cout << "Result after removal: "
              << (epsilonFreeNfa.accepts(exampleInput) ? "accepted" : "rejected")
              << '\n';

    const auto determinized = AutomatonAlgorithms::determinize(epsilonFreeNfa);
    std::cout << "\nDFA created from the epsilon-free NFA:\n";
    determinized.dfa.print(std::cout);

    const auto minimized = AutomatonAlgorithms::minimizeDFA(determinized.dfa);
    std::cout << "\nMinimal DFA:\n";
    minimized.dfa.print(std::cout);
    std::cout << "Minimal-state groups:\n";
    for (const auto& group : minimized.stateGroups) {
        std::cout << "  " << group.first << " = ";
        printStateSet(group.second);
        std::cout << '\n';
    }

    std::cout << "Pipeline results for '" << exampleInput << "': "
              << (automaton.accepts(exampleInput) ? "epsilon-NFA accepts" : "epsilon-NFA rejects")
              << ", "
              << (epsilonFreeNfa.accepts(exampleInput) ? "NFA accepts" : "NFA rejects")
              << ", "
              << (determinized.dfa.accepts(exampleInput) ? "DFA accepts" : "DFA rejects")
              << ", "
              << (minimized.dfa.accepts(exampleInput) ? "minimal DFA accepts" : "minimal DFA rejects")
              << '\n';
}

}

int main() {
    FiniteAutomaton automaton;

    automaton.addState("evenOnes");
    automaton.addState("oddOnes");
    automaton.addState("unused");

    automaton.addSymbol('0');
    automaton.addSymbol('1');

    automaton.setInitialState("evenOnes");
    automaton.addFinalState("evenOnes");

    automaton.addTransition("evenOnes", '0', "evenOnes");
    automaton.addTransition("evenOnes", '1', "oddOnes");
    automaton.addTransition("oddOnes", '0', "oddOnes");
    automaton.addTransition("oddOnes", '1', "evenOnes");
    automaton.addTransition("unused", '0', "unused");
    automaton.addTransition("unused", '1', "unused");

    std::cout
        << "DFA: accepts binary strings with an even number of '1' symbols.\n\n";
    std::cout << "Automaton structure:\n";
    automaton.print(std::cout);

    std::cout << "\nReachability analysis:\n";
    std::cout << "Reachable states: {";
    const auto reachableStates = automaton.getReachableStates();
    for (auto it = reachableStates.begin(); it != reachableStates.end(); ++it) {
        if (it != reachableStates.begin()) {
            std::cout << ", ";
        }
        std::cout << *it;
    }
    std::cout << "}\n";

    std::cout << "Unreachable states: {";
    const auto unreachableStates = automaton.getUnreachableStates();
    for (auto it = unreachableStates.begin(); it != unreachableStates.end(); ++it) {
        if (it != unreachableStates.begin()) {
            std::cout << ", ";
        }
        std::cout << *it;
    }
    std::cout << "}\n";

    std::string input;
    std::cout
        << "\nEnter a binary string (even number of '1' symbols): ";
    std::getline(std::cin, input);

    FiniteAutomaton::ExecutionTrace trace;
    const bool processed = automaton.processInputWithTrace(input, trace);

    std::cout << "\nExecution trace:\n";
    if (trace.empty()) {
        std::cout << "  <no transitions>\n";
    } else {
        for (const auto& step : trace) {
            std::cout << "  " << step.from << " --" << step.symbol
                      << "--> " << step.to << '\n';
        }
    }

    if (!processed) {
        std::cout << "The string cannot be processed by this automaton.\n";
        std::cout << "Last reached state: "
                  << automaton.getCurrentState() << '\n';
    } else {
        std::cout << "Current state: "
                  << automaton.getCurrentState() << '\n';

        if (automaton.isCurrentStateFinal()) {
            std::cout << "The string is accepted.\n";
        } else {
            std::cout << "The string is rejected.\n";
        }
    }

    const auto minimized = AutomatonAlgorithms::minimizeDFA(automaton);
    std::cout << "\nMinimized DFA:\n";
    minimized.dfa.print(std::cout);
    std::cout << "Minimized-state groups:\n";
    for (const auto& group : minimized.stateGroups) {
        std::cout << "  " << group.first << " = {";
        for (auto it = group.second.begin(); it != group.second.end(); ++it) {
            if (it != group.second.begin()) {
                std::cout << ", ";
            }
            std::cout << *it;
        }
        std::cout << "}\n";
    }

    demonstrateNFA();
    demonstrateEpsilonNFA();
    return 0;
}
