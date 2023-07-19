/**
 * Implementujte metodu insert (vkládání), erase (mazání prvků
 * ze stromu a zároveň je potřeba uchovat správné pořádí podle
 * data vkládání) a vlastní destruktor, ostatní metody jsou
 * naimplentované. Kopírující konstruktor i operátor přiřazení
 * zakázán. Není povolené si přidat žádnou členskou proměnnou,
 * ale lze naimplementovat vlastní pomocné metody.
 *
 * Za správnost šablony neručím :-).
 */

#include <string>
#include <cassert>
#include <utility>
#include <unordered_map>

using namespace std;

class CTree
{
  public:
    CTree() = default;
    ~CTree()
    {
      CNode *tmp;
      while (m_First)
      {
        tmp = m_First->m_NextOrder;
        delete m_First;
        m_First = tmp;
      }
      m_First = m_Root = m_Last = nullptr;
    }
//    CTree(const CTree &src)
//    {
//      if (src.m_First)
//      {
//        m_First = new CNode (src.m_First->m_Key);
//        auto it = m_First, cp = src.m_First, prev = it;
//        while (cp->m_NextOrder)
//        {
//          it->m_NextOrder = new CNode (cp->m_NextOrder->m_Key);
//          it->m_NextOrder->m_PrevOrder = prev;
//          cp = cp->m_NextOrder; it = it->m_NextOrder;
//          prev = it;
//        }
//      }
//    }
    CTree(const CTree &src)
    {
      unordered_map<string,CNode*> nodes;
      if (src.m_First)
      {
        CNode *cp;

        for (cp = src.m_First; cp != nullptr; cp = cp->m_NextOrder)
        {
          nodes[cp->m_Key] = new CNode (cp->m_Key);
        }

        m_First = nodes[src.m_First->m_Key];
        m_Last = nodes[src.m_Last->m_Key];
        m_Root = nodes[src.m_Root->m_Key];
        cp = src.m_First;
        for (; cp != nullptr; cp = cp->m_NextOrder)
        {
          CNode *n = nodes.at(cp->m_Key);
          cp->m_NextOrder ? n->m_NextOrder = nodes[cp->m_NextOrder->m_Key] : n->m_NextOrder = nullptr;
          cp->m_PrevOrder ? n->m_PrevOrder = nodes[cp->m_PrevOrder->m_Key] : n->m_PrevOrder =  nullptr;
          cp->m_L ? n->m_L = nodes[cp->m_L->m_Key] : n->m_L = nullptr;
          cp->m_R ? n->m_R = nodes[cp->m_R->m_Key] : n->m_R = nullptr;
        }
      }
    }
//    CTree(const CTree &src)
//    {
//      if (src.m_First)
//        for (auto it = src.m_First; it != nullptr; it = it->m_NextOrder)
//          insert(it->m_Key);
//    }
    CTree &operator=(CTree other)
    {
      swap(m_Root,other.m_Root);
      swap(m_First,other.m_First);
      swap(m_Last,other.m_Last);
      return *this;
    }
    bool isSet(const string &key)
    {
      CNode * n = m_Root;
      while (n)
      {
        if (key == n->m_Key)
          return true;
        else if (key > n->m_Key)
          n = n->m_R;
        else
          n = n->m_L;
      }
      return false;
    }
    bool insert(const string &key)
    {
      if (!m_First)
      {
        m_First = new CNode (key);
        m_Root = m_Last = m_First;
        return true;
      }

      CNode ** n = &m_Root;
      while ((*n))
      {
        if (key == (*n)->m_Key)
          return false;
        else if (key > (*n)->m_Key)
          n = &(*n)->m_R;
        else
          n = &(*n)->m_L;
      }
      (*n) = new CNode (key);

      CNode * tmp = m_First;
      while (tmp != m_Last)
        tmp = tmp->m_NextOrder;

      m_Last = tmp->m_NextOrder = (*n);
      m_Last->m_PrevOrder = tmp;

      return true;
    }
    bool erase(const string &key)
    {
      CNode ** n = &m_Root;
      while ((*n))
      {
        if (key == (*n)->m_Key)
        {
          CNode *toDel = (*n), *prev = nullptr;
          if (toDel->m_L && toDel->m_R)
          {
            toDel = toDel->m_R;
            while (toDel->m_L)
            {
              prev = toDel;
              toDel = toDel->m_L;
            }

            if (prev)
            {
              swap(toDel->m_L,(*n)->m_L);
              swap(toDel->m_R,(*n)->m_R);
              swap((*n),toDel);
              prev->m_L = toDel;
              n = &(prev->m_L);
            }
            else
            {
              CNode *R = toDel->m_R;
              swap(toDel->m_L,(*n)->m_L);
              swap((*n),toDel);
              (*n)->m_R = toDel; toDel->m_R = R;
              n = &(*n)->m_R;
            }
          }

          toDel->m_L ? (*n) = toDel->m_L
                     : (*n) = toDel->m_R;

          if (toDel == m_First && toDel == m_Last)
          {
            m_First = m_Last = m_Root = nullptr;
          }
          else if (toDel == m_Last)
          {
            m_Last = toDel->m_PrevOrder;
            m_Last->m_NextOrder = nullptr;
          }
          else if (toDel == m_First)
          {
            m_First = toDel->m_NextOrder;
            m_First->m_PrevOrder = nullptr;
          }
          else
          {
            toDel->m_NextOrder->m_PrevOrder = toDel->m_PrevOrder;
            toDel->m_PrevOrder->m_NextOrder = toDel->m_NextOrder;
          }

          toDel->m_L = nullptr;
          toDel->m_R = nullptr;
          delete toDel;
          return true;
        }
        else if(key > (*n)->m_Key)
        {
          n = &(*n)->m_R;
        }
        else
        {
          n = &(*n)->m_L;
        }
      }

      return false;
    }
    bool operator==(const CTree &other)
    {
      for (auto cpIt = other.m_First, it = m_First;
           cpIt != nullptr && it != nullptr;
           cpIt = cpIt->m_NextOrder, it = it->m_NextOrder)
      {
        if (it->m_Key != cpIt->m_Key)
          return false;
        if (it->m_NextOrder)
          if (it->m_NextOrder->m_Key != cpIt->m_NextOrder->m_Key)
            return false;
        if (it->m_PrevOrder)
          if (it->m_PrevOrder->m_Key != cpIt->m_PrevOrder->m_Key)
            return false;
        if (it->m_L)
          if (it->m_L->m_Key != cpIt->m_L->m_Key)
            return false;
        if (it->m_R)
          if (it->m_R->m_Key != cpIt->m_R->m_Key)
            return false;
      }
      return true;
    }
    bool operator!=(const CTree &other)
    {
      return !((*this) == other);
    }
  protected:
    class CNode
    {
      public:
        explicit CNode(string key) : m_Key(std::move(key)) {}
        string m_Key;
        CNode *m_L = nullptr;
        CNode *m_R = nullptr;
        CNode *m_PrevOrder = nullptr;
        CNode *m_NextOrder = nullptr;
    };
    CNode *m_Root = nullptr;
    CNode *m_First = nullptr;
    CNode *m_Last = nullptr;
};

