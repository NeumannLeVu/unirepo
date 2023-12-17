#ifndef __PROGTEST__
#include <algorithm>
#include <cassert>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <vector>

using namespace std;
using Symbol = char;
using Word = std::vector<Symbol>;

struct Grammar {
    std::set<Symbol> m_Nonterminals;
    std::set<Symbol> m_Terminals;
    std::vector<std::pair<Symbol, std::vector<Symbol>>> m_Rules;
    Symbol m_InitialSymbol;
};
#endif

// struct for nonterminals that contains symbol,
// symbol index in vector of rules (but same symbols 
// with different rule index will be considered as one
// entity) and bool to check whether it is an symbol
struct CNonTerminal {
    Symbol nonTerminal;
    size_t ruleIndex;
    bool isEmpty;

    CNonTerminal() : ruleIndex(-1), isEmpty(true) {}

    CNonTerminal(const Symbol& name, size_t index)
    : nonTerminal(name), ruleIndex(index), isEmpty(false) {}

    void setNonTerminal(const Symbol& name, size_t index) {
        nonTerminal = name;
        ruleIndex = index;
        isEmpty = false;
    }

    bool operator<(const CNonTerminal& other) const{
        return this->nonTerminal < other.nonTerminal;
    }

    friend std::ostream& operator<<(std::ostream& os, const CNonTerminal& obj) {
        os << obj.nonTerminal << "(" << obj.ruleIndex << ")";
        return os;
    }
};

// struct for nonterminals data in a cell which 
// includes of left next nonterminal and right
// next nonterminal and their positions
struct CNonTerminalData {
    int x1, y1, x2, y2;
    CNonTerminal N1, N2;

    CNonTerminalData() : x1(-1), y1(-1), x2(-1), y2(-1) {}

    CNonTerminalData(int x, int y, int u, int v, const CNonTerminal& A, const CNonTerminal& B)
    : x1(x), y1(y), x2(u), y2(v), N1(A), N2(B) {}

    friend std::ostream& operator<<(std::ostream& os, const CNonTerminalData& obj) {
        os << "(" << obj.x1 << "," << obj.y1 << "), N1: " << obj.N1 
        << ", (" << obj.x2 << "," << obj.y2 << "), N2: " << obj.N2;
        return os;
    }
};

using Cell = map<CNonTerminal, CNonTerminalData>;
using Table = vector<vector<Cell>>;

// find nonterminals that create given symbol
vector<CNonTerminal> findRules(const Grammar& grammar, const vector<Symbol>& symbol) {
    vector<CNonTerminal> foundRules = {};
    CNonTerminal N;

    for(size_t i = 0; i < grammar.m_Rules.size(); ++i) {
        if(grammar.m_Rules[i].second == symbol) {
            N.setNonTerminal(grammar.m_Rules[i].first, i);
            foundRules.emplace_back(N);
        }
    }
    return foundRules;
}

// print table for debug purposes
void printTable(const Table& table) { 
    cout << "TABLE:" << endl;
    for(const auto& row : table) {
        for(const auto& cell : row) {
            cout << "| ";
            if(cell.empty()) cout << "-- "; // if empty cell
            for(const auto& tuple : cell)
                cout << tuple.first << " ";
        } cout << endl;
    }
}

// find all nonterminals from cell
vector<CNonTerminal> getNonTerminals(const Cell& cell) {
    vector<CNonTerminal> nonTerminals = {};
    if(!cell.empty())
        for(const auto &c : cell)
            nonTerminals.emplace_back(c.first);
    return nonTerminals;
}

// cartesian products of nonterminals from two cells
// if exists else empty
vector<vector<CNonTerminal>> cart_prod(const Cell& cell1, const Cell& cell2) {
    vector<CNonTerminal> N1 = getNonTerminals(cell1), N2 = getNonTerminals(cell2);
    vector<vector<CNonTerminal>> NPairs = {};
    if(!N1.empty() and !N2.empty()) {
        for(const auto& n1 : N1) {
            for(const auto& n2 : N2) {
                vector<CNonTerminal> pair = {n1, n2};
                NPairs.emplace_back(pair);
            }
        }
    }
    return NPairs;
}

