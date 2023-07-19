#include <iostream>
#include <list>
#include <vector>

// src: https://www.youtube.com/watch?v=v78tWnjklio

class CGraph
{
  private:
    int m_vertexNum;
    std::list<int> * m_adj;

  public:
    CGraph(int vertex);

    void addEdge(int v, int w);

    void BFS(int s);
};

CGraph::CGraph(int vertex)
{
  m_vertexNum = vertex;
  m_adj = new std::list<int>[vertex];
}

void CGraph::addEdge(int vertex, int value)
{
  m_adj[vertex].push_back(value);
}

void CGraph::BFS(int start)
{
  std::vector<bool> visited(m_vertexNum,false);
  std::list<int> queue;

  visited.at(start) = true;
  queue.push_back(start);

  for (;!queue.empty();)
  {
    start = queue.front();
    queue.pop_front();

    std::cout << "adjacent vertex of vertex " << start << std::endl;
    for (auto it = begin(m_adj[start]); it != end(m_adj[start]); ++it)
    {
      if (!visited.at(*it))
      {
        std::cout << "visit and enqueue " << *it << std::endl;
        visited.at(*it) = true;
        queue.push_back(*it);
      }
    }
  }
}

int main ()
{
  CGraph g(6);

  g.addEdge(0,1);
  g.addEdge(0,2);
  g.addEdge(1,0);
  g.addEdge(1,3);
  g.addEdge(1,4);
  g.addEdge(2,0);
  g.addEdge(2,4);
  g.addEdge(3,1);
  g.addEdge(3,4);
  g.addEdge(3,5);
  g.addEdge(4,1);
  g.addEdge(4,2);
  g.addEdge(4,3);
  g.addEdge(4,5);
  g.addEdge(5,3);
  g.addEdge(5,4);

  g.BFS(0);

  return EXIT_SUCCESS;
}