class CTester : public CTree
{
  public:
    CTester () = default;
    static void test()
    {
      CTester t0, t1;
      assert(t0.insert("PA1")==true);
      assert(t0.m_First->m_Key=="PA1" && t0.m_First->m_NextOrder == nullptr);
      assert(t0.isSet("PA1")==true);
      assert(t0.insert("UOS")==true);
      assert(t0.insert("PA2")==true);
      assert(t0.isSet("PA2")==true);
      assert(t0.isSet("PA3")==false);

      assert(t0.insert("PA2")==false);
      assert(t0.insert("CAO")==true);
      assert(t0.insert("LIN")==true);
      assert(t0.insert("AAG")==true);
      assert(t0.insert("AG1")==true);
      assert(t0.insert("ZDM")==true);

      t1 = t0;
      assert(t0 == t1);

      assert(t0.m_First->m_Key == "PA1"
             && t0.m_First->m_NextOrder->m_Key == "UOS"
             && t0.m_First->m_NextOrder->m_NextOrder->m_Key == "PA2"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "CAO"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "LIN"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "AAG"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "AG1"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "ZDM");

      assert(t0.m_Last->m_Key == "ZDM"
             && t0.m_Last->m_PrevOrder->m_Key == "AG1"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_Key == "AAG"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "LIN"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "CAO"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "PA2"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "UOS"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "PA1");

      assert(t0.erase("")==false);

      assert(t0.erase("ZDM")==true);
      assert(t0.m_First->m_Key == "PA1"
             && t0.m_First->m_NextOrder->m_Key == "UOS"
             && t0.m_First->m_NextOrder->m_NextOrder->m_Key == "PA2"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "CAO"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "LIN"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "AAG"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "AG1");
      assert(t0.m_Last->m_Key == "AG1"
             && t0.m_Last->m_PrevOrder->m_Key == "AAG"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_Key == "LIN"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "CAO"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "PA2"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "UOS"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "PA1");
      assert(t0.isSet("ZDM")==false);

      assert(t0.erase("AAG")==true);
      assert(t0.m_First->m_Key == "PA1"
             && t0.m_First->m_NextOrder->m_Key == "UOS"
             && t0.m_First->m_NextOrder->m_NextOrder->m_Key == "PA2"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "CAO"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "LIN"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "AG1");
      assert(t0.m_Last->m_Key == "AG1"
             && t0.m_Last->m_PrevOrder->m_Key == "LIN"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_Key == "CAO"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "PA2"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "UOS"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "PA1");
      assert(t0.isSet("AAG")==false);

      assert(t0.erase("CAO")==true);
      assert(t0.m_First->m_Key == "PA1"
             && t0.m_First->m_NextOrder->m_Key == "UOS"
             && t0.m_First->m_NextOrder->m_NextOrder->m_Key == "PA2"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "LIN"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "AG1");
      assert(t0.m_Last->m_Key == "AG1"
             && t0.m_Last->m_PrevOrder->m_Key == "LIN"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_Key == "PA2"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "UOS"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "PA1");
      assert(t0.isSet("CAO")==false);

      assert(t0.erase("UOS")==true);
      assert(t0.m_First->m_Key == "PA1"
             && t0.m_First->m_NextOrder->m_Key == "PA2"
             && t0.m_First->m_NextOrder->m_NextOrder->m_Key == "LIN"
             && t0.m_First->m_NextOrder->m_NextOrder->m_NextOrder->m_Key == "AG1");
      assert(t0.m_Last->m_Key == "AG1"
             && t0.m_Last->m_PrevOrder->m_Key == "LIN"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_Key == "PA2"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_PrevOrder->m_Key == "PA1");
      assert(t0.isSet("UOS")==false);

      assert(t0.erase("LIN")==true);
      assert(t0.m_First->m_Key == "PA1"
             && t0.m_First->m_NextOrder->m_Key == "PA2"
             && t0.m_First->m_NextOrder->m_NextOrder->m_Key == "AG1");
      assert(t0.m_Last->m_Key == "AG1"
             && t0.m_Last->m_PrevOrder->m_Key == "PA2"
             && t0.m_Last->m_PrevOrder->m_PrevOrder->m_Key == "PA1");
      assert(t0.isSet("LIN")==false);

      assert(t0.erase("PA1")==true);
      assert(t0.m_First->m_Key == "PA2"
             && t0.m_First->m_NextOrder->m_Key == "AG1");
      assert(t0.m_Last->m_Key == "AG1"
             && t0.m_Last->m_PrevOrder->m_Key == "PA2");
      assert(t0.isSet("PA1")==false);

      assert(t0.erase("PA2")==true);
      assert(t0.m_First->m_Key == "AG1");
      assert(t0.m_Last->m_Key == "AG1");
      assert(t0.isSet("PA2")==false);

      assert(t0.erase("AG1")==true);
      assert(t0.m_First == t0.m_Last);
      assert(t0.isSet("AG1")==false);

      assert(t0.erase("PA2")==false);

      assert(t0.insert("PA1")==true);
      assert(t0.insert("UOS")==true);
      assert(t0.insert("PA2")==true);
      assert(t0.insert("PA2")==false);
      assert(t0.insert("CAO")==true);
      assert(t0.insert("LIN")==true);
      assert(t0.insert("AAG")==true);
      assert(t0.insert("AG1")==true);
      assert(t0.insert("ZDM")==true);
      assert(t0.insert("FOO")==true);

      assert (t0.erase("CAO")==true);
      assert(t0.erase("CANNOT_ERASED")==false);
      assert (t0.erase("PA1")==true);
      assert (t0.erase("CAO")==false);
      assert (t0.erase("LIN")==true);
      assert (t0.erase("AAG")==true);
      assert (t0.erase("AG1")==true);
      assert (t0.erase("FOO")==true);
      assert (t0.erase("PA2")==true);
      assert (t0.erase("ZDM")==true);
      assert (t0.erase("UOS")==true);

      assert(t0.insert("PA1")==true);
      assert(t0.insert("UOS")==true);
      assert(t0.insert("PA2")==true);
      assert(t0.insert("PA2")==false);
      assert(t0.insert("CAO")==true);
      assert(t0.insert("LIN")==true);
      assert(t0.insert("AAG")==true);
      assert(t0.insert("AG1")==true);
      assert(t0.insert("ZDM")==true);

      assert (t0.erase("UOS")==true);
      assert (t0.erase("PA2")==true);
      assert (t0.erase("ZDM")==true);
      assert (t0.erase("PA1")==true);
      assert (t0.erase("AAG")==true);
      assert (t0.erase("AG1")==true);
      assert (t0.erase("LIN")==true);
      assert (t0.erase("CAO")==true);

      assert(t0.insert("PA1")==true);
      assert(t0.insert("CAO")==true);
      assert(t0.insert("UOS")==true);
      assert(t0.insert("PA2")==true);
      assert(t0.insert("PA2")==false);
      assert(t0.insert("LIN")==true);
      assert(t0.insert("AAG")==true);
      assert(t0.insert("AG1")==true);
      assert(t0.insert("ZDM")==true);

      assert (t0.erase("PA1")==true);
      assert (t0.erase("ZDM")==true);
      assert (t0.erase("UOS")==true);
      assert (t0.erase("PA2")==true);
      assert (t0.erase("AG1")==true);
      assert (t0.erase("CAO")==true);
      assert (t0.erase("AAG")==true);
      assert (t0.erase("LIN")==true);


      assert(t0.insert("20")==true);
      assert(t0.insert("10")==true);
      assert(t0.insert("5")==true);
      assert(t0.insert("15")==true);
      assert(t0.insert("17")==true);
      assert(t0.insert("13")==true);
      assert(t0.insert("14")==true);
      assert(t0.insert("11")==true);
      assert(t0.insert("12")==true);
      assert(t0.insert("3")==true);
      assert(t0.insert("7")==true);
      assert(t0.insert("25")==true);

      assert (t0.erase("10")==true);
      assert (t0.erase("25")==true);
      assert (t0.erase("20")==true);
      assert (t0.erase("17")==true);
    }
};

int main ( )
{
  CTester::test();
  return EXIT_SUCCESS;
}
