#include "FiniteAutomaton.h"

#include <iostream>
#include <string>

int main() {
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

    std::cout << "Automaton structure:\n";
    automaton.print(std::cout);

    std::string input;
    std::cout << "\nEnter a binary string: ";
    std::getline(std::cin, input);

    if (!automaton.processInput(input)) {
        std::cout << "The string cannot be processed by this automaton.\n";
        std::cout << "Last reached state: " << automaton.getCurrentState() << '\n';
        return 0;
    }

    std::cout << "Current state: " << automaton.getCurrentState() << '\n';

    if (automaton.isCurrentStateFinal()) {
        std::cout << "The string is accepted.\n";
    } else {
        std::cout << "The string is rejected.\n";
    }

    return 0;
}