// CYK algorithm
Table CYK(const Grammar& grammar, const Word& word) {
    size_t tableSize = word.size();
    Table table(tableSize, vector<Cell>(tableSize));

    // initialize the first column
    size_t row = 0;
    for(auto w : word) {
        vector<CNonTerminal> nonTerminals = findRules(grammar, {w});
        for(auto N : nonTerminals)
            table[row][0].insert({N, CNonTerminalData()});
        ++row;
    }

    // fill the table
    for(size_t i = 1; i < tableSize; ++i)
        for(size_t j = 0; j < tableSize - i; ++j)
            for(size_t k = 0; k < i; ++k) {
                int x1 = j, y1 = k, x2 = j+k+1, y2 = i-k-1;
                // 1) return a vector of possible pairs
                vector<vector<CNonTerminal>> pairs = cart_prod(table[x1][y1], table[x2][y2]);
                // 2) for each pair find rule if exists then create a cell else empty cell
                for(const auto& p : pairs) {
                    // convert CNonTerminal to Symbol
                    vector<Symbol> symbols = {};
                    for(const auto& N : p)
                        symbols.emplace_back(N.nonTerminal); 

                    vector<CNonTerminal> nonTerminals = findRules(grammar, symbols);
                    // create a cell if a rule is found
                    for(const auto& n : nonTerminals) {
                        // because S(0) == S(1) in hash map, but they
                        // lead to different path
                        if(table[j][i].find(n) != table[j][i].end())
                            table[j][i].erase(n);
                        table[j][i][n] = CNonTerminalData(x1, y1, x2, y2, p[0], p[1]);
                    }
                }
            }
    // printTable(table);
    return table;
}

// find a nonterminal symbol in a cell
CNonTerminal findSymbol(const Cell& cell, Symbol symbol) {
    for(const auto& n : cell) 
        if(n.first.nonTerminal == symbol)
            return n.first;
    return CNonTerminal();
}

// check if last node in a tree like structure
bool lastNode(const CNonTerminalData& cell) {
    return cell.N1.isEmpty and cell.N2.isEmpty;
}

// traverse the table cells as tree like structure
vector<size_t> backTracing(const Grammar& grammar, const Table& table) {
    int x = 0, y = table.size()-1;
    auto endCell = table[x][y];
    // if initial nonterminal not in the end cell path does not exist
    CNonTerminal currSymbol = findSymbol(endCell, grammar.m_InitialSymbol); // root
    if(currSymbol.isEmpty) { return {}; }

    vector<size_t> path = {};
    auto currCell = endCell[currSymbol];
    stack<CNonTerminalData> s;
    s.push(currCell);

    while(!s.empty()) {
        while(!lastNode(currCell)) { // left nodes
            path.emplace_back(currSymbol.ruleIndex);
            x = currCell.x1, y = currCell.y1;
            currSymbol = currCell.N1;
            auto leftCell = table[x][y];
            currCell = leftCell[currSymbol];
            s.push(currCell);
        }
        currCell = s.top(); 
        s.pop();
        if(!currSymbol.isEmpty) path.emplace_back(currSymbol.ruleIndex);
        // right node does not exist
        if(currCell.x2 < 0 or currCell.y2 < 0) {
            currSymbol.isEmpty = true;
            continue; 
        }
        currSymbol.setNonTerminal(currCell.N2.nonTerminal, currCell.N2.ruleIndex);
        auto rightCell = table[currCell.x2][currCell.y2];
        currCell = rightCell[currCell.N2];
        s.push(currCell);
    }
    return path;
}

// check epsilon rule
vector<size_t> findEpsilon(const Grammar& grammar, const Word& word) {
    vector<CNonTerminal> epsilonRule = findRules(grammar, {word});
    if(!epsilonRule.empty())
        return {epsilonRule[0].ruleIndex};    
    return {};
}

std::vector<size_t> trace(const Grammar& grammar, const Word& word) {
    // check epsilon rule
    if(word.empty())
        return findEpsilon(grammar, word);
    // CYK
    Table table = CYK(grammar, word);
    // implement backtracing
    return backTracing(grammar, table);;
}

