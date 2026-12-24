#pragma once

#include "AutomatonBase.h"

#include <iosfwd>
#include <map>
#include <string>
#include <utility>

class NondeterministicFiniteAutomaton : public AutomatonBase {
public:
    using StateSet = AutomatonBase::StateSet;
    using TransitionKey = std::pair<State, char>;
    using TransitionTable = std::map<TransitionKey, StateSet>;

    ~NondeterministicFiniteAutomaton() override = default;

    bool addTransition(const State& from, char symbol, const State& to);

    StateSet getNextStates(const StateSet& currentStates, char symbol) const;
    bool accepts(const std::string& input) const override;

    const TransitionTable& getTransitions() const;
    void print(std::ostream& out) const override;

private:
    TransitionTable transitions_;
};
