#include "FiniteAutomaton.h"

#include <ostream>
#include <queue>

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
    currentState_ = state;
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

bool FiniteAutomaton::isComplete() const {
    if (states_.empty()) {
        return false;
    }

    for (const std::string& state : states_) {
        for (char symbol : alphabet_) {
            if (transitions_.count({state, symbol}) == 0) {
                return false;
            }
        }
    }

    return true;
}

bool FiniteAutomaton::reset() {
    if (!hasInitialState_) {
        return false;
    }

    currentState_ = initialState_;
    return true;
}

bool FiniteAutomaton::processSymbol(char symbol) {
    if (!hasInitialState_ || alphabet_.count(symbol) == 0) {
        return false;
    }

    const auto transition = transitions_.find({currentState_, symbol});
    if (transition == transitions_.end()) {
        return false;
    }

    currentState_ = transition->second;
    return true;
}

bool FiniteAutomaton::processInput(const std::string& input) {
    if (!reset()) {
        return false;
    }

    for (char symbol : input) {
        if (!processSymbol(symbol)) {
            return false;
        }
    }

    return true;
}

bool FiniteAutomaton::processInputWithTrace(
    const std::string& input,
    ExecutionTrace& trace
) {
    trace.clear();

    if (!reset()) {
        return false;
    }

    for (char symbol : input) {
        const std::string from = currentState_;

        if (!processSymbol(symbol)) {
            return false;
        }

        trace.push_back({from, symbol, currentState_});
    }

    return true;
}

std::string FiniteAutomaton::getCurrentState() const {
    return currentState_;
}

const std::set<std::string>& FiniteAutomaton::getStates() const {
    return states_;
}

const std::set<char>& FiniteAutomaton::getAlphabet() const {
    return alphabet_;
}

const std::set<std::string>& FiniteAutomaton::getFinalStates() const {
    return finalStates_;
}

const std::string& FiniteAutomaton::getInitialState() const {
    return initialState_;
}

const FiniteAutomaton::TransitionTable& FiniteAutomaton::getTransitions() const {
    return transitions_;
}

std::set<std::string> FiniteAutomaton::getReachableStates() const {
    std::set<std::string> reachableStates;

    if (!hasInitialState_) {
        return reachableStates;
    }

    std::queue<std::string> statesToVisit;
    reachableStates.insert(initialState_);
    statesToVisit.push(initialState_);

    while (!statesToVisit.empty()) {
        const std::string state = statesToVisit.front();
        statesToVisit.pop();

        for (char symbol : alphabet_) {
            const auto transition = transitions_.find({state, symbol});

            if (transition != transitions_.end() &&
                reachableStates.insert(transition->second).second) {
                statesToVisit.push(transition->second);
            }
        }
    }

    return reachableStates;
}

std::set<std::string> FiniteAutomaton::getUnreachableStates() const {
    const std::set<std::string> reachableStates = getReachableStates();
    std::set<std::string> unreachableStates;

    for (const std::string& state : states_) {
        if (reachableStates.count(state) == 0) {
            unreachableStates.insert(state);
        }
    }

    return unreachableStates;
}

void FiniteAutomaton::print(std::ostream& out) const {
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

    out << "Current state: ";
    if (hasInitialState_) {
        out << currentState_;
    } else {
        out << "<not set>";
    }
    out << "\n";

    out << "Transitions:\n";
    if (transitions_.empty()) {
        out << "  <none>\n";
        return;
    }

    for (const auto& transition : transitions_) {
        out << "  (" << transition.first.first << ", "
            << transition.first.second << ") -> " << transition.second << "\n";
    }
}

bool FiniteAutomaton::isCurrentStateFinal() const {
    return hasInitialState_ && finalStates_.count(currentState_) != 0;
}

bool FiniteAutomaton::accepts(const std::string& input) const {
    if (!hasInitialState_) {
        return false;
    }

    std::string state = initialState_;

    for (char symbol : input) {
        if (alphabet_.count(symbol) == 0) {
            return false;
        }

        const auto transition = transitions_.find({state, symbol});
        if (transition == transitions_.end()) {
            return false;
        }

        state = transition->second;
    }

    return finalStates_.count(state) != 0;
}
