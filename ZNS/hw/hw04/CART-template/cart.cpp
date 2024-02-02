//-------------------------------------------------------------------------
//
//  BI-ZNS: Šablona pro úlohu č.4 - CART
//  (c) 2021 Ladislava Smítková Janků <ladislava.smitkova@fit.cvut.cz>
//
//-------------------------------------------------------------------------

#include "cart.h"
#include <bits/stdc++.h>

using namespace std;

vector<string> features;
vector<vector<string>> values;
vector<vector<string>> rows;

bool verbose = true;

bool meetsTheConditions(const vector<string> &row, const map<string, string> &conditions){
    for(int i = 0; i < row.size() - 1; ++i)
        if(conditions.count(features[i]))
            if(conditions.at(features[i]) != row[i]) return false;
    return true;
}


double getGini(const map<string, string> &conditions, size_t featIdx) {
    if (conditions.count(features[featIdx]))
        throw string("Sestavuji index pro feature, jejíž hodnotu mám ale jako podmínku.");

    double gini = 0;

    for (const auto &v : values[featIdx]) {
        double rowsCond = 0, yes = 0, no = 0;

        for (auto r : rows)
            if (meetsTheConditions(r, conditions)) {
                ++rowsCond;
                if (r[featIdx] == v)
                    r.back() == "1" ? ++yes : ++no;
            }

        if (yes > 0 || no > 0) {
            double index = 1 - pow(yes / (yes + no), 2) - pow(no / (yes + no), 2);
            gini += index * (yes + no) / rowsCond;
        }
    }
    return gini;
}

TNode *createTree(const map<string, string> &conditions) {
    if (verbose) printf("Vytvářím rozhodovací strom...\n");
    int yes = 0, no = 0;
    for (auto r : rows) {
        if (meetsTheConditions(r, conditions)) {
            r.back() == "1" ? ++yes : ++no;
        }
    }

    if (yes == 0) {
        if (no == 0) 
            throw string("Nelze tvořit strom: yes==0 && no==0");
        return new TLeaf(false);
    }

    if (no == 0) {
        return new TLeaf(true);
    }

    // create parent node
    double min = DBL_MAX, winner = -1;
    
    for (size_t f = 0; f < values.size(); ++f) {
        if (!conditions.count(features[f])) {
            double gini = getGini(conditions, f);
            if (gini < min) {
                min = gini;
                winner = f;
            }
        }
    }

    if (winner < 0)
        throw string("No winner");

    auto leftConditions = conditions;
    leftConditions[features[winner]] = values[winner][0];
    TNode *left = createTree(leftConditions);

    auto rightConditions = conditions;
    rightConditions[features[winner]] = values[winner][1];
    TNode *right = createTree(rightConditions);

    // podle feature winner se bude rozhodovat pro vetev left nebo right
    return new TParent(winner, left, right);
}

TNode *cart() {
    map<string, string> conditions = {};
    return createTree(conditions);
}
