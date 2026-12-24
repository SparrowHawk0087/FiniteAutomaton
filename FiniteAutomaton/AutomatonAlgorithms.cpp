#include "AutomatonAlgorithms.h"
#include "EpsilonNFA.h"

#include <cstddef>
#include <queue>
#include <vector>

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


DeterminizationResult determinize(const EpsilonNFA& nfa) {
    const NondeterministicFiniteAutomaton epsilonFreeNfa =
        nfa.removeEpsilonTransitions();

    return determinize(epsilonFreeNfa);
}

MinimizationResult minimizeDFA(const FiniteAutomaton& dfa) {
    MinimizationResult result;

    if (dfa.getInitialState().empty() ||
        dfa.getStates().count(dfa.getInitialState()) == 0) {
        return result;
    }

    using StateSet = std::set<std::string>;
    using TransitionKey = std::pair<std::string, char>;

    StateSet states = dfa.getReachableStates();
    if (states.empty()) {
        return result;
    }

    const auto& alphabet = dfa.getAlphabet();
    const auto& originalTransitions = dfa.getTransitions();

    bool needsSinkState = false;
    for (const std::string& state : states) {
        for (char symbol : alphabet) {
            if (originalTransitions.count({state, symbol}) == 0) {
                needsSinkState = true;
                break;
            }
        }
        if (needsSinkState) {
            break;
        }
    }

    std::string sinkState;
    if (needsSinkState) {
        sinkState = "__sink";
        std::size_t suffix = 0;
        while (dfa.getStates().count(sinkState) != 0) {
            sinkState = "__sink" + std::to_string(++suffix);
        }
        states.insert(sinkState);
        result.sinkState = sinkState;
    }

    std::map<TransitionKey, std::string> transitions;
    for (const std::string& state : states) {
        for (char symbol : alphabet) {
            if (state == sinkState) {
                transitions[{state, symbol}] = sinkState;
                continue;
            }

            const auto transition = originalTransitions.find({state, symbol});
            if (transition != originalTransitions.end() &&
                states.count(transition->second) != 0) {
                transitions[{state, symbol}] = transition->second;
            } else {
                transitions[{state, symbol}] = sinkState;
            }
        }
    }

    StateSet finalStates;
    for (const std::string& state : states) {
        if (state != sinkState &&
            dfa.getFinalStates().count(state) != 0) {
            finalStates.insert(state);
        }
    }

    std::vector<StateSet> partitions;
    StateSet nonFinalStates;
    for (const std::string& state : states) {
        if (finalStates.count(state) == 0) {
            nonFinalStates.insert(state);
        }
    }

    if (!finalStates.empty()) {
        partitions.push_back(finalStates);
    }
    if (!nonFinalStates.empty()) {
        partitions.push_back(nonFinalStates);
    }

    bool changed = true;
    while (changed) {
        std::map<std::string, std::size_t> statePartition;
        for (std::size_t i = 0; i < partitions.size(); ++i) {
            for (const std::string& state : partitions[i]) {
                statePartition[state] = i;
            }
        }

        std::vector<StateSet> refinedPartitions;
        for (const StateSet& partition : partitions) {
            std::map<std::vector<std::size_t>, StateSet> groups;

            for (const std::string& state : partition) {
                std::vector<std::size_t> signature;

                for (char symbol : alphabet) {
                    const std::string& destination =
                        transitions.at({state, symbol});
                    signature.push_back(statePartition.at(destination));
                }

                groups[signature].insert(state);
            }

            for (const auto& group : groups) {
                refinedPartitions.push_back(group.second);
            }
        }

        changed = refinedPartitions != partitions;
        partitions = std::move(refinedPartitions);
    }

    std::map<std::string, std::string> stateNames;
    for (char symbol : alphabet) {
        result.dfa.addSymbol(symbol);
    }

    for (std::size_t i = 0; i < partitions.size(); ++i) {
        const std::string newState = "M" + std::to_string(i);
        result.dfa.addState(newState);
        result.stateGroups.emplace(newState, partitions[i]);

        for (const std::string& state : partitions[i]) {
            stateNames[state] = newState;
            if (finalStates.count(state) != 0) {
                result.dfa.addFinalState(newState);
                break;
            }
        }
    }

    const std::string initialState = stateNames.at(dfa.getInitialState());
    result.dfa.setInitialState(initialState);

    for (const StateSet& partition : partitions) {
        const std::string& representative = *partition.begin();
        const std::string fromState = stateNames.at(representative);

        for (char symbol : alphabet) {
            const std::string& destination = transitions.at({representative, symbol});
            result.dfa.addTransition(
                fromState,
                symbol,
                stateNames.at(destination)
            );
        }
    }

    return result;
}

}
