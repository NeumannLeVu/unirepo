#include <iostream>
#include <string>
#include <utility>
using namespace std;

class CTree
{
  public:
    class CNode
    {
      public:
        CNode *m_L, *m_R, *m_P;
        string m_key;
        CNode(string key, CNode *prev)
              : m_L(nullptr), m_R(nullptr),
                m_P(prev), m_key(std::move(key)) {}
        ~CNode()
        {
          delete m_R;
          delete m_L;
        }
    };
    CNode *m_Root = nullptr;
    CTree() = default;
    ~CTree()
    {
      delete m_Root;
    }
    bool insert(const string &key)
    {
      if (not m_Root)
      {
        m_Root = new CNode (key, nullptr);
        return true;
      }

      CNode ** n = &m_Root, *prev;

      while ((*n))
      {
        prev = (*n);
        if (key == (*n)->m_key)
          return false;
        else if (key > (*n)->m_key)
          n = &(*n)->m_R;
        else
          n = &(*n)->m_L;
      }
      (*n) = new CNode (key, prev);
      return true;
    }
    class iterator
    {
      public:
        CNode *m_current;
        iterator(CNode *it) : m_current(it) {}
        iterator &operator++()
        {
          if (m_current->m_R)
          {
            m_current = m_current->m_R;
            while (m_current->m_L)
              m_current = m_current->m_L;
            return *this;
          }

          CNode * parent = m_current->m_P;
          while (parent && parent->m_L != m_current)
          {
            m_current = parent;
            parent = m_current->m_P;
          }
          m_current = parent;
          return *this;
        }
        bool operator==(iterator other) const
        {
          return this->m_current == other.m_current;
        }
        bool operator!=(iterator other) const
        {
          return !(*this == other);
        }
        string &operator*() const
        {
          return m_current->m_key;
        }
    };

    iterator begin() const
    {
      CNode *begin = m_Root;
      while (begin && begin->m_L)
        begin = begin->m_L;
      return {begin};
    }

    iterator end() const
    {
      CNode *end = m_Root;
      while (end && end->m_R)
        end = end->m_R;
      return {end};
    }
};

int main ( )
{
  CTree t0;

  for (auto &it : t0)
  {
    cout << it;
  }

  t0.insert("10");
  t0.insert("05");
  t0.insert("07");
  t0.insert("03");
  t0.insert("04");
  t0.insert("01");
  t0.insert("00");
  t0.insert("02");
  t0.insert("06");
  t0.insert("08");
  t0.insert("09");
  t0.insert("15");

//  CTree::iterator it = t0.begin();
//  cout << *it << endl;
//  cout << *(++it) << endl;
  for (auto it = t0.begin(); it != t0.end(); ++it)
  {
    cout << *it << " ";
  }
  cout << endl;

  return EXIT_SUCCESS;
}