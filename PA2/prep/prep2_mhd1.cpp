#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <vector>
#include <list>
#include <deque>
#include <queue>
#include <stack>
using namespace std;

class CTrain{
  public:
    //default constructor
    //default destructor
    //Add
    void Add(istringstream & is);
    //Dest
    set<string> Dest(const string & from, int maxCost);
    // Dest pres BFS
    set<string> BFS(const string &from, int maxCost);

    void printout(const std::set<std::string> &s);
  private:
    map <std::string,set<std::string>> m_stations;
};

void CTrain::Add(istringstream &is)
{
  std::string stat1, stat2;
  getline(is, stat1);
  m_stations[stat1];
  while (getline(is, stat2))
  {
    m_stations[stat1].insert(stat2);
    m_stations[stat2].insert(stat1);
    stat1 = stat2;
  }
}

set<std::string> CTrain::BFS(const string &from, int maxCost)
{
  std::queue<std::pair<std::string,int>> queue;
  std::set<std::string> visited;
  queue.emplace(from,0); // queue.push(std::pair<std::string,int>(from,0));
  visited.insert(from);

  while(!queue.empty())
  {
    std::pair<std::string,int> curr = queue.front(); queue.pop();
    // std::cout << "current: " << curr.first << ", " << curr.second << std::endl;
    for(auto & note:m_stations[std::string(curr.first)])
    {
      if(visited.count(note) == 0)
      {
        if(curr.second + 1 < maxCost)
          queue.emplace(note, curr.second + 1); // queue.push(std::make_pair(note, curr.second + 1));
        visited.insert(note);
      }
    }
  }
  return visited;
}

set<std::string> CTrain::Dest(const string &from, int maxCost)
{
  set<std::string> res, subRes;
  res.insert(from);
  if (maxCost == 0) {return res;}
  for (auto it = begin(m_stations[from]); it != end(m_stations[from]);++it)
  {
    if (res.find(*it) == res.end())
    {
      subRes = Dest(*it, maxCost - 1);
      res.insert(subRes.begin(),subRes.end());
    }
  }
  return res;
}

void CTrain::printout(const set<std::string> &s)
{
  std::cout << "set { ";
  for (auto it = s.begin(); it != s.end(); ++it)
    std::cout << *it << ", ";
  std::cout << "}" << std::endl;
}

int main ()
{
  CTrain t0;
  istringstream iss;
  iss . clear ();
  iss . str ("Forest Hill\nNational Museum\nWhite City\nChina Town\nWembley\nNew Cross\n");
  t0 . Add ( iss );
  iss . clear ();
  iss . str ("Lady Palace\nKings Cross\nOldTown\nNew Cross\nNew Aley\n");
  t0 . Add ( iss );
  iss . clear ();
  iss . str ("ZOO\nChina Town\nKings Cross\nFantom Bridge\n");
  t0 . Add ( iss );


  set<string> s = (t0.Dest("National Museum", 1));
  /*Forest Hill
    National Museum
    White City*/
  t0.printout(s);

  s = (t0.BFS("National Museum", 1));
  t0.printout(s);

  //  set<string> t = (t0.Dest("China Town", 0));
  //  /*China Town*/
  //  t0.printout(t);
  //
  set<string> u = (t0.Dest("China Town", 2));
  /*China Town
    Fantom Bridge
    Kings Cross
    Lady Palace
    National Museum
    New Cross
    Old Town
    Wembley
    White City
    ZOO*/
  t0.printout(u);

  u = (t0.BFS("China Town", 2));
  t0.printout(u);

  //
  //  set<string> v = (t0.Dest("ZOO", 2));
  //  /*China Town
  //    Kings Cross
  //    Wembley
  //    White City
  //    ZOO*/
  //  t0.printout(v);
}

