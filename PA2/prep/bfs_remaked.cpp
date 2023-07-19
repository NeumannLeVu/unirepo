#include <iostream>
#include <list>
#include <queue>
#include <set>
#include <map>
#include <sstream>

using namespace std;

// src: https://www.youtube.com/watch?v=v78tWnjklio

class CGraph
{
  private:
    map<int, set<int>> m_graph;
  public:
    CGraph() = default;
    void addEdge(int name, int vertex);
    void addEdges(int name, set<int> vertexes);
    set<int> BFS(int start);
    set<int> shortestWay(int start, int end);
};

void CGraph::addEdge(int name, int vertex)
{
  m_graph[name].insert(vertex);
}

void CGraph::addEdges(int name, set<int> vertexes)
{
  m_graph[name] = vertexes;
}

set<int> CGraph::BFS(int start)
{
  queue<int> levels;
  set<int> visited;

  levels.push(start);
  while(!levels.empty())
  {
    start = levels.front();
    levels.pop();
    visited.insert(start);

    std::cout << "adjacent vertex of vertex: " << start << std::endl;
    for (auto it = begin(m_graph[start]); it != end(m_graph[start]); ++it)
    {
      if (visited.insert(*it).second)
      {
        std::cout << "visit and enqueue " << *it << std::endl;
        levels.push(*it);
      }
    }
  }
  return visited;
}

void print (const set<int> &s)
{
  std::cout << "set: {";
  for (auto &it : s)
  {
    std::cout << it << ", ";
  }
  std::cout << "}" << std::endl;
}

int main ()
{
  CGraph g;
  
  g.addEdges(0,{0,1,4,5});
  g.addEdges(1,{1,0,2,7});
  g.addEdges(2,{2,1,3,5,7});
  g.addEdges(3,{3,2,7});
  g.addEdges(4,{4,0,5,6});
  g.addEdges(5,{5,0,2,4,6});
  g.addEdges(6,{6,4,5,7});
  g.addEdges(7,{7,1,2,3,6});

  set<int> s = g.BFS(0);
  print (s);

  return EXIT_SUCCESS;
}
