#include "FiniteAutomaton.h"

#include <iostream>
#include <string>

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
        return 0;
    }

    std::cout << "Current state: "
              << automaton.getCurrentState() << '\n';

    if (automaton.isCurrentStateFinal()) {
        std::cout << "The string is accepted.\n";
    } else {
        std::cout << "The string is rejected.\n";
    }

    return 0;
}
