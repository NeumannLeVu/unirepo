#ifndef __PROGTEST__

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <list>
#include <deque>
#include <algorithm>
#include <utility>
#include <cassert>
using namespace std;
#endif /* __PROGTEST__ */

class CArmyNotSpecified
{
  public:
    explicit CArmyNotSpecified(const string &err) : m_err(err) {}
    friend ostream &operator<<(ostream &os,const CArmyNotSpecified &e)
    {
      return os << e.m_err;
    }
  private:
    string m_err;
};

class CSamePact
{
  public:
    explicit CSamePact(const string &err) : m_err(err) {}
    friend ostream &operator<<(ostream &os,const CSamePact &e)
    {
      return os << e.m_err;
    }
  private:
    string m_err;
};

class CArmy
{
  public:
    //default constructor
    void Update(const string &name, int cnt);
    void Treat(const string &name1, const string &name2, bool status);
    int Compare(const string &name1, const string &name2) const;
  private:
    map<string,int> m_army;
    map<string,set<string>> m_pacts;
    int retCnt(const string &name) const;
};

void CArmy::Update(const string &name, int cnt)
{
  if (m_army.find(name) != m_army.end())
    m_army[name] = cnt;
  else
    m_army.emplace(name,cnt);
  m_pacts[name].insert(name);
}

void CArmy::Treat(const string &name1, const string &name2, bool status)
{
  if (status)
  {
    for (auto &army : m_pacts[name1])
    {
      m_pacts[army].insert(name2);
      m_pacts[name2].insert(army);
    }
  }
  else
  {
    for (auto &army : m_pacts[name1])
    {
      m_pacts[army].erase(name2);
      m_pacts[name2].erase(army);
    }
  }
}

int CArmy::Compare(const string &name1, const string &name2) const
{
  if (m_pacts.at(name1).find(name2) != m_pacts.at(name1).end())
    throw CSamePact("CSamePact");
  int cnt1 = retCnt(name1), cnt2 = retCnt(name2);
  return cnt1 - cnt2;
}

int CArmy::retCnt(const string &name) const
{
  int res = 0; string army;
  set<string> visited;
  std::queue<string> queue;

  queue.push(name);
  visited.insert(name);
  while (!queue.empty())
  {
    army = queue.front(); queue.pop();
    if (m_army.find(army) == m_army.end())
      throw CArmyNotSpecified("CArmyNotSpecified");
    res += m_army.at(army);

    for (auto friends : m_pacts.at(army))
    {
      if (!visited.count(friends))
      {
        visited.insert(friends);
        queue.push(friends);
      }
    }
  }
  return res;
}

#ifndef __PROGTEST__
int main()
{
  CArmy x;
  x.Update("A", 1500);
  x.Update("B", 1500);
  x.Update("C", 2000);
  x.Update("D", 1000);

  cout << x.Compare("A", "B") << endl; //0
  assert(x.Compare("A","B")==0);
  cout << x.Compare("C", "D") << endl; //1000
  assert(x.Compare("C","D")==1000);
  cout << x.Compare("A", "C") << endl; //-500
  assert(x.Compare("A","C")==-500);

  x.Treat("A", "B", true);
  x.Treat("C", "D", true);

  cout << x.Compare("A", "C") << endl; //0
  assert(x.Compare("A","C")==0);

  try
  {
    x.Compare("A", "E");
  }
  catch(const CArmyNotSpecified &err)
  {
    cout << "CArmyNotSpecified" << endl;
  }

  x.Update("E", 100);
  x.Treat("E", "B", true);

  try
  {
    x.Compare("A", "E");
  }
  catch(const CSamePact &err)
  {
    cout << "CSamePact" << endl;
  }

  x.Update("F", 2500);
  x.Treat("A", "F", true);

  cout << x.Compare("A", "C") << endl; //2600
  assert(x.Compare("A","C")==2600);

  x.Treat("A", "B", false);
  cout << x.Compare("A", "B") << endl; //2400
  assert(x.Compare("A","B")==2400);

  x.Treat("A", "B", true);
  x.Treat("A", "B", true);

  try
  {
    x.Compare("A", "B");
  }
  catch(const CSamePact &err)
  {
    cout << "CSamePact" << endl;
  }

  x.Treat("B", "F", true);
  x.Treat("D", "G", true);
  try
  {
    x.Compare("F", "C");
  }
  catch(const CArmyNotSpecified &err)
  {
    cout << "CArmyNotSpecified" << endl;
  }

  x.Update("G", 3300);
  cout << x.Compare("F", "C") << endl; //-700
  assert(x.Compare("F","C")==-700);

  x.Treat("A", "B", false);
  x.Treat("F", "A", false);
  x.Update("A", 340);
  cout << x.Compare("A", "B") << endl; // -3760
  assert(x.Compare("A","B")==-3760);
}
#endif /* __PROGTEST__ */
