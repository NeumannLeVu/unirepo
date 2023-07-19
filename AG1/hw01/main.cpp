#ifndef __PROGTEST__
#include <cassert>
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

using Place = size_t;

struct Map {
  size_t places;
  Place start, end;
  std::vector<std::pair<Place, Place>> connections;
  std::vector<std::vector<Place>> items;
};

template < typename F, typename S >
struct std::hash<std::pair<F, S>> {
  std::size_t operator () (const std::pair<F, S> &p) const noexcept {
    // something like boost::combine would be much better
    return std::hash<F>()(p.first) ^ (std::hash<S>()(p.second) << 1);
  }
};

#endif
using ItemArr = std::vector<std::vector<Place>>;
using Graph = std::unordered_map<Place,std::unordered_set<Place>>;
using Edges = std::vector<std::pair<Place, Place>>;

struct Vertex {
  Place name;
  int stage = 0;
  bool operator< (const Vertex &v) const {
    return this->name == v.name ? this->stage < v.stage
                                : this->name < v.name;
  }
};

// check if an item have no vertex
bool emptyItem(const ItemArr &itemArr) {
  for (auto item : itemArr)
    if (item.empty()) return true;
  return false;
}

Graph constructGraph(const Edges &c) {
  Graph paths;
  for (auto edge : c) {
      paths[edge.first].insert(edge.second);
      paths[edge.second].insert(edge.first);
  }
  return paths;
}

void printGraph(const Graph &g) {
  for (auto edge : g)
    for (auto vertex : edge.second)
      std::cout << edge.first << " - " << vertex << std::endl;
}

// initialize vertex stage by item position
// basically 2^position
int initStage(int exp) {
  int res = 1;
  for (int i = 0; i < exp; ++i)
    res *= 2;
  return res;
}

// find all vertexes with items and update their stages
std::map<Place,int> vertexesWithItems(const ItemArr &itemArr,
                                      const Graph &g) {
  std::map<Place,int> arr;
  int position = 0;

  for (auto item : itemArr) {
    for (auto vertex : item)
      // update vertex stage
      arr[vertex] = arr[vertex] | initStage(position);
    ++position;
  }
  return arr;
}

void printItemVertexes(const std::map<Place,int> &arr) {
  for (auto item : arr)
    std::cout << "Vertex: " << item.first << " - stage: " << item.second << std::endl;
}

// reconstruct the path from the target to the source
// by using vertex predecessor until the source vertex
std::list<Place> reconstructPath(const std::map<Vertex,Vertex> &visited,
                                 const Vertex &src, const Vertex &tar) {
  std::list<Place> path;
  Vertex v = tar;

  while (v.name != src.name || v.stage != src.stage) {
    path.push_front(v.name);
    v = visited.at(v);
  }
  path.push_front(src.name);
  return path;
}

// find the shortest path using the BFS algorithm
// collect all group items using modified graph of stages,
// where each group item has its own graph(stage)
std::list<Place> pathReturn (Place source, Place target, int finalStage,
                             const Graph &g, const std::map<Place,int> &arr) {
  // store visited vertexes and their predecessors
  std::map<Vertex,Vertex> visited;
  std::queue<Vertex> q;
  Vertex src = {source,0}, prev = {}, next = {}, tar = {target, finalStage}, v;
  // if the source contains items, increase its stage
  if (arr.count(src.name)) src.stage = arr.at(src.name);

  // BFS algorithm
  q.push(src);
  visited.insert({src,prev});

  while (!q.empty()) {
    v = q.front(); // std::cout << "vertex: " << v.name << ", stage:" << v.stage << ", prev: " << prev.name << ", stage: " << prev.stage << std::endl;
    q.pop();
    // stop searching if the target and its finalStage is found
    if (v.name == target && v.stage == finalStage) {
      visited.insert({tar,prev}); // tar = v;
      break;
    }
    for (auto vertex : g.at(v.name)) {
      // update the next vertex stage
      arr.count(vertex) ? next.stage = v.stage | arr.at(vertex)
                        : next.stage = v.stage;
      // v is now predecessor of its next vertexes // std::cout << "next: " << vertex << ", stage: " << next.stage << " v-stage: " << v.stage << std::endl;
      prev = v;
      next = {vertex, next.stage};
      if (!visited.count(next)) {
        visited.insert({next, prev});
        q.push(next);
      }
    }
  }
  // if the {target,final stage} is not found
  // return no path (empty)
  if (!visited.count({target, finalStage})) return {};
  return reconstructPath(visited, src, tar);
}

