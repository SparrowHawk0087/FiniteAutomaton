#include "EpsilonNFA.h"

#include <ostream>
#include <queue>

bool EpsilonNFA::addEpsilonTransition(
    const std::string& from,
    const std::string& to
) {
    const auto& states = getStates();

    if (states.count(from) == 0 || states.count(to) == 0) {
        return false;
    }

    return epsilonTransitions_[from].insert(to).second;
}

EpsilonNFA::StateSet EpsilonNFA::epsilonClosure(
    const StateSet& states
) const {
    StateSet closure;
    std::queue<std::string> statesToVisit;

    for (const std::string& state : states) {
        if (getStates().count(state) != 0 && closure.insert(state).second) {
            statesToVisit.push(state);
        }
    }

    while (!statesToVisit.empty()) {
        const std::string state = statesToVisit.front();
        statesToVisit.pop();

        const auto transitions = epsilonTransitions_.find(state);
        if (transitions == epsilonTransitions_.end()) {
            continue;
        }

        for (const std::string& nextState : transitions->second) {
            if (closure.insert(nextState).second) {
                statesToVisit.push(nextState);
            }
        }
    }

    return closure;
}

bool EpsilonNFA::accepts(const std::string& input) const {
    if (!hasInitialState()) {
        return false;
    }

    StateSet currentStates = epsilonClosure({getInitialState()});

    for (char symbol : input) {
        if (getAlphabet().count(symbol) == 0) {
            return false;
        }

        currentStates = getNextStates(currentStates, symbol);
        currentStates = epsilonClosure(currentStates);

        if (currentStates.empty()) {
            return false;
        }
    }

    for (const std::string& state : currentStates) {
        if (getFinalStates().count(state) != 0) {
            return true;
        }
    }

    return false;
}


NondeterministicFiniteAutomaton
EpsilonNFA::removeEpsilonTransitions() const {
    NondeterministicFiniteAutomaton result;

    for (const std::string& state : getStates()) {
        result.addState(state);
    }

    for (char symbol : getAlphabet()) {
        result.addSymbol(symbol);
    }

    if (hasInitialState()) {
        result.setInitialState(getInitialState());
    }

    for (const std::string& state : getStates()) {
        const StateSet closure = epsilonClosure({state});

        for (const std::string& finalState : getFinalStates()) {
            if (closure.count(finalState) != 0) {
                result.addFinalState(state);
                break;
            }
        }

        for (char symbol : getAlphabet()) {
            StateSet nextStates = getNextStates(closure, symbol);
            nextStates = epsilonClosure(nextStates);

            for (const std::string& nextState : nextStates) {
                result.addTransition(state, symbol, nextState);
            }
        }
    }

    return result;
}

const EpsilonNFA::EpsilonTransitionTable&
EpsilonNFA::getEpsilonTransitions() const {
    return epsilonTransitions_;
}

void EpsilonNFA::print(std::ostream& out) const {
    NondeterministicFiniteAutomaton::print(out);

    out << "Epsilon transitions:\n";
    if (epsilonTransitions_.empty()) {
        out << "  <none>\n";
        return;
    }

    for (const auto& transition : epsilonTransitions_) {
        out << "  " << transition.first << " -> {";

        for (auto it = transition.second.begin();
             it != transition.second.end();
             ++it) {
            if (it != transition.second.begin()) {
                out << ", ";
            }
            out << *it;
        }

        out << "}\n";
    }
}
