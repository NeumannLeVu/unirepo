#include <iomanip>
#include "CDense.h"

/* if there are fewer values then the dimensions
 * zeros will be added */
CDense::CDense(const CDimensions &dim,
               const std::vector<double> &srcMat)
        : CMatrix(dim,srcMat)
{
  size_t srcMaxIndex = srcMat.size();
  for (size_t row = 0, src = 0; row < m_dim.m_rows; ++row)
  {
    m_dMatrix.emplace_back();
    for (size_t col = 0; col < m_dim.m_cols; ++col, ++src)
    {
      if (src >= srcMaxIndex)
        m_dMatrix[row].push_back(0);
      else
        m_dMatrix[row].push_back(srcMat[src]);
    }
  }
}

std::shared_ptr<CMatrix> CDense::clone() const
{
  return std::shared_ptr<CMatrix>{new CDense(*this)};
}

bool CDense::insert(const CDimensions &pos, double val)
{
  if (pos.m_rows >= m_dim.m_rows || pos.m_cols >= m_dim.m_cols)
    return false;
  /* to not store -0 */
  if (val==0) { val=0; }

  m_dMatrix[pos.m_rows][pos.m_cols] = val;

  return true;
}

double CDense::element(const CDimensions &pos) const
{
  if (pos.m_rows >= m_dim.m_rows ||
      pos.m_cols >= m_dim.m_cols)
    throw std::invalid_argument("Position out of "
                                "the matrix range!\n");

  return m_dMatrix[pos.m_rows][pos.m_cols];
}

void CDense::print(std::ostream &os) const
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

std::vector<double> CDense::getVectorForm() const
{
  std::vector<double> copiedMatrix;

  for (size_t row = 0; row < dimensions().m_rows; ++row)
    for (size_t col = 0;col < dimensions().m_cols; ++col)
      copiedMatrix.push_back(element({row,col}));

  return copiedMatrix;
}

std::vector<double> CDense::getRow(size_t row) const
{
  if (row >= m_dim.m_rows)
    throw std::invalid_argument("Row's index out of range!");
  return m_dMatrix[row];
}
