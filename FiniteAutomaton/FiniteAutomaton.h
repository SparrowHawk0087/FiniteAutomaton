#pragma once

#include <iosfwd>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

class FiniteAutomaton {
public:
    using TransitionTable = std::map<std::pair<std::string, char>, std::string>;

    struct TransitionStep {
        std::string from;
        char symbol;
        std::string to;
    };

    using ExecutionTrace = std::vector<TransitionStep>;

    bool addState(const std::string& state);
    bool addSymbol(char symbol);
    bool setInitialState(const std::string& state);
    bool addFinalState(const std::string& state);
    bool addTransition(const std::string& from, char symbol, const std::string& to);
    bool isComplete() const;
    bool isCurrentStateFinal() const;

    bool reset();
    bool processSymbol(char symbol);
    bool processInput(const std::string& input);
    bool processInputWithTrace(const std::string& input, ExecutionTrace& trace);
    std::string getCurrentState() const;
    const std::set<std::string>& getStates() const;
    const std::set<char>& getAlphabet() const;
    const std::set<std::string>& getFinalStates() const;
    const std::string& getInitialState() const;
    const TransitionTable& getTransitions() const;
    std::set<std::string> getReachableStates() const;
    std::set<std::string> getUnreachableStates() const;
    void print(std::ostream& out) const;

    bool accepts(const std::string& input) const;

private:
    std::set<std::string> states_;
    std::set<char> alphabet_;
    TransitionTable transitions_;
    std::set<std::string> finalStates_;
    std::string initialState_;
    std::string currentState_;
    bool hasInitialState_ = false;
};