void printPath(std::list <Place> p) {
  if (p.empty()) { std::cout << "No path founded\n"; return; }
  std::cout << "Path: ";
  for (auto v : p)
    std::cout << " " << v;
  std::cout << std::endl;
}

// TODO - find the shortest path in the maze
//  + collect at least one item from each group of items
std::list<Place> find_path(const Map &map) {
  // if an item have no vertex return no path (empty)
  if (emptyItem(map.items)) return {};

  // construct the graph
  Graph paths = constructGraph(map.connections); // printGraph(paths);

  // collect all item vertexes (name, stage)
  std::map<Place,int> itemVertexes = vertexesWithItems(map.items,paths); // printItemVertexes(itemVertexes);

  // if target == source that contains all items return source
  if (map.start == map.end && itemVertexes.count(map.start) == map.items.size()) return {map.start};
  // if the target or the source has no connection return
  if (!paths.count(map.end) || !paths.count(map.start)) { return {}; }

  // return the path using BFS
  int finalStage = 0;
  if (!map.items.empty()) {finalStage = initStage(map.items.size()) - 1;}
  return pathReturn(map.start, map.end, finalStage, paths, itemVertexes); // printPath(shortestPath);
}

#ifndef __PROGTEST__

using TestCase = std::pair<size_t, Map>;

// Class template argument deduction exists since C++17 :-)
const std::array examples = {
  TestCase{ 1, Map{ 2, 0, 0,
    { { 0, 1 } },
    { { 0 } }
  }},
  TestCase{ 3, Map{ 2, 0, 0,
    { { 0, 1 } },
    { { 1 } }
  }},
  TestCase{ 3, Map{ 4, 0, 1,
    { { 0, 2 }, { 2, 3 }, { 0, 3 }, { 3, 1 } },
    {}
  }},
  TestCase{ 4, Map{ 4, 0, 1,
    { { 0, 2 }, { 2, 3 }, { 0, 3 }, { 3, 1 } },
    { { 2 } }
  }},
  TestCase{ 0, Map{ 4, 0, 1,
    { { 0, 2 }, { 2, 3 }, { 0, 3 }, { 3, 1 } },
    { { 2 }, {} }
  }},
  TestCase {1, Map{3, 0, 0, {},{{0}}}}, // tricky one
};

int main() {
  int fail = 0;
  for (size_t i = 0; i < examples.size(); i++) {
    auto sol = find_path(examples[i].second);
    if (sol.size() != examples[i].first) {
      std::cout << "Wrong answer for map " << i << std::endl;
      fail++;
    }
  }

  if (fail) std::cout << "Failed " << fail << " tests" << std::endl;
  else std::cout << "All tests completed" << std::endl;

  // debugging purpose:
//  std::cout << "---test---\ntesting stages\n";
//  find_path (Map{5, 0, 4, {{ 0, 1 }, { 1, 2 }, { 2, 3 }, { 4, 1 }}, {{ 2 }, { 3 }}}); // 0 1 2 3 2 1 4
//
//  std::cout << "---test---\ntesting isolated item vertexes\n";
//  find_path (Map{5, 0, 4, {{ 0, 1 }, { 1, 2 }, { 4, 1 }}, {{ 2 }, { 3 }}}); // no path
//
//  std::cout << "---test---\ntesting different components\n"; // 0 1 2 1 4
//  find_path (Map{5, 0, 4, {{ 0, 1 }, { 1, 2 }, { 4, 1 }}, {{ 2 }}});
//
//  std::cout << "---test---\ntesting different components with no item vertexes\n"; // 0 1 4
//  find_path (Map{5, 0, 4, {{ 0, 1 }, { 1, 2 }, { 4, 1 }},{}});
//
//  std::cout << "---test---\ntesting multiple item vertexes\n"; // 0 1 2 1 4
//  find_path (Map{5, 0, 4, {{ 0, 1 }, { 1, 2 }, { 4, 1 }},{{2},{2}}});
//
//  std::cout << "---test---\ntesting multiple item vertexes 2\n"; // 0 1 2 1 4
//  find_path (Map{5, 0, 4, {{ 0, 1 }, { 1, 2 }, { 2, 3 }, { 4, 1 }},{{2,3},{1,2,4},{4}}});

  return 0;
}

#endif
