#include "CRank.h"
#include <stdexcept>

size_t CRank::minOfRowOrCol (const CDimensions & dim)
{
  return dim.m_rows < dim.m_cols ? dim.m_rows : dim.m_cols;
}

size_t CRank::zeroRows(const std::vector<double> &matRow)
{
  for (double col : matRow)
    if (col != 0) { return 0; }
  return 1;
}

matrixPtr CRank::calculate(matrixPtr m_matX, matrixPtr m_matY)
{
  m_resMatDim = {1,1};
  m_resMat = new CDense (m_resMatDim,{{}});
  m_minOfDim = minOfRowOrCol(m_matX->dimensions());
  m_numbOfZeroRows = 0;
  auto matX_gem = m_gem.calculate(m_matX);

  for (size_t row = 0; row < m_minOfDim; ++row)
    m_numbOfZeroRows += zeroRows(matX_gem->getRow(row));

  m_rank = m_minOfDim - m_numbOfZeroRows;
  m_resMat->insert({0,0},static_cast<double>(m_rank));

  return matrixPtr(m_resMat);
}