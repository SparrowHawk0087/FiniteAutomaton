#pragma once

#include "AutomatonBase.h"

#include <iosfwd>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

class FiniteAutomaton : public AutomatonBase {
public:
    using TransitionTable = std::map<std::pair<State, char>, State>;

    struct TransitionStep {
        State from;
        char symbol;
        State to;
    };

    using ExecutionTrace = std::vector<TransitionStep>;

    bool setInitialState(const State& state) override;
    bool addTransition(const State& from, char symbol, const State& to);
    bool isComplete() const;
    bool isCurrentStateFinal() const;

    bool reset();
    bool processSymbol(char symbol);
    bool processInput(const std::string& input);
    bool processInputWithTrace(const std::string& input, ExecutionTrace& trace);
    std::string getCurrentState() const;
    const TransitionTable& getTransitions() const;
    std::set<State> getReachableStates() const;
    std::set<State> getUnreachableStates() const;
    void print(std::ostream& out) const override;

    bool accepts(const std::string& input) const override;

private:
    bool processInputImpl(const std::string& input, ExecutionTrace* trace);

    TransitionTable transitions_;
    State currentState_;
};
