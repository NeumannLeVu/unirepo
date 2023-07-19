#include "CDimensions.h"

CDimensions::CDimensions(const size_t &rows, const size_t &cols)
             : m_rows(rows), m_cols(cols){}

size_t CDimensions::size() const
{
  return m_rows * m_cols;
}

bool CDimensions::operator==(const CDimensions &other) const 
{
  return m_rows == other.m_rows && m_cols == other.m_cols;
}

bool CDimensions::operator!=(const CDimensions &other) const 
{
  return !(*this == other);
}
