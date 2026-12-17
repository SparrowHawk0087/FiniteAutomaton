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

    std::string input;
    std::cout << "Enter a binary string: ";
    std::getline(std::cin, input);

    if (automaton.accepts(input)) {
        std::cout << "The string is accepted.\n";
    } else {
        std::cout << "The string is rejected.\n";
    }

    return 0;
}
