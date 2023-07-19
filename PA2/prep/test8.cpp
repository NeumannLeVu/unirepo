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
    CDelivery &addConn (const string &from,
                        const string &to);
    map<string,list<string>> serveCustomers (const set<string> &customers,
                                             const set<string> &depots) const;
  private:
    map<string,set<string>> m_paths;
    list<string> findPath (const string &customer,
                           const set<string> &depots) const;
};

CDelivery &CDelivery::addConn(const string &from,
                              const string &to)
{
  m_paths[from].insert(to);
  return *this;
}

map<string,list<string>> CDelivery::serveCustomers(const set<string> &customers,
                                                   const set<string> &depots) const
{
  map<string,list<string>> allPaths;
  for (auto &customer : customers)
  {
    allPaths[customer] = findPath(customer,depots);
  }
  return allPaths;
}

list<string> CDelivery::findPath(const string &customer,
                                 const set<string> &depots) const
{
  list<string> shortestPath, prevPath;
  map<string,string> prevStat;
  set<string> visited;
  queue<string> queue;
  string start, dest;
  bool isFirst = true;

  for (auto &station : depots)
  {
    prevPath.clear();
    visited.clear();
    dest = station;
    if (station == customer)
    {
      shortestPath.push_back(station);
      return shortestPath;
    }
//    cout << "DEPOT: " << station << ", CUSTOMER: " << customer << endl;

    queue.push(station);
    visited.insert(station);
    while (not queue.empty())
    {
      start = queue.front();
      queue.pop();

      if (start == customer)
      {
        for (string prev = customer; prev != dest; prev = prevStat[prev])
          prevPath.push_back(prev);
        prevPath.push_back(dest);
//        cout << "huf: ";
//        for (auto &s : prevPath)
//          cout << " " << s;
//        cout << endl;
        prevPath.reverse();

        if (isFirst)
        {
          isFirst = false;
          shortestPath = prevPath;
          break;
        }
        else
        {
          if (prevPath.size() < shortestPath.size())
          {
            shortestPath = prevPath;
            break;
          }
        }
      }

      for (auto &next : m_paths.at(start))
      {
        if (visited.count(next) == 0)
        {
          queue.push(next);
          visited.insert(next);
          prevStat[next] = start;
        }
      }
    }
  }
  return shortestPath;
}

ostream &operator<< (ostream &os,
                     const map<string, list<string>> &r)
{
  cout << "all paths: " << endl;
  for (auto &s : r)
  {
    cout << "start: " << s.first << " - ";
    for (auto &ss : s.second)
      cout << ss << " ";
    cout << endl;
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

  r = t0.serveCustomers(set<string>{"Berlin", "Gyor"}, set<string>{"Essen", "Dallas" ,"Helsinki"});
  assert ( r == (map<string, list<string>>{ {"Berlin", {"Essen", "Austin", "Berlin"}}, {"Gyor", {"Helsinki", "Frankfurt", "Gyor"}} }) );

  r = t0.serveCustomers(set<string>{"Austin", "Gyor", "Chicago"}, set<string>{"Austin", "Dallas"});
  assert ( r == (map<string, list<string>>{ {"Austin", {"Austin"}}, {"Chicago", { }}, {"Gyor", { }} }) );
  t0.addConn("Chicago", "Helsinki");

  r = t0.serveCustomers(set<string>{"Austin", "Gyor", "Chicago"}, set<string>{"Austin", "Dallas"});
  assert ( r == (map<string, list<string>>{ {"Austin", {"Austin"}}, {"Chicago", { }}, {"Gyor", { }} }) );
  t0.addConn("Berlin", "Chicago");

  r = t0.serveCustomers(set<string>{"Austin", "Gyor", "Chicago"}, set<string>{"Austin", "Dallas"});
  assert ( r == (map<string, list<string>>{ {"Austin", {"Austin"}}, {"Chicago", {"Austin", "Berlin", "Chicago"}}, {"Gyor", {"Austin", "Berlin", "Chicago", "Helsinki", "Frankfurt", "Gyor"}} }) );
  t0.addConn("Essen", "Frankfurt");

  r = t0.serveCustomers(set<string>{"Austin", "Gyor", "Chicago"}, set<string>{"Austin", "Dallas"});
  assert ( r == (map<string, list<string>>{ {"Austin", {"Austin"}}, {"Chicago", {"Austin", "Berlin", "Chicago"}}, {"Gyor", {"Dallas", "Essen", "Frankfurt", "Gyor"}} }) );

  r = t0.serveCustomers(set<string>{}, set<string>{});
  return EXIT_SUCCESS;
}
