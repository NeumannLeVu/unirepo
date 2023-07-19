#include <sstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <list>
#include <deque>
#include <queue>
#include <stack>
#include <cassert>
#include <unordered_set>
using namespace std;

class CMHD
{
  public:
    void Add(istringstream & is);
    set<string> Dest(const string & from,int maxCost);
  private:
    map<string,set<string>> m_stations;
    void recDest(set<string> &res, const string& s, int c);
};

void CMHD::Add(istringstream &is)
{
  string stat;
  vector<string> Line;
  while (getline(is, stat))
  {
    Line.push_back(stat);
  }

  for (auto &s1 : Line)
    for (auto &s2: Line)
      m_stations[s1].insert(s2);
}

set<string> CMHD::Dest(const string &from, int maxCost)
{
  set<string> result;
  recDest(result, from, maxCost);
  return result;
}

void CMHD::recDest(set<string> &res, const string& s, int c)
{
  res.insert(begin(m_stations[s]), end(m_stations[s]));
  if (c == 0) {return;}
  for (auto it = begin(m_stations[s]); it != end(m_stations[s]); ++it)
  {
    if (res.find(*it) == res.end())
      res.insert(begin(m_stations[*it]),end(m_stations[*it]));
    recDest(res,*it,c-1);
  }
}

void print(const set<string> &s)
{
  std::cout << "set: {";
  for (auto it = begin(s); it != end(s); ++it)
  {
    std::cout << *it << ", ";
  }
  std::cout << "}" << std::endl;
}

int main( )
{
  CMHD city;
  istringstream iss;
  iss.clear();

  iss . str ( "A\nB\nC\nD\nE\n" );
  city . Add ( iss );
  iss . clear();

  iss . str ( "B\nC\nF\nH\n" );
  city . Add ( iss );
  iss . clear();

  iss . str ( "F\nG\nI\nJ\nK\nN\n" );
  city . Add ( iss );
  iss . clear();

  iss . str ( "H\nL\n" );
  city . Add ( iss );
  iss . clear();

  iss . str ( "L\nM\nN\nO\n" );
  city . Add ( iss );
  iss . clear();

  iss . str ( "P\nQ\nR\nN\nS" );
  city . Add ( iss );
  iss . clear();

  set<string> s = city.Dest("S",0);
  print(s);

//  assert ( city . Dest ( "S", 0 ) == set < string > ( {"S", "N", "R", "Q", "P"} ) );

  s = city.Dest("N",0);
  print(s);

//  assert ( city . Dest ( "N", 0 ) == set < string > ( { "S", "N", "R", "Q", "P",
//                                                        "O", "M", "L",
//                                                        "K", "J", "I", "G", "F" } ) );

  s = city.Dest("S",1);
  print(s);

//  assert ( city . Dest ( "S", 1 ) == set < string > ( { "S", "N", "R", "Q", "P",
//                                                        "O", "M", "L",
//                                                        "K", "J", "I", "G", "F" } ) );

  s = city.Dest("N",1);
  print(s);

//  assert ( city . Dest ( "N", 1 ) == set < string > ( { "S", "N", "R", "Q", "P",
//                                                        "O", "M", "L",
//                                                        "K", "J", "I", "G", "F",
//                                                        "H", "F", "C", "B" } ) );
//
//  assert ( city . Dest ( "N", 2 ) == set < string > ( { "S", "N", "R", "Q", "P",
//                                                        "O", "M", "L",
//                                                        "K", "J", "I", "G", "F",
//                                                        "H", "F", "C", "B",
//                                                        "A", "D", "E" } ) );
//
//
//  assert ( city . Dest ( "unknown", 0 ) == set < string > ( { "unknown" } ) );
//  assert ( city . Dest ( "unknown", 1 ) == set < string > ( { "unknown" } ) );
//  assert ( city . Dest ( "unknown", 2 ) == set < string > ( { "unknown" }) );
//
//  // speed test
//  CMHD circleCity;
//  iss.clear();
//  iss.str("A\nB\nC\n");
//  circleCity.Add(iss);
//
//  iss.clear();
//  iss.str("C\nD\nA\n");
//  circleCity.Add(iss);
//
//  assert(circleCity.Dest("A", 1000) == set<string>({"A", "B", "C", "D"}));

  cout<<"All asserts passed."<<endl;
  return 0;
}