#ifndef __PROGTEST__
int main()
{
    Grammar g0{
        {'A', 'B', 'C', 'S'},
        {'a', 'b'},
        {
            {'S', {'A', 'B'}},
            {'S', {'B', 'C'}},
            {'A', {'B', 'A'}},
            {'A', {'a'}},
            {'B', {'C', 'C'}},
            {'B', {'b'}},
            {'C', {'A', 'B'}},
            {'C', {'a'}},
        },
        'S'};

    assert(trace(g0, {'b', 'a', 'a', 'b', 'a'}) == std::vector<size_t>({0, 2, 5, 3, 4, 6, 3, 5, 7}));
    assert(trace(g0, {'b'}) == std::vector<size_t>({}));
    assert(trace(g0, {'a'}) == std::vector<size_t>({}));
    assert(trace(g0, {}) == std::vector<size_t>({}));
    assert(trace(g0, {'a', 'a', 'a', 'a', 'a'}) == std::vector<size_t>({1, 4, 6, 3, 4, 7, 7, 7, 7}));
    assert(trace(g0, {'a', 'b'}) == std::vector<size_t>({0, 3, 5}));
    assert(trace(g0, {'b', 'a'}) == std::vector<size_t>({1, 5, 7}));
    assert(trace(g0, {'c', 'a'}) == std::vector<size_t>({}));

    Grammar g1{
        {'A', 'B'},
        {'x', 'y'},
        {
            {'A', {}},
            {'A', {'x'}},
            {'B', {'x'}},
            {'A', {'B', 'B'}},
            {'B', {'B', 'B'}},
        },
        'A'};

    assert(trace(g1, {}) == std::vector<size_t>({0}));
    assert(trace(g1, {'x'}) == std::vector<size_t>({1}));
    assert(trace(g1, {'x', 'x'}) == std::vector<size_t>({3, 2, 2}));
    assert(trace(g1, {'x', 'x', 'x'}) == std::vector<size_t>({3, 4, 2, 2, 2}));
    assert(trace(g1, {'x', 'x', 'x', 'x'}) == std::vector<size_t>({3, 4, 4, 2, 2, 2, 2}));
    assert(trace(g1, {'x', 'x', 'x', 'x', 'x'}) == std::vector<size_t>({3, 4, 4, 4, 2, 2, 2, 2, 2}));
    assert(trace(g1, {'x', 'x', 'x', 'x', 'x', 'x'}) == std::vector<size_t>({3, 4, 4, 4, 4, 2, 2, 2, 2, 2, 2}));
    assert(trace(g1, {'x', 'x', 'x', 'x', 'x', 'x', 'x'}) == std::vector<size_t>({3, 4, 4, 4, 4, 4, 2, 2, 2, 2, 2, 2, 2}));
    assert(trace(g1, {'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x'}) == std::vector<size_t>({3, 4, 4, 4, 4, 4, 4, 2, 2, 2, 2, 2, 2, 2, 2}));
    assert(trace(g1, {'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x'}) == std::vector<size_t>({3, 4, 4, 4, 4, 4, 4, 4, 2, 2, 2, 2, 2, 2, 2, 2, 2}));

    Grammar g2{
        {'A', 'B'},
        {'x', 'y'},
        {
            {'A', {'x'}},
            {'B', {'x'}},
            {'A', {'B', 'B'}},
            {'B', {'B', 'B'}},
        },
        'B'};

    assert(trace(g2, {}) == std::vector<size_t>({}));
    assert(trace(g2, {'x'}) == std::vector<size_t>({1}));
    assert(trace(g2, {'x', 'x'}) == std::vector<size_t>({3, 1, 1}));
    assert(trace(g2, {'x', 'x', 'x'}) == std::vector<size_t>({3, 3, 1, 1, 1}));

    Grammar g3{
        {'A', 'B', 'C', 'D', 'E', 'S'},
        {'a', 'b'},
        {
            {'S', {'A', 'B'}},
            {'S', {'S', 'S'}},
            {'S', {'a'}},
            {'A', {'B', 'S'}},
            {'A', {'C', 'D'}},
            {'A', {'b'}},
            {'B', {'D', 'D'}},
            {'B', {'b'}},
            {'C', {'D', 'E'}},
            {'C', {'b'}},
            {'C', {'a'}},
            {'D', {'a'}},
            {'E', {'S', 'S'}},
        },
        'S'};

    assert(trace(g3, {}) == std::vector<size_t>({}));
    assert(trace(g3, {'b'}) == std::vector<size_t>({}));
    assert(trace(g3, {'a', 'b', 'a', 'a', 'b'}) == std::vector<size_t>({1, 2, 0, 3, 7, 1, 2, 2, 7}));
    assert(trace(g3, {'a', 'b', 'a', 'a', 'b', 'a', 'b', 'a', 'b', 'a', 'a'}) == std::vector<size_t>({1, 1, 0, 4, 8, 11, 12, 0, 5, 6, 11, 11, 0, 4, 9, 11, 7, 11, 7, 2, 2}));
}
#endif

