//  Naimplementujte systém pro evidenci letišť a cest mezi nimi.

//  Třída CAirport představuje letiště. Eviduje všechna letiště,
//  do kterých z něj vede přímý spoj.
//
//  Třída CFlighList představuje seznam letů. Obsahuje spojový
//  seznam všech letišť (v pořadí, ve kterém byly přidány).
//
//  Funkce bool Add(string a, string b) přidá nový let mezi letišti s názvy a a b.
//  Jestliže letiště s daným názvem neexistuje, vytvoře jej. Jestliže neexistovalo
//  ani jedno z letišť, považujte letiště s názvem a za dříve přidané. Jestliže oba
//  názvy jsou stejné nebo spoj mezi letišti již existuje, nic nevytvářejte a vraťte
//  false. Při úspěšném přidání letu vraťte true.

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <map>
#include <vector>

using namespace std;

class CFlightList
{
  public:
    CFlightList() = default;
    CFlightList(const CFlightList & src) = default;
    ~CFlightList() = default;
    bool Add (const string & a, const string & b) {}
    friend ostream & operator << (ostream & os, const CFlightList & src);
  private:
    struct CAirport
    {
      static const int MAXSIZE = 100;
      CAirport(string Nm_Name) : m_Name(Nm_Name), m_Nr(0), m_Next(NULL) {};
      CAirport * m_Next;
      string m_Name;
      int m_Nr;
      CAirport * m_Dest [MAXSIZE];
    };
    CAirport * m_List;
};

ostream & operator << (ostream & os, const CFlightList & src) {
  for (CFlightList::CAirport * tmp = src.m_List; tmp; tmp = tmp->m_Next) {
    os << tmp->m_Name << "[" << tmp->m_Nr << "]:";
    for (int i=0; i!=tmp->m_Nr; i++) {
      os << tmp->m_Dest[i]->m_Name << "[" << tmp->m_Dest[i]->m_Nr << "]";
      os << ", ";
    }
    os << endl;
  }
  return os;
}

int main ( )
{
  CFlightList f0;

  assert(f0.Add("Prague", "Berlin") == true);
  assert(f0.Add("Prague", "Berlin") == false);
  assert(f0.Add("Prague", "London") == true);
  assert(f0.Add("London", "Berlin") == true);
  assert(f0.Add("Berlin", "London") == false);
  assert(f0.Add("Berlin", "Berlin") == false);
  assert(f0.Add("New York", "Oslo") == true);

  cout << f0 << endl;
  /*
  Prague[2]:Berlin[2], London[2],
  Berlin[2]:Prague[2], London[2],
  London[2]:Prague[2], Berlin[2],
  New York[1]:Oslo[1],
  Oslo[1]:New York[1],
  */

  CFlightList f1 (f0);

  assert(f1.Add("Paris", "Wien") == true);

  cout << f0 << endl;
  /*
  Prague[2]:Berlin[2], London[2],
  Berlin[2]:Prague[2], London[2],
  London[2]:Prague[2], Berlin[2],
  New York[1]:Oslo[1],
  Oslo[1]:New York[1],
  */
  cout << f1 << endl;
  /*
  Prague[2]:Berlin[2], London[2],
  Berlin[2]:Prague[2], London[2],
  London[2]:Prague[2], Berlin[2],
  New York[1]:Oslo[1],
  Oslo[1]:New York[1],
  Paris[1]:Wien[1],
  Wien[1]:Paris[1],
  */

  return EXIT_SUCCESS;
}
