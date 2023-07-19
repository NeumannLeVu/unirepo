 #include <stdexcept>
#include <iomanip>
#include "CSparse.h"

 /* if there are fewer values then the dimensions
  * zeros will be added */
CSparse::CSparse(const CDimensions &dim,
                const std::vector<double> &srcMat)
        : CMatrix(dim,srcMat)
{
  size_t srcMaxIndex = srcMat.size();
  for (size_t row = 0, src = 0; row < m_dim.m_rows; ++row)
  {
    for (size_t col = 0; col < m_dim.m_cols; ++col, ++src)
    {
      if (src >= srcMaxIndex)
      {
        m_sMatrix[std::make_pair(row,col)] = 0;
      }
      else
      {
        if (srcMat[src] == 0) { continue; }
        m_sMatrix[std::make_pair(row,col)] = srcMat[src];
      }
    }
  }
}

std::shared_ptr<CMatrix> CSparse::clone() const
{
  return std::shared_ptr<CMatrix>{new CSparse(*this)};
}

bool CSparse::insert(const CDimensions &pos, double val)
{
  if (pos.m_rows >= m_dim.m_rows ||
     pos.m_cols >= m_dim.m_cols) { return false; }

  if (val == 0)
    m_sMatrix.erase(std::make_pair(pos.m_rows, pos.m_cols));
  else
    m_sMatrix[std::make_pair(pos.m_rows, pos.m_cols)] = val;
  return true;
}

/* if the element does not exist but its
 * coordinates are in the range, then return zero. */
double CSparse::element(const CDimensions &pos) const
{
  if (pos.m_rows >= m_dim.m_rows ||
      pos.m_cols >= m_dim.m_cols)
    throw std::invalid_argument("Position out of "
                                "the matrix range!");

  auto elemIt = m_sMatrix.find(std::make_pair(pos.m_rows, pos.m_cols));

  if (elemIt != m_sMatrix.end())
    return elemIt->second;
  else
    return 0;
}

void CSparse::print(std::ostream &os) const
{
  os << "{{";
  for (size_t row = 0; row < m_dim.m_rows; ++row)
  {
    if (row > 0) { os << " {"; }
    for (size_t col = 0; col < m_dim.m_cols; ++col)
    {
      if (col == m_dim.m_cols - 1)
        os << std::setw(12) << element({row,col});
      else
        os << std::setw(12) << element({row,col}) << ",";
    }
    if (row == m_dim.m_rows - 1)
      os << "}}" << std::endl;
    else
      os << "}," << std::endl;
  }
}

std::vector<double> CSparse::getVectorForm() const
{
  std::vector<double> copiedMatrix;

  for (size_t row = 0; row < dimensions().m_rows; ++row)
    for (size_t col = 0;col < dimensions().m_cols; ++col)
      copiedMatrix.push_back(element({row,col}));

  return copiedMatrix;
}

std::vector<double> CSparse::getRow(size_t row) const
{
  std::vector<double> rowSparse;
  if (row >= m_dim.m_rows)
    throw std::invalid_argument("Row's index out of range!");

  for (size_t i = 0; i < m_dim.m_cols; ++i)
    rowSparse.push_back(element({row, i}));

  return rowSparse;
}