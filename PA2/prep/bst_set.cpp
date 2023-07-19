#include <iostream>
#include <cassert>

using namespace std;

class CSet
{
  private:
    class CNode
    {
      public:
        CNode *m_left;
        CNode *m_right;
        int m_value;

        explicit CNode(int x)
        : m_left(nullptr),
          m_right(nullptr),
          m_value(x) {}
        CNode(const CNode &src)
        : m_left(src.m_left ? src.m_left->clone() : nullptr),
          m_right(src.m_right ? src.m_right->clone() : nullptr),
          m_value(src.m_value) {}
        ~CNode()
        {
          delete m_left;
          delete m_right;
        }
        CNode *clone() const
        {
          return new CNode (*this);
        }
        void print(ostream &os) const
        {
          if (m_left)
            m_left->print(os);
          os << m_value << ",";
          if (m_right)
            m_right->print(os);
        }
    };

    size_t m_size;
    CNode *m_root;

  public:
    CSet()
    : m_size(0),
      m_root(nullptr) {}
    CSet(const CSet &src)
    : m_size(src.size()),
      m_root(src.m_root ? src.m_root->clone() : nullptr) {}
    CSet &operator=(CSet src)
    {
      swap(m_root,src.m_root);
      swap(m_size,src.m_size);
      return *this;
    }
    ~CSet()
    {
      delete m_root;
    }
    bool isSet(int x) const
    {
      CNode *n = m_root;
      while (n)
      {
        if (x == n->m_value)
          return true;
        else if (x < n->m_value)
          n = n->m_left;
        else
          n = n->m_right;
      }
      return false;
    }
    bool insert(int x)
    {
      CNode **n = &m_root;
      while (*n)
      {
        if (x == (*n)->m_value)
          return false;
        else if (x < (*n)->m_value)
          n = &(*n)->m_left;
        else
          n = &(*n)->m_right;
      }
      *n = new CNode (x);
      m_size++;
      return true;
    }
    bool del(int x)
    {
      CNode **n = &m_root;
      while (*n)
      {
        if (x == (*n)->m_value)
        {
          CNode * toDel = *n;
          if (toDel->m_right && toDel->m_left)
          {
            n = &toDel->m_right;
            while ((*n)->m_left)
              n = &(*n)->m_left;
            toDel->m_value = (*n)->m_value;
            toDel = *n;
          }
          if (toDel->m_left)
            *n = toDel->m_left;
          else
            *n = toDel->m_right;

          toDel->m_left = toDel->m_right = nullptr;
          delete toDel;
          m_size--;
          return true;
        }
        else if (x < (*n)->m_value)
          n = &(*n)->m_left;
        else
          n = &(*n)->m_right;
      }
      return false;
    }
    size_t size()const
    {
      return m_size;
    }

    friend ostream &operator<<(ostream &os, const CSet & x)
    {
      os << "{";
      if (x.m_root)
        x.m_root->print(os);
      os << "}" << std::endl;
      return os;
    }
};

int main ()
{
  CSet s;
  assert(s.insert(100));
  assert(s.insert(50));
  assert(s.insert(150));
  assert(s.insert(75));
  assert(s.insert(175));
  assert(!s.insert(100));

  assert(s.isSet(150));
  assert(!s.isSet(224));

  cout << s << endl;

  assert(s.del(100));

  cout << s << endl;

  assert(!s.del(100));

  return EXIT_SUCCESS;
}