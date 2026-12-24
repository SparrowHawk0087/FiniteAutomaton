#pragma once

#include "FiniteAutomaton.h"
#include "NondeterministicFiniteAutomaton.h"

#include <map>
#include <string>

namespace AutomatonAlgorithms {

struct DeterminizationResult {
    FiniteAutomaton dfa;
    std::map<std::string, NondeterministicFiniteAutomaton::StateSet> stateSubsets;
};

DeterminizationResult determinize(
    const NondeterministicFiniteAutomaton& nfa
);

}
