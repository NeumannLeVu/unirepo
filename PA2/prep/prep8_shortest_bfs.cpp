#include <sstream>
#include <string>
#include <list>
#include <vector>
#include <stack>
#include <queue>
#include <deque>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <algorithm>
#include <memory>
#include <cassert>
using namespace std;

class CDelivery
{
  public:
    CDelivery & addConn ( const string & from, const string & to );
    map<string, list<string>> serveCustomers ( const set<string> & customers, const set<string> & depots ) const;
  private:
    list<string> findPath(const string &customer,const set<string> &depots) const;
    map<string,set<string>> m_paths;
};

CDelivery & CDelivery::addConn ( const string & from, const string & to )
{
  m_paths[from].insert(to);
  return *this;
}

map<string,list<string>> CDelivery::serveCustomers ( const set<string> & customers, const set<string> & depots ) const
{
  map<string,list<string>> allShortestPaths;

  for (auto &it : customers)
    allShortestPaths[it] = findPath(it,depots);

  return allShortestPaths;
}

list<string> CDelivery::findPath(const string &customer, const set<string> &depots) const
{
  list<string> shortest, prevShortest;
  queue<string> queue;
  set<string> visited;
  map<string,string> prevPath;
  string start;
  bool isFirst = true;

  if (depots.count(customer))
  {
    shortest.push_back(customer);
    return shortest;
  }

  for (auto dest : depots)
  {
    visited.insert(dest);
    queue.push(dest);
    while (!queue.empty())
    {
      start = queue.front();
      queue.pop();
      for (auto &nextStat : m_paths.at(start))
      {
        if (not visited.count(nextStat))
        {
          prevPath[nextStat] = start;
          queue.push(nextStat);
          visited.insert(nextStat);
        }
        if (nextStat == customer)
        {
          for (auto prev = customer; prev != dest; prev = prevPath[prev])
            shortest.push_front(prev);
          shortest.push_front(dest);

          if (prevShortest.size() > shortest.size())
            prevShortest = shortest;

          if (isFirst)
          {
            isFirst = false;
            prevShortest = shortest;
          }
          shortest.clear();
          break;
        }
      }
    }
    visited.clear();
  }
  return prevShortest;
}

ostream &operator<<(ostream &os, map<string,list<string>> paths)
{
  os << "all shortest paths:\n";
  for (auto it = paths.begin(); it != paths.end(); ++it)
  {
    os << "start: ";
    for (auto &i : paths.at(it->first))
      os << i << " ";
    os << endl;
  }
  return os;
}

int main ()
{
  CDelivery t0;
  map<string, list<string>> r;
  t0.addConn("Austin", "Berlin");
  t0.addConn("Chicago", "Berlin");
  t0.addConn("Berlin", "Dallas");
  t0.addConn("Dallas", "Essen");
  t0.addConn("Essen", "Austin");
  t0.addConn("Frankfurt", "Gyor");
  t0.addConn("Gyor", "Helsinki");
  t0.addConn("Helsinki", "Frankfurt");

  r = t0.serveCustomers(set<string>{"Berlin", "Gyor"}, set<string>{"Essen", "Helsinki"});
  cout << r << endl;
  assert ( r == (map<string, list<string>>{ {"Berlin", {"Essen", "Austin", "Berlin"}}, {"Gyor", {"Helsinki", "Frankfurt", "Gyor"}} }) );

  r = t0.serveCustomers(set<string>{"Austin", "Gyor", "Chicago"}, set<string>{"Austin", "Dallas"});
  cout << r << endl;
  assert ( r == (map<string, list<string>>{ {"Austin", {"Austin"}}, {"Chicago", { }}, {"Gyor", { }} }) );
  t0.addConn("Chicago", "Helsinki");

  r = t0.serveCustomers(set<string>{"Austin", "Gyor", "Chicago"}, set<string>{"Austin", "Dallas"});
  cout << r << endl;
  assert ( r == (map<string, list<string>>{ {"Austin", {"Austin"}}, {"Chicago", { }}, {"Gyor", { }} }) );
  t0.addConn("Berlin", "Chicago");

  r = t0.serveCustomers(set<string>{"Austin", "Gyor", "Chicago"}, set<string>{"Austin", "Dallas"});
  cout << r << endl;
  assert ( r == (map<string, list<string>>{ {"Austin", {"Austin"}}, {"Chicago", {"Austin", "Berlin", "Chicago"}}, {"Gyor", {"Austin", "Berlin", "Chicago", "Helsinki", "Frankfurt", "Gyor"}} }) );
  t0.addConn("Essen", "Frankfurt");

  r = t0.serveCustomers(set<string>{"Austin", "Gyor", "Chicago"}, set<string>{"Austin", "Dallas"});
  cout << r << endl;
  assert ( r == (map<string, list<string>>{ {"Austin", {"Austin"}}, {"Chicago", {"Austin", "Berlin", "Chicago"}}, {"Gyor", {"Dallas", "Essen", "Frankfurt", "Gyor"}} }) );

  r = t0.serveCustomers(set<string>{}, set<string>{});
  cout << r << endl;
  return EXIT_SUCCESS;
}

