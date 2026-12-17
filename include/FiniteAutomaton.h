#ifndef FINITE_AUTOMATON_H
#define FINITE_AUTOMATON_H

#include <map>
#include <set>
#include <string>
#include <utility>

class FiniteAutomaton {
public:
    bool addState(const std::string& state);
    bool addSymbol(char symbol);
    bool setInitialState(const std::string& state);
    bool addFinalState(const std::string& state);
    bool addTransition(const std::string& from, char symbol, const std::string& to);

    bool accepts(const std::string& input) const;

private:
    std::set<std::string> states_;
    std::set<char> alphabet_;
    std::map<std::pair<std::string, char>, std::string> transitions_;
    std::set<std::string> finalStates_;
    std::string initialState_;
    bool hasInitialState_ = false;
};

#endif
