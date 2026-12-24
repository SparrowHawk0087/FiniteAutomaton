#include "NondeterministicFiniteAutomaton.h"

#include <ostream>

bool NondeterministicFiniteAutomaton::addTransition(
    const std::string& from,
    char symbol,
    const std::string& to
) {
    if (!containsState(from) || !containsState(to)) {
        return false;
    }

    if (!containsSymbol(symbol)) {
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

    if (!containsSymbol(symbol)) {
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
        if (!containsSymbol(symbol)) {
            return false;
        }

        currentStates = getNextStates(currentStates, symbol);
        if (currentStates.empty()) {
            return false;
        }
    }

    for (const std::string& state : currentStates) {
        if (isFinalState(state)) {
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
