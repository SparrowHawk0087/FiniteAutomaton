#pragma once

#include <iosfwd>
#include <map>
#include <set>
#include <string>
#include <utility>

class NondeterministicFiniteAutomaton {
public:
    using StateSet = std::set<std::string>;
    using TransitionKey = std::pair<std::string, char>;
    using TransitionTable = std::map<TransitionKey, StateSet>;

    virtual ~NondeterministicFiniteAutomaton() = default;

    bool addState(const std::string& state);
    bool addSymbol(char symbol);
    bool setInitialState(const std::string& state);
    bool addFinalState(const std::string& state);
    bool addTransition(const std::string& from, char symbol, const std::string& to);

    StateSet getNextStates(const StateSet& currentStates, char symbol) const;
    virtual bool accepts(const std::string& input) const;

    bool hasInitialState() const;
    const std::string& getInitialState() const;
    const std::set<std::string>& getStates() const;
    const std::set<char>& getAlphabet() const;
    const std::set<std::string>& getFinalStates() const;
    const TransitionTable& getTransitions() const;

    void print(std::ostream& out) const;

private:
    std::set<std::string> states_;
    std::set<char> alphabet_;
    TransitionTable transitions_;
    std::set<std::string> finalStates_;
    std::string initialState_;
    bool hasInitialState_ = false;
};
