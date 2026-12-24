#pragma once

#include "FiniteAutomaton.h"
#include "NondeterministicFiniteAutomaton.h"

#include <map>
#include <set>
#include <string>

namespace AutomatonAlgorithms {

struct DeterminizationResult {
    FiniteAutomaton dfa;
    std::map<std::string, NondeterministicFiniteAutomaton::StateSet> stateSubsets;
};

struct MinimizationResult {
    FiniteAutomaton dfa;
    std::map<std::string, std::set<std::string>> stateGroups;
    std::string sinkState;
};

DeterminizationResult determinize(
    const NondeterministicFiniteAutomaton& nfa
);

MinimizationResult minimizeDFA(const FiniteAutomaton& dfa);

}
