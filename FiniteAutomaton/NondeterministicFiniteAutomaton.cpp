#include "NondeterministicFiniteAutomaton.h"

#include <ostream>

#include "NondeterministicFiniteAutomaton.h"

#include <ostream>

bool NondeterministicFiniteAutomaton::addTransition(
    const std::string& from,
    char symbol,
    const std::string& to
) {
    if (states_.count(from) == 0 || states_.count(to) == 0) {
        return false;
    }

    if (alphabet_.count(symbol) == 0) {
        return false;
    }

    return transitions_[{from, symbol}].insert(to).second;
}

NondeterministicFiniteAutomaton::StateSet
NondeterministicFiniteAutomaton::getNextStates(
    const StateSet& currentStates,
    char symbol
) const {
    StateSet nextStates;

    if (alphabet_.count(symbol) == 0) {
        return nextStates;
    }

    for (const std::string& state : currentStates) {
        const auto transition = transitions_.find({state, symbol});
        if (transition != transitions_.end()) {
            nextStates.insert(
                transition->second.begin(),
                transition->second.end()
            );
        }
    }

    return nextStates;
}

bool NondeterministicFiniteAutomaton::accepts(const std::string& input) const {
    if (!hasInitialState_) {
        return false;
    }

    StateSet currentStates = {initialState_};

    for (char symbol : input) {
        if (alphabet_.count(symbol) == 0) {
            return false;
        }

        currentStates = getNextStates(currentStates, symbol);
        if (currentStates.empty()) {
            return false;
        }
    }

    for (const std::string& state : currentStates) {
        if (finalStates_.count(state) != 0) {
            return true;
        }
    }

    return false;
}

const NondeterministicFiniteAutomaton::TransitionTable&
NondeterministicFiniteAutomaton::getTransitions() const {
    return transitions_;
}

void NondeterministicFiniteAutomaton::print(std::ostream& out) const {
    printCommonInfo(out);

    out << "Transitions:\n";
    if (transitions_.empty()) {
        out << "  <none>\n";
        return;
    }

    for (const auto& transition : transitions_) {
        out << "  (" << transition.first.first << ", "
            << transition.first.second << ") -> {";

        for (auto it = transition.second.begin(); it != transition.second.end(); ++it) {
            if (it != transition.second.begin()) {
                out << ", ";
            }
            out << *it;
        }

        out << "}\n";
    }
}
