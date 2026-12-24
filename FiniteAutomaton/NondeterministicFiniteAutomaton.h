#pragma once

#include "AutomatonBase.h"

#include <iosfwd>
#include <map>
#include <utility>

class NondeterministicFiniteAutomaton : public AutomatonBase {
public:
    using StateSet = AutomatonBase::StateSet;
    using TransitionKey = std::pair<State, char>;
    using TransitionTable = std::map<TransitionKey, StateSet>;

    virtual ~NondeterministicFiniteAutomaton() = default;

    bool addTransition(const State& from, char symbol, const State& to);

    StateSet getNextStates(const StateSet& currentStates, char symbol) const;
    virtual bool accepts(const std::string& input) const;

    const TransitionTable& getTransitions() const;
    void print(std::ostream& out) const;

private:
    TransitionTable transitions_;
};
