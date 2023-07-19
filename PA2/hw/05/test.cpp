#ifndef __PROGTEST__
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cassert>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <list>
#include <set>
#include <queue>
#include <stack>
#include <deque>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <memory>
using namespace std;
#endif /* __PROGTEST__ */

class CDate
{
private:
  std::tuple<int, int, int> m_date;

public:
  CDate(int y, int m, int d)
  {
    m_date = make_tuple(y, m, d);
  }

  bool operator<(const CDate &other) const
  {
    return m_date < other.m_date;
  }
};

class CSupermarket
{
private:
  // map<productName, map<expirationDate, amount>>
  typedef std::map<CDate, int> TProduct;
  typedef std::map<std::string, TProduct> TProducts;

  TProducts m_storeHouse;

  /**
   * @param[in] shopItem item from shoppingList
   * @param[in] product item from m_storeHouse
   * @param[out] copyName name of product with matching name
   * @return number of missmatch chars
   */
  static int findmissChars(const std::string &productName,
                           const std::string &storeName)
  {
    if (productName.size() != storeName.size())
      return -1;

    int cnt = 0;
    for (size_t i = 0; i < productName.size(); ++i)
    {
      if (cnt > 1)
        return cnt;
      if (productName[i] != storeName[i])
        cnt++;
    }
    return cnt;
  }

  /**
   * @param[in] shopItem item from shoppingList
   * @param[in,out] rmList storing item that will be sold
   */
  void foundNotExactMatch(std::string &productName,
                          std::queue<std::string> &rmList)
  {
    int missChars, missWords = 0;
    auto itemFound = productName;

    for (const auto &[storeName, storeExpirations] : m_storeHouse)
    {
      missChars = findmissChars(productName, storeName);
      if (missChars == 1)
      {
        missWords++;
        itemFound = storeName;
      }
      if (missWords > 1)
        break;
    }

    if (missWords == 1)
    {
      productName = itemFound;
      rmList.emplace(itemFound);
    }
    else
    {
      rmList.emplace(productName);
    }
  }

  /**
   * @brief if product is found, it will be added to rmList for later selling
   * else m_storeHouse.end ( ) will added
   *
   * @param[in] shoppingList
   * @param[in,out] rmList storing item that will be sold
   */
  void findProducts(std::list<std::pair<std::string, int>> &shoppingList,
                    std::queue<std::string> &rmList)
  {
    if (m_storeHouse.empty())
      return;

    for (auto &[productName, count] : shoppingList)
    {
      auto foundItem = m_storeHouse.find(productName);
      if (foundItem != m_storeHouse.end())
        rmList.emplace(foundItem->first);
      else
        foundNotExactMatch(productName, rmList);
    }
  }

  void rmFromStore(const std::string &soldItem, int &cnt)
  {
    int sold = cnt;
    auto productName = soldItem;
    for (int i = 0; i < sold; ++i)
    {
      auto &productToSell = m_storeHouse[productName];
      auto expiredAmount = productToSell.begin();
      // if nothing left in the shoppingList, remove item
      if ((expiredAmount)->second == 0)
      {
        productToSell.erase(expiredAmount);
        if (productToSell.empty())
        {
          m_storeHouse.erase(productName);
          break;
        }
      }
      (productToSell.begin())->second--;
      cnt--;
    }
  }

  /**
   * @param[in,out] shoppingList
   * @param[in,out] rmList storing item that will be sold
   */
  void sellProducts(list<pair<std::string, int>> &shoppingList,
                    std::queue<std::string> &rmList)
  {
    auto shoppingListIt = shoppingList.begin();
    while (shoppingListIt != shoppingList.end())
    {
      auto soldItem = rmList.front();
      if (m_storeHouse.count(soldItem) != 0)
      {
        rmFromStore(soldItem, shoppingListIt->second);
      }
      if (shoppingListIt->second == 0)
      {
        shoppingListIt = shoppingList.erase(shoppingListIt);
        rmList.pop();
        continue;
      }
      rmList.pop();
      ++shoppingListIt;
    }
  }

  bool static cmpAmount(const pair<string, int> &a,
                        const pair<string, int> &b)
  {
    return a.second > b.second;
  }

public:
  /**
   * @brief add product to storeHouse,
   * if product is found both by name and expiration date, then increase amount
   * else create a new place in storeHouse
   *
   * @param name product name
   * @param expiryDate
   * @param count product amount
   * @return CSupermarket reference to modified this
   */
  CSupermarket &store(const std::string &name, CDate expiryDate, int count)
  {
    m_storeHouse[name][expiryDate] += count;
    return *this;
  }

  /**
   * @brief find matching product and remove from CSupermarket
   * and shoppingList the largest amount available, if 0 item
   * remains in shoppingList, it will be removed
   *
   * @param[in,out] shoppingList list of products with name and
   * amount to be sold
   */
  void sell(list<pair<std::string, int>> &shoppingList)
  {
    std::queue<std::string> rmList;
    findProducts(shoppingList, rmList);
    sellProducts(shoppingList, rmList);
  }

