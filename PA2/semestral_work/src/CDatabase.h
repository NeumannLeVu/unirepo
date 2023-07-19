#pragma once
#include <unordered_map>
#include <string>
#include <memory>
#include "./operations/COperation.h"
#include "./matrices/CMatrix.h"

/**
 * A template class for storing a matrix or
 * operation class by an unordered map by its
 * name and shared pointer to their classes.
 */
template<typename T_>
class CDatabase
{
  private:
    std::unordered_map<std::string,T_> m_database;
  public:
    /**
     * Search for an element in the database.
     * @param[in] dataName the element name.
     * @return false if the element does not
     * exist, else true.
     */
    bool findData(const std::string &dataName) const
    {
      if (m_database.find(dataName) == m_database.end())
        return false;
      return true;
    }
    /**
     * Access to an element from the database.
     * @throw std::invalid_argument if the
     * element does not exist.
     * @param[in] dataName the element name.
     * @return a shared pointer to the element.
     */
    T_ getData(const std::string &dataName) const
    {
      if (!findData(dataName))
        throw std::invalid_argument("The given operation or matrix"
                                    " does not exist in the database!");
      return m_database.at(dataName);
    }
    /**
     * Store a shared pointer to a new element
     * in the database.
     * @param[in] dataName the element name.
     * @param[in] data a shared pointer to the
     * new element.
     * @return false if the element already
     * exists, else true and store it.
     */
    bool addData (const std::string &dataName, T_ data)
    {
      if (findData(dataName))
        return false;
      m_database[dataName] = data;
      return true;
    }
    /**
     * Remove the shared pointer to the element
     * from the database.
     * @param[in] dataName the element name.
     * @return false if the element does not
     * exist, else true and remove it.
     */
    bool rmData(const std::string &dataName)
    {
      if (!findData(dataName))
        return false;
      m_database.erase(dataName);
      return true;
    }
    /**
     * Print out all the element names to the
     * terminal from the database.
     */
    void printData()
    {
      for (auto name = m_database.begin(); name != m_database.end(); ++name)
        std::cout << " " << (*name).first << std::endl;
      std::cout << std::endl;
    }
};