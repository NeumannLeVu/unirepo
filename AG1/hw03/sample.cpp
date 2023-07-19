#ifndef __PROGTEST__
#include <cassert>
#include <cstdint>
#include <iostream>
#include <memory>
#include <limits>
#include <optional>
#include <algorithm>
#include <bitset>
#include <list>
#include <array>
#include <vector>
#include <deque>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <stack>
#include <queue>
#include <random>

using ChristmasTree = size_t;

struct TreeProblem {
  int max_group_size;
  std::vector<uint64_t> gifts;
  std::vector<std::pair<ChristmasTree, ChristmasTree>> connections;
};

#endif

using Graph = std::unordered_map<ChristmasTree, std::unordered_set<ChristmasTree>>;
using Connections = std::vector<std::pair<ChristmasTree, ChristmasTree>>;
using Cache = std::map<std::pair<ChristmasTree, bool>, uint64_t>;

class CSolution {
  public:
    Graph m_g;
    const TreeProblem &m_t;
    Cache m_cache;
    CSolution(const TreeProblem &t)
    : m_t (t) {
      m_g = transformGraph(t.connections);
    }

    Graph transformGraph(const Connections &edges) {
      Graph g;
      for(auto e : edges) {
        g[e.first].insert(e.second);
        g[e.second].insert(e.first);
      }
      return g;
    }

    uint64_t recursiveCovered(ChristmasTree ancestor,
                              bool isGuarded,
                              ChristmasTree vertex) {
      if(m_g.at(vertex).size() == 1) {
        if(isGuarded) {
          if(m_cache.count({vertex,isGuarded}) == 0) {
            m_cache[{vertex,isGuarded}] = m_t.gifts[vertex];
          }
          return m_cache[{vertex,isGuarded}];
        }
        else {
          return 0;
        }
      }

      uint64_t result = 0, nextGuarded, nextNotGuarded, res;
      if(!isGuarded) {
        for(auto v : m_g.at(vertex)) {
          if(v == ancestor)
            continue;
          if(m_cache.count({v,true}) == 0) {
            res = recursiveCovered(vertex, true, v);
            m_cache[{v,true}] = res;
          }
          if(m_cache.count({v,false}) == 0) {
            res = recursiveCovered(vertex, false, v);
            m_cache[{v,false}] = res;
          }
          m_cache[{v,true}] > m_cache[{v,false}] ? result += m_cache[{v,true}]
                                                 : result += m_cache[{v,false}];
        }
      }
      else {
        result = m_t.gifts[vertex];
        for(auto v : m_g.at(vertex)) {
          if(v == ancestor)
            continue;
          if(m_cache.count({v,false}) == 0) {
            res = recursiveCovered(vertex, false, v);
            m_cache[{v,false}] = res;
          }
          result += m_cache[{v,false}];
        }
      }
      return result;
    }

    uint64_t mostCovered(ChristmasTree vertex) {
      uint64_t guarded = m_t.gifts[vertex], notGuarded = 0, wg1, wg2;

      for(auto v : m_g.at(vertex))
        guarded += recursiveCovered(vertex, false, v);
//      std::cout << "RESULT WITH GUARDS ON VERTEX 0: " << guarded << std::endl;
      for(auto v :m_g.at(vertex)) {
        wg1 = recursiveCovered(vertex, false, v);
        wg2 = recursiveCovered(vertex, true, v);
        wg1 > wg2 ? notGuarded += wg1 : notGuarded += wg2;
      }
//      std::cout << "RESULT WITHOUT GUARDS ON VERTEX 0: " << notGuarded << std::endl;
      return guarded > notGuarded ? guarded : notGuarded;
    }
};


uint64_t solve(const TreeProblem &t) {
  // TODO implement
  CSolution s(t);
  auto result = s.mostCovered(0);
//  std::cout << "RESULT: " << result << std::endl;
  return result;
}

#ifndef __PROGTEST__

using TestCase = std::pair<uint64_t, TreeProblem>;

const std::vector<TestCase> BASIC_TESTS = {
  { 3, { 1, { 1, 1, 1, 2 }, { {0,3}, {1,3}, {2,3} }}},
  { 4, { 1, { 1, 1, 1, 4 }, { {0,3}, {1,3}, {2,3} }}},
  { 57, { 1, {
    17, 11, 5, 13, 8, 12, 7, 4, 2, 8,
  }, {
    {1, 4}, {6, 1}, {2, 1}, {3, 8}, {8, 0}, {6, 0}, {5, 6}, {7, 2}, {0, 9},
  }}},
  { 85, { 1, {
    10, 16, 13, 4, 19, 8, 18, 17, 18, 19, 10,
  }, {
    {9, 7}, {9, 6}, {10, 4}, {4, 9}, {7, 1}, {0, 2}, {9, 2}, {3, 8}, {2, 3}, {5, 4},
  }}},
  { 79, { 1, {
    8, 14, 11, 8, 1, 13, 9, 14, 15, 12, 1, 11,
  }, {
    {9, 1}, {1, 2}, {1, 4}, {5, 10}, {7, 8}, {3, 7}, {11, 3}, {11, 10}, {6, 8}, {0, 1}, {0, 3},
  }}},
  { 102, { 1, {
    15, 10, 18, 18, 3, 4, 18, 12, 6, 19, 9, 19, 10,
  }, {
    {10, 2}, {11, 10}, {6, 3}, {10, 8}, {5, 3}, {11, 1}, {9, 5}, {0, 4}, {12, 3}, {9, 7}, {11, 9}, {4, 12},
  }}},
  { 93, { 1, {
    1, 7, 6, 18, 15, 2, 14, 15, 18, 8, 15, 1, 5, 6,
  }, {
    {0, 13}, {6, 12}, {0, 12}, {7, 8}, {8, 3}, {12, 11}, {12, 1}, {10, 12}, {2, 6}, {6, 9}, {12, 7}, {0, 4}, {0, 5},
  }}},
};

const std::vector<TestCase> BONUS_TESTS = {
  { 3, { 2, { 1, 1, 1, 2 }, { {0,3}, {1,3}, {2,3} }}},
  { 5, { 2, { 1, 1, 1, 4 }, { {0,3}, {1,3}, {2,3} }}},
};

void test(const std::vector<TestCase>& T) {
  int i = 0;
  for (auto &[s, t] : T) {
    if (s != solve(t))
      std::cout << "Error in " << i << " (returned " << solve(t) << ")"<< std::endl;
    i++;
  }
  std::cout << "Finished" << std::endl;
}

int main() {
  test(BASIC_TESTS);
  // test(BONUS_TESTS);
}

#endif


