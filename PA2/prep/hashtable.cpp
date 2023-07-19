#include <iostream>
#include <list>
#include <string>
#include <cassert>

// src: https://www.youtube.com/watch?v=2_3fR-k-LzI&t=940s

class HashTable 
{
  private:
    static const int hashGroups = 10;
    std::list<std::pair<int, std::string>> table[hashGroups];

  public:
    bool isEmpty() const;
    int hashFunction(int key);
    void insertItem(int key, std::string value);
    void removeItem(int key);
    std::string searchTable(int key);
    void printTable(); 
};

bool HashTable::isEmpty() const
{
  int sum{};
  for (int i = 0; i < hashGroups; ++i)
    sum += table[i].size();

  if (sum == 0)
    return true;
  return false;
}

int HashTable::hashFunction(int key)
{
  return key % hashGroups;
}

void HashTable::insertItem(int key, std::string value)
{
  int hashValue = hashFunction(key);
  auto &cell = table[hashValue];
  auto it = begin(cell);
  bool keyExists = false;

  for (; it != end(cell); ++it)
  {
    if (it->first == key)
    {
      keyExists = true;
      std::cout << "[WARNING] key exists, cannot put this pair!" << std::endl;
      break;
    }
  }

  if (!keyExists)
    cell.emplace_back(key, value);
  return;
}

void HashTable::removeItem(int key)
{
  int hashValue = hashFunction(key);
  auto &cell = table[hashValue];
  auto it = begin(cell);
  bool keyExists = false;

  for (; it != end(cell); ++it)
  {
    if (it->first == key)
    {
      keyExists = true;
      cell.erase(it);
      std::cout << "[INFO] item removed!" << std::endl;
      break;
    }
  }
  if (!keyExists)
    std::cout << "[WARNING] item not found!" << std::endl;
  return;
}

void HashTable::printTable()
{
  for (int i = 0; i < hashGroups; ++i)
  {
    if (table[i].size() == 0)
      continue;

    for (auto it = begin(table[i]); it != end(table[i]); ++it)
      std::cout << "[INFO] key: " << it->first << ", value:" << it->second <<std::endl;
  }
  return;
}

int main ()
{
  HashTable HT;

  assert(HT.isEmpty() == true);

  HT.insertItem(101, "Leo");
  HT.insertItem(102, "Adam");
  HT.insertItem(105, "Dan");
  HT.insertItem(111, "Jan");
  HT.insertItem(132, "Karel");
  HT.insertItem(121, "Petr");
  HT.insertItem(121, "Zdenek");

  HT.printTable();
}