#include "AutomatonBase.h"

#include <ostream>

bool AutomatonBase::addState(const State& state) {
    if (state.empty()) {
        return false;
    }

    return states_.insert(state).second;
}

bool AutomatonBase::addSymbol(char symbol) {
    return alphabet_.insert(symbol).second;
}

bool AutomatonBase::setInitialState(const State& state) {
    if (!containsState(state)) {
        return false;
    }

    initialState_ = state;
    hasInitialState_ = true;
    return true;
}

bool AutomatonBase::addFinalState(const State& state) {
    if (!containsState(state)) {
        return false;
    }

    return finalStates_.insert(state).second;
}

bool AutomatonBase::containsState(const State& state) const {
    return states_.count(state) != 0;
}

bool AutomatonBase::containsSymbol(char symbol) const {
    return alphabet_.count(symbol) != 0;
}

bool AutomatonBase::isFinalState(const State& state) const {
    return finalStates_.count(state) != 0;
}

bool AutomatonBase::hasInitialState() const {
    return hasInitialState_;
}

const AutomatonBase::StateSet& AutomatonBase::getStates() const {
    return states_;
}

const AutomatonBase::Alphabet& AutomatonBase::getAlphabet() const {
    return alphabet_;
}

const AutomatonBase::StateSet& AutomatonBase::getFinalStates() const {
    return finalStates_;
}

const AutomatonBase::State& AutomatonBase::getInitialState() const {
    return initialState_;
}

void AutomatonBase::printCommonInfo(std::ostream& out) const {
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
}
