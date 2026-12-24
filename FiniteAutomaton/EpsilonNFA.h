#pragma once

#include "NondeterministicFiniteAutomaton.h"

#include <iosfwd>
#include <map>
#include <string>

class EpsilonNFA : public NondeterministicFiniteAutomaton {
public:
    using StateSet = NondeterministicFiniteAutomaton::StateSet;
    using EpsilonTransitionTable = std::map<std::string, StateSet>;

    bool addEpsilonTransition(const std::string& from, const std::string& to);
    StateSet epsilonClosure(const StateSet& states) const;
    bool accepts(const std::string& input) const override;
    NondeterministicFiniteAutomaton removeEpsilonTransitions() const;

    const EpsilonTransitionTable& getEpsilonTransitions() const;
    void print(std::ostream& out) const override;

private:
    EpsilonTransitionTable epsilonTransitions_;
};
