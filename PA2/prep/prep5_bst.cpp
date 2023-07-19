/**
 * Implementujte metody pro binární strom bez vyvažování.
 * Klíčem každého nodu je string. Použijte lexikografické řazení.
 * Každý vrchol stromu je zároveň prvkem jednosměrného spojového
 * seznamu, který určuje pořadí vložených prvků.
 * Ukázka:
 *   / = m_L, \ == m_R
 *
 *                   PA1
 *                 /    \
 *                CAO    PA2
 *                  \       \
 *                    LIN    UOS
 *                          /
 *                         SAP
 *
 *  -> = m_NextOrder;
 *  PA1 -> PA2 -> UOS -> CAO -> LIN -> SAP
 */



#include<iostream>
#include<string>
#include<cassert>
#include<sstream>
using namespace std;

class CTree
{
  public:
    CTree() = default;
    CTree(const CTree & src) = delete;
    CTree & operator = (const CTree & src) = delete;
    ~CTree()
    {
      delete m_Root;
    }
    bool isSet(const string & key)
    {
      CNode * root = m_Root;
      while (root)
      {
        if (root->m_Key == key)
          return true;
        else if (root->m_Key < key)
          root = root->m_R;
        else
          root = root->m_L;
      }
      return false;
    }
    bool insert(const string & key, const string & val)
    {
      CNode ** root = &m_Root;
      while (*root)
      {
        if ((*root)->m_Key == key)
          return false;
        else if ((*root)->m_Key < key)
          root = &(*root)->m_R;
        else
          root = &(*root)->m_L;
      }
      (*root) = new CNode (key,val);

      if (!m_First) {
        m_First = *root;
        m_Last = m_First;
      }
      else
      {
        CNode * prev = m_Last;
        m_Last = *root;
        prev->m_NextOrder = m_Last;
      }
      return true;
    }
    friend ostream & operator << (ostream & os, const CTree & src)
    {
      if (!src.m_First)
      {
        os << "{}";
        return os;
      }

      os << "{" << src.m_First->m_Key << " => " << src.m_First->m_Val;
      CNode * next = src.m_First->m_NextOrder;
      for (; next; next = next->m_NextOrder)
      {
        os << ", " << next->m_Key << " => " << next->m_Val;
      }
      os << "}";
      return os;
    }
  protected:
    class CNode
    {
      public:
        CNode(const string & key, const string & val)
                :m_Key(key), m_Val(val) {}
        string m_Key, m_Val;
        CNode * m_L = nullptr, * m_R = nullptr;
        CNode * m_NextOrder = nullptr;
    };
    CNode * m_Root = nullptr;
    CNode * m_First = nullptr, * m_Last = nullptr;
    friend int main();
};

int main(void)
{
  CTree t;
  stringstream ss;
  ss << t;
  assert(ss.str() == "{}");
  ss.clear();
  ss.str("");
  assert(t.insert("PA1", "done"));
  assert(t.m_First == t.m_Last);
  assert(t.m_First->m_Key == "PA1");
  assert(!t.isSet("UOS"));
  assert(t.insert("PA2", "fail"));
  assert(t.insert("UOS", "funny"));

  ss << t;
  assert(ss.str() == "{PA1 => done, PA2 => fail, UOS => funny}");
  ss.clear();
  ss.str("");


  assert(t.m_Root->m_L== nullptr);
  assert(t.m_Last->m_Key == "UOS");
  assert(t.m_Root->m_R->m_Key == "PA2");
  assert(t.m_Root->m_R->m_L == nullptr);
  assert(t.m_Root->m_R->m_R->m_Key == "UOS");
  assert(t.m_First->m_NextOrder->m_NextOrder == t.m_Last);
  assert(t.isSet("PA2"));

  assert(t.insert("CAO", "lul"));
  assert(t.insert("LIN", "F"));
  assert(t.m_Root->m_L->m_Key == "CAO");
  assert(t.m_Root->m_L->m_L == nullptr);
  assert(t.m_Root->m_L->m_R->m_Key == "LIN");
  assert(t.m_Last == t.m_Root->m_L->m_R );
  assert(t.m_Root->m_L->m_R->m_L == nullptr);
  assert(t.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder = t.m_Root->m_L->m_R);
  assert(t.isSet("LIN"));

  ss << t;
  assert(ss.str() == "{PA1 => done, PA2 => fail, UOS => funny, CAO => lul, LIN => F}");
  ss.clear();
  ss.str("");

  assert(t.insert("SAP", "shit"));
  assert(t.m_Root->m_R->m_R->m_L->m_Key == "SAP");
  assert(t.m_Last == t.m_Root->m_R->m_R->m_L);


  ss << t;
  assert(ss.str() == "{PA1 => done, PA2 => fail, UOS => funny, CAO => lul, LIN => F, SAP => shit}");
  ss.clear();
  ss.str("");

  assert(!t.isSet("PA3"));
  assert(t.isSet("LIN"));
  assert(t.isSet("SAP"));

  return 0;
}