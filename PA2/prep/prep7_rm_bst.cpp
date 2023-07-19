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

using namespace std;

class CTree
{
  public:
    CTree() = default;
    ~CTree()
    {
      delete m_Root;
      m_First = m_Root = m_Last = nullptr;
    }
    CTree(const CTree &src) = delete;
    bool operator=(const CTree &other) = delete;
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
  protected:
    class CNode
    {
      public:
        explicit CNode(string key) : m_Key(std::move(key)) {}
        ~CNode()
        {
          delete m_L;
          delete m_R;
        }
        string m_Key;
        CNode * m_L = nullptr;
        CNode * m_R = nullptr;
        CNode * m_PrevOrder = nullptr;
        CNode * m_NextOrder = nullptr;
    };
    CNode * m_Root = nullptr;
    CNode * m_First = nullptr;
    CNode * m_Last = nullptr;
};

class CTester : public CTree
{
  public:
    CTester () = default;
    static void test()
    {
      CTester t0;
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

