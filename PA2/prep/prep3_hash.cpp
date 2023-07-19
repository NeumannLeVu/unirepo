#include <string>
#include <iostream>

using namespace std;

struct TItem
{
TItem(string key,
      string val,
      TItem *nextHash,
      TItem *nextOrd,
      TItem *prevOrd)
      : m_Key(key),
        m_Val(val),
        m_NextHash(nextHash),
        m_NextOrder(nextOrd),
        m_PrevOrder(prevOrd) {}

string m_Key, m_Val;
TItem *m_NextHash, *m_NextOrder, *m_PrevOrder;
};

class CHash
{
  public:
    CHash(int m)
    : m_Table(nullptr),
      m_Size(m),
      m_FirstOrder(nullptr),
      m_LastOrder(nullptr)
    {
      m_Table = new TItem* [m];
      for (int i = 0; i < m; i++)
        m_Table[i] = nullptr;
    }
    ~CHash()
    {
      TItem *tmp;
      while (m_FirstOrder)
      {
        tmp = m_FirstOrder->m_NextOrder;
        delete m_FirstOrder;
        m_FirstOrder = tmp;
      }
      delete [] m_Table;
    }
    CHash(const CHash &src) = delete;
    CHash &operator=(CHash src) = delete;

    bool Ins(string key, string val)
    {
      auto index = hashFn(key);
      TItem * current = m_Table[index];
      if (!current)
      {
        TItem * n = new TItem (key,val,nullptr,nullptr,m_LastOrder);
        m_Table[index] = n;
        if (!m_FirstOrder)
          m_FirstOrder = n;
        if (m_LastOrder)
          m_LastOrder->m_NextOrder = n;
        m_LastOrder = n;
      }
      else
      {
        for (; current; current = current->m_NextHash)
          if (current->m_Key == key)
            return false;

        current = m_Table[index];
        TItem * n = new TItem (key,val,current,nullptr,m_LastOrder);
        m_Table[index] = n;
        m_LastOrder->m_NextOrder = n;
        m_LastOrder = n;
      }
      return true;
    }

    bool Del(const string &key)
    {
      TItem *toDel = m_Table[hashFn(key)];
      while (toDel)
      {
        if (toDel->m_Key == key)
        {
          if (m_FirstOrder == m_LastOrder)
          {
            m_FirstOrder = m_LastOrder = nullptr;
          }
          else if (m_FirstOrder == toDel)
          {
            auto it = m_Table[hashFn(key)];
            for (; it->m_NextHash->m_Key != key; it = it->m_NextHash) {}
            it->m_NextHash = nullptr;
            m_FirstOrder = toDel->m_NextOrder;
          }
          else if (m_LastOrder == toDel)
          {
            m_LastOrder = toDel->m_PrevOrder;
            m_LastOrder->m_NextOrder = nullptr;
            toDel->m_NextHash ? m_Table[hashFn(key)] = toDel->m_NextHash : m_Table[hashFn(key)] = nullptr;
//            if (!toDel->m_NextHash)
//              m_Table[hashFn(key)] = nullptr;
          }
          else if (m_Table[hashFn(key)]->m_Key == toDel->m_Key)
          {
            toDel->m_NextHash ? m_Table[hashFn(key)] = toDel->m_NextHash : m_Table[hashFn(key)] = nullptr;
            toDel->m_PrevOrder->m_NextOrder = toDel->m_NextOrder;
            toDel->m_NextOrder->m_PrevOrder = toDel->m_PrevOrder;
          }
          else
          {
            auto it = m_Table[hashFn(key)];
            for (; it->m_NextHash->m_Key != key; ++it) {}
            it->m_NextHash = toDel->m_NextHash;
            toDel->m_PrevOrder->m_NextOrder = toDel->m_NextOrder;
            toDel->m_NextOrder->m_PrevOrder = toDel->m_PrevOrder;
          }
          delete toDel;
          return true;
        }
        else
        {
          toDel = toDel->m_NextHash;
        }
      }
      return false;
    }
    
    bool IsSet(string key)
    {
      TItem *tmp = m_Table[hashFn(key)];
      while (tmp != nullptr && tmp->m_Key != key)
        tmp = tmp->m_NextHash;
      if (tmp == nullptr)
        return false;
      return true;
    }

    template <typename func>
    void ForEach(func f)
    {
      TItem *tmp = m_FirstOrder;
      while (tmp != nullptr)
      {
        f(tmp);
        tmp = tmp->m_NextOrder;
      }
    }

    void print()
    {
      for(unsigned int index = 0; index < m_Size; ++index)
      {
        if (m_Table[index])
        {
          std::cout << "hash: ";
          for (auto it = m_Table[index]; it; it = it->m_NextHash)
            std::cout << it->m_Key << ": " << it->m_Val << ", ";
          std::cout << std::endl;
        }
        else {continue;}
      }
    }

  private:
    TItem **m_Table;
    unsigned int m_Size;
    TItem *m_FirstOrder, *m_LastOrder;
    unsigned int hashFn(const string &str) const
    {
      std::hash<std::string> hash_fn;
      return hash_fn(str) % m_Size;
    }
};

int main(int argc, char **argv)
{
  CHash hashtable(3);
  hashtable.Ins("pa1", "C");
  hashtable.Ins("pa2", "D");
  hashtable.Ins("ps1", "D");
  hashtable.Ins("ps2", "A");
  hashtable.Ins("pop", "E");

  hashtable.ForEach([](TItem *it){cout << it->m_Key << " - " << it->m_Val << endl;});
  hashtable.print();

  hashtable.Del("pop");

  hashtable.ForEach([](TItem *it){cout << it->m_Key << " - " << it->m_Val << endl;});
  hashtable.print();

//  hashtable.Ins("h1", "car");
//  hashtable.Ins("h1", "phone");
//  hashtable.Ins("h2", "field");
//  hashtable.Ins("h3", "house");
//  hashtable.Ins("h4", "tree");
//  hashtable.Ins("h5", "car2");
//  hashtable.Ins("h6", "phone2");
//  hashtable.Ins("h7", "field2");
//  hashtable.Ins("h8", "house2");
//  hashtable.Ins("h9", "tree");
//  hashtable.Del("h9");
//
//  hashtable.ForEach([](TItem *it){cout << it->m_Key << " - " << it->m_Val << endl;});
//  hashtable.print();

  return 0;
}
