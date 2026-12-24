#include "AutomatonAlgorithms.h"

#include <queue>

namespace AutomatonAlgorithms {

DeterminizationResult determinize(
    const NondeterministicFiniteAutomaton& nfa
) {
    DeterminizationResult result;

    if (!nfa.hasInitialState()) {
        return result;
    }

    for (char symbol : nfa.getAlphabet()) {
        result.dfa.addSymbol(symbol);
    }

    using StateSet = NondeterministicFiniteAutomaton::StateSet;

    std::map<StateSet, std::string> subsetNames;
    std::queue<StateSet> subsetsToProcess;
    std::size_t nextId = 0;

    const auto getOrCreateState = [&](const StateSet& subset) {
        const auto existing = subsetNames.find(subset);
        if (existing != subsetNames.end()) {
            return existing->second;
        }

        const std::string stateName = "D" + std::to_string(nextId++);
        result.dfa.addState(stateName);

        for (const std::string& state : subset) {
            if (nfa.getFinalStates().count(state) != 0) {
                result.dfa.addFinalState(stateName);
                break;
            }
        }

        subsetNames.emplace(subset, stateName);
        result.stateSubsets.emplace(stateName, subset);
        subsetsToProcess.push(subset);

        return stateName;
    };

    const StateSet initialSubset = {nfa.getInitialState()};
    const std::string initialStateName = getOrCreateState(initialSubset);
    result.dfa.setInitialState(initialStateName);

    while (!subsetsToProcess.empty()) {
        const StateSet currentSubset = subsetsToProcess.front();
        subsetsToProcess.pop();

        const std::string fromState = subsetNames.at(currentSubset);

        for (char symbol : nfa.getAlphabet()) {
            const StateSet nextSubset = nfa.getNextStates(currentSubset, symbol);
            const std::string toState = getOrCreateState(nextSubset);

            result.dfa.addTransition(fromState, symbol, toState);
        }
    }

    return result;
}

}
