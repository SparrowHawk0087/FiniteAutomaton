#include "FiniteAutomaton.h"

bool FiniteAutomaton::addState(const std::string& state) {
    if (state.empty()) {
        return false;
    }

    return states_.insert(state).second;
}

bool FiniteAutomaton::addSymbol(char symbol) {
    return alphabet_.insert(symbol).second;
}

bool FiniteAutomaton::setInitialState(const std::string& state) {
    if (states_.count(state) == 0) {
        return false;
    }

    initialState_ = state;
    hasInitialState_ = true;
    return true;
}

bool FiniteAutomaton::addFinalState(const std::string& state) {
    if (states_.count(state) == 0) {
        return false;
    }

    return finalStates_.insert(state).second;
}

bool FiniteAutomaton::addTransition(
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

    const auto key = std::make_pair(from, symbol);
    if (transitions_.count(key) != 0) {
        return false;
    }

    transitions_[key] = to;
    return true;
}

bool FiniteAutomaton::accepts(const std::string& input) const {
    if (!hasInitialState_) {
        return false;
    }

    std::string currentState = initialState_;

    for (char symbol : input) {
        if (alphabet_.count(symbol) == 0) {
            return false;
        }

        const auto transition = transitions_.find({currentState, symbol});
        if (transition == transitions_.end()) {
            return false;
        }

        currentState = transition->second;
    }

    return finalStates_.count(currentState) != 0;
}
