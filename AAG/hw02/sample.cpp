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

struct CNonTerminal {
    Symbol nonTerminal;
    // use to take the rule number, but won't be 
    // taken in consideration when used in map
    size_t ruleIndex;
    // bool empty;

    CNonTerminal() : ruleIndex(-1) {} // : empty(true) {} // rm "-"

    CNonTerminal(const Symbol& name, size_t index)
    : nonTerminal(name), ruleIndex(index) {}// , empty(true) {}

    // void setNonTerminal(const Symbol& name, size_t index) {
    //     nonTerminal = name;
    //     ruleIndex = index;
    //     empty = false;
    // }

    bool operator<(const CNonTerminal& other) const{
        return this->nonTerminal < other.nonTerminal;
    }

    friend std::ostream& operator<<(std::ostream& os, const CNonTerminal& obj) {
        os << obj.nonTerminal << "(" << obj.ruleIndex << ")";
        return os;
    }
};

struct CNonTerminalData {
    int x1, y1;
    CNonTerminal N1, N2;

    CNonTerminalData() : x1(-1), y1(-1) {}

    CNonTerminalData(int x, int y, const CNonTerminal& A, const CNonTerminal& B)
    : x1(x), y1(y), N1(A), N2(B) {}

    pair<int, int> buddyCell(int x, int y) {
        return make_pair(x1 + y + 1, y1 - y - 1);
    }

    friend std::ostream& operator<<(std::ostream& os, const CNonTerminalData& obj) {
        os << "(" << obj.x1 << "," << obj.y1 
        << "), N1: " << obj.N1 << ", N2: " << obj.N2;
        return os;
    }
};

using Cell = map<CNonTerminal, CNonTerminalData>;
using Table = vector<vector<Cell>>;

vector<CNonTerminal> findRules(const Grammar& grammar, const vector<Symbol>& symbol) {
    vector<CNonTerminal> foundRules = {};
    CNonTerminal N;

    for(size_t i = 0; i < grammar.m_Rules.size(); ++i) {
        if(grammar.m_Rules[i].second == symbol) {
            N.nonTerminal = grammar.m_Rules[i].first;
            N.ruleIndex = i;
            foundRules.emplace_back(N);
        }
    }
    return foundRules;
}

void printTable(const Table& table) { // FIXME debug only
    cout << "TABLE:" << endl;
    for(const auto& row : table) {
        for(const auto& cell : row) {
            cout << "|";
            if(cell.empty()) {cout << "--";}
            for(const auto& tuple : cell) {
                cout << tuple.first << " "; // << " [" << tuple.second << "] ";
            }
        }
        cout << endl;
    }
}

vector<CNonTerminal> getNonTerminals(const Cell& cell) {
    vector<CNonTerminal> nonTerminals = {};
    if(!cell.empty()) {
        for(const auto &c : cell) {
            nonTerminals.emplace_back(c.first);
        }
    }
    return nonTerminals;
}

vector<vector<CNonTerminal>> cart_prod(const Cell& cell1, const Cell& cell2) {
    vector<CNonTerminal> N1 = getNonTerminals(cell1);
    vector<CNonTerminal> N2 = getNonTerminals(cell2);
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

Table CYK(const Grammar& grammar, const Word& word) {
    size_t tableSize = word.size();
    Table table(tableSize, vector<Cell>(tableSize));

    // initialize the first column
    size_t row = 0;
    for(auto w : word) {
        vector<CNonTerminal> nonTerminals = findRules(grammar, {w});
        for(auto N : nonTerminals) {
            table[row][0].insert({N, CNonTerminalData()});
        }
        row++;
    }

    // fill the table
    for(size_t i = 1; i < tableSize; ++i) {
        for(size_t j = 0; j < tableSize - i; ++j) {
            cout << "Column " << i << " :";
            for(size_t k = 0; k < i; ++k) {
                // TODO
                int x1 = j, y1 = k, x2 = j+k+1, y2 = i-k-1;
                // 1) return a vector of possible pairs => cartesian product
                vector<vector<CNonTerminal>> pairs = cart_prod(table[x1][y1], table[x2][y2]);
                // 2) for each pair find rule => if found then cell(first coord, N1, N2) else empty cell
                for(const auto& p : pairs) {
                    vector<Symbol> symbol = {};
                    for(const auto& N : p) { 
                        cout << " " << N; // FIXME debug only
                        symbol.emplace_back(N.nonTerminal); 
                    } cout << " |";
                    vector<CNonTerminal> nonTerminals = findRules(grammar, symbol);
                    for(auto N : nonTerminals) {
                        table[j][i].insert({N, CNonTerminalData(j, i, p[0], p[1])});
                    }
                }
            }
            cout << endl;
        }
    }
    printTable(table);
    return table;
}

vector<size_t> backTracing(const Grammar& grammar, const Table& table) {
    auto endCell = table[0][table.size()-1];
    CNonTerminal initSymbol;
    for(const auto& n : endCell) {
        if(n.first.nonTerminal == grammar.m_InitialSymbol) {
            initSymbol = n.first;
        }
    }

    if (initSymbol.ruleIndex == -1) { return {}; }

    vector<size_t> path = {initSymbol.ruleIndex};
    stack<size_t> s;
    // s.push(endCell[])
    return {};
}

std::vector<size_t> trace(const Grammar& grammar, const Word& word) {
    // TODO check empty word
    // CYK
    Table table = CYK(grammar, word);
    // implement backtracing
    // generated rules should be a kind of a tree => recursion
    vector<size_t> path = backTracing(grammar, table);

    if(path.empty()) cout << "NOT found!" << endl;
    else cout << "found!" << endl;

    return path;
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

