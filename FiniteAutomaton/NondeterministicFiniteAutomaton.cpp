#include "NondeterministicFiniteAutomaton.h"

#include <ostream>

bool NondeterministicFiniteAutomaton::addState(const std::string& state) {
    if (state.empty()) {
        return false;
    }

    return states_.insert(state).second;
}

bool NondeterministicFiniteAutomaton::addSymbol(char symbol) {
    return alphabet_.insert(symbol).second;
}

bool NondeterministicFiniteAutomaton::setInitialState(const std::string& state) {
    if (states_.count(state) == 0) {
        return false;
    }

    initialState_ = state;
    hasInitialState_ = true;
    return true;
}

bool NondeterministicFiniteAutomaton::addFinalState(const std::string& state) {
    if (states_.count(state) == 0) {
        return false;
    }

    return finalStates_.insert(state).second;
}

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

bool NondeterministicFiniteAutomaton::hasInitialState() const {
    return hasInitialState_;
}

const std::string& NondeterministicFiniteAutomaton::getInitialState() const {
    return initialState_;
}

const std::set<std::string>& NondeterministicFiniteAutomaton::getStates() const {
    return states_;
}

const std::set<char>& NondeterministicFiniteAutomaton::getAlphabet() const {
    return alphabet_;
}

const std::set<std::string>&
NondeterministicFiniteAutomaton::getFinalStates() const {
    return finalStates_;
}

const NondeterministicFiniteAutomaton::TransitionTable&
NondeterministicFiniteAutomaton::getTransitions() const {
    return transitions_;
}

void NondeterministicFiniteAutomaton::print(std::ostream& out) const {
    out << "States: {";
    for (auto it = states_.begin(); it != states_.end(); ++it) {
        if (it != states_.begin()) {
            out << ", ";
        }
        out << *it;
    }
    out << "}\n";

    out << "Alphabet: {";
    for (auto it = alphabet_.begin(); it != alphabet_.end(); ++it) {
        if (it != alphabet_.begin()) {
            out << ", ";
        }
        out << *it;
    }
    out << "}\n";

    out << "Initial state: ";
    if (hasInitialState_) {
        out << initialState_;
    } else {
        out << "<not set>";
    }
    out << "\n";

    out << "Final states: {";
    for (auto it = finalStates_.begin(); it != finalStates_.end(); ++it) {
        if (it != finalStates_.begin()) {
            out << ", ";
        }
        out << *it;
    }
    out << "}\n";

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