  /**
   * @brief return the list of items that are older than given date
   *
   * @param date
   * @return std::list<pair<string, int>>
   */
  std::list<pair<string, int>> expired(CDate date) const
  {
    std::list<pair<string, int>> expiredList;
    std::vector<pair<string, int>> tmpList;

    // select products that will expired
    for (auto &product : m_storeHouse)
    {
      int cnt = 0;
      for (auto &expiredAmount : product.second)
      {
        if (expiredAmount.first < date)
          cnt += expiredAmount.second;
      }
      if (cnt > 0)
        tmpList.emplace_back(product.first, cnt);
    }

    // sort by amount
    std::sort(tmpList.begin(), tmpList.end(), cmpAmount);

    for (auto &i : tmpList)
    {
      expiredList.push_back(i);
    }

    return expiredList;
  }
};

#ifndef __PROGTEST__
int main()
{
  CSupermarket s;
  s.store("bread", CDate(2016, 4, 30), 100)
      .store("butter", CDate(2016, 5, 10), 10)
      .store("beer", CDate(2016, 8, 10), 50)
      .store("bread", CDate(2016, 4, 25), 100)
      .store("okey", CDate(2016, 7, 18), 5);

  list<pair<string, int>> l0 = s.expired(CDate(2018, 4, 30));
  assert(l0.size() == 4);
  assert((l0 == list<pair<string, int>>{{"bread", 200}, {"beer", 50}, {"butter", 10}, {"okey", 5}}));

  list<pair<string, int>> l1{{"bread", 2}, {"Coke", 5}, {"butter", 20}};
  s.sell(l1);
  assert(l1.size() == 2);
  assert((l1 == list<pair<string, int>>{{"Coke", 5}, {"butter", 10}}));

  list<pair<string, int>> l2 = s.expired(CDate(2016, 4, 30));
  assert(l2.size() == 1);
  assert((l2 == list<pair<string, int>>{{"bread", 98}}));

  list<pair<string, int>> l3 = s.expired(CDate(2016, 5, 20));
  assert(l3.size() == 1);
  assert((l3 == list<pair<string, int>>{{"bread", 198}}));

  list<pair<string, int>> l4{{"bread", 105}};
  s.sell(l4);
  assert(l4.size() == 0);
  assert((l4 == list<pair<string, int>>{}));

  list<pair<string, int>> l5 = s.expired(CDate(2017, 1, 1));
  assert(l5.size() == 3);
  assert((l5 == list<pair<string, int>>{{"bread", 93}, {"beer", 50}, {"okey", 5}}));

  s.store("Coke", CDate(2016, 12, 31), 10);

  list<pair<string, int>> l6{{"Cake", 1}, {"Coke", 1}, {"cake", 1}, {"coke", 1}, {"cuke", 1}, {"Cokes", 1}};
  s.sell(l6);

  assert(l6.size() == 3);
  assert((l6 == list<pair<string, int>>{{"cake", 1}, {"cuke", 1}, {"Cokes", 1}}));

  list<pair<string, int>> l7 = s.expired(CDate(2017, 1, 1));
  assert(l7.size() == 4);
  assert((l7 == list<pair<string, int>>{{"bread", 93}, {"beer", 50}, {"Coke", 7}, {"okey", 5}}));

  s.store("cake", CDate(2016, 11, 1), 5);

  list<pair<string, int>> l8{{"Cake", 1}, {"Coke", 1}, {"cake", 1}, {"coke", 1}, {"cuke", 1}};
  s.sell(l8);

  assert(l8.size() == 2);
  assert((l8 == list<pair<string, int>>{{"Cake", 1}, {"coke", 1}}));

  list<pair<string, int>> l9 = s.expired(CDate(2017, 1, 1));
  assert(l9.size() == 5);
  assert((l9 == list<pair<string, int>>{{"bread", 93}, {"beer", 50}, {"Coke", 6}, {"okey", 5}, {"cake", 3}}));

  list<pair<string, int>> l10{{"cake", 15}, {"Cake", 2}};
  s.sell(l10);

  assert(l10.size() == 2);
  assert((l10 == list<pair<string, int>>{{"cake", 12}, {"Cake", 2}}));

  list<pair<string, int>> l11 = s.expired(CDate(2017, 1, 1));
  assert(l11.size() == 4);
  assert((l11 == list<pair<string, int>>{{"bread", 93}, {"beer", 50}, {"Coke", 6}, {"okey", 5}}));

  list<pair<string, int>> l12{{"Cake", 4}};
  s.sell(l12);
  assert(l12.size() == 0);
  assert((l12 == list<pair<string, int>>{}));

  list<pair<string, int>> l13 = s.expired(CDate(2017, 1, 1));
  assert(l13.size() == 4);
  assert((l13 == list<pair<string, int>>{{"bread", 93}, {"beer", 50}, {"okey", 5}, {"Coke", 2}}));

  list<pair<string, int>> l14{{"Beer", 20}, {"Coke", 1}, {"bear", 25}, {"beer", 10}};
  s.sell(l14);
  assert(l14.size() == 1);
  assert((l14 == list<pair<string, int>>{{"beer", 5}}));

  s.store("ccccb", CDate(2019, 3, 11), 100)
      .store("ccccd", CDate(2019, 6, 9), 100)
      .store("dcccc", CDate(2019, 2, 14), 100);

  list<pair<string, int>> l15{{"ccccc", 10}};
  s.sell(l15);
  assert(l15.size() == 1);
  assert((l15 == list<pair<string, int>>{{"ccccc", 10}}));

  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
