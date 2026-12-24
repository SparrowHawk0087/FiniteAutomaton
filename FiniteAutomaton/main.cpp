#include "FiniteAutomaton.h"

#include <iostream>
#include <string>

int main() {
    FiniteAutomaton automaton;

    automaton.addState("evenOnes");
    automaton.addState("oddOnes");

    automaton.addSymbol('0');
    automaton.addSymbol('1');

    automaton.setInitialState("evenOnes");
    automaton.addFinalState("evenOnes");

    automaton.addTransition("evenOnes", '0', "evenOnes");
    automaton.addTransition("evenOnes", '1', "oddOnes");
    automaton.addTransition("oddOnes", '0', "oddOnes");
    automaton.addTransition("oddOnes", '1', "evenOnes");

    std::cout
        << "DFA: accepts binary strings with an even number of '1' symbols.\n\n";
    std::cout << "Automaton structure:\n";
    automaton.print(std::cout);

    std::string input;
    std::cout
        << "\nEnter a binary string (even number of '1' symbols): ";
    std::getline(std::cin, input);

    if (!automaton.processInput(input)) {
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
