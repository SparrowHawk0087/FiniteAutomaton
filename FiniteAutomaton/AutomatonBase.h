#pragma once

#include <iosfwd>
#include <set>
#include <string>

// Stores the data and operations shared by all finite automata.
class AutomatonBase {
public:
    using State = std::string;
    using StateSet = std::set<State>;
    using Alphabet = std::set<char>;

    virtual ~AutomatonBase() = default;

    bool addState(const State& state);
    bool addSymbol(char symbol);
    virtual bool setInitialState(const State& state);
    bool addFinalState(const State& state);

    virtual bool accepts(const std::string& input) const = 0;
    virtual void print(std::ostream& out) const = 0;

    bool hasInitialState() const;

    const StateSet& getStates() const;
    const Alphabet& getAlphabet() const;
    const StateSet& getFinalStates() const;
    const State& getInitialState() const;

protected:
    bool containsState(const State& state) const;
    bool containsSymbol(char symbol) const;
    bool isFinalState(const State& state) const;

    void printCommonInfo(std::ostream& out) const;

    StateSet states_;
    Alphabet alphabet_;
    StateSet finalStates_;
    State initialState_;
    bool hasInitialState_ = false;
};
