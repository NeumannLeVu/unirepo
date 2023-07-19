#include "CInversion.h"

double CInversion::sign(const size_t &row, const size_t &col)
{
  if ((row + col) % 2) { return -1; }
  return 1;
}

void CInversion::createSubMat(const size_t &rowNotToTake,
                              const size_t &colNotToTake,
                              const matrixPtr& m_matX)
{
  double value;
  for (size_t origMatRow = 0, subRow = 0; origMatRow < m_resMatDim.m_rows; ++origMatRow)
  {
    if (origMatRow == rowNotToTake) { continue; }
    for (size_t origMatCol = 0, subCol = 0; origMatCol < m_resMatDim.m_cols; ++origMatCol)
    {
      if (origMatCol == colNotToTake) { continue; }
      value = m_matX->element({origMatRow,origMatCol});
      m_subMat->insert({subRow,subCol},value);
      ++subCol;
    }
    ++subRow;
  }
}

/* the inverse of the matrix is created by the
 * inverse of its determinant multiply by its
 * adjugated form (the transposed matrix where
 * each element is the determinant of the sub
 * matrix and sign of its position) */
/* further info at: https://en.wikipedia.org/wiki/Invertible_matrix */

matrixPtr CInversion::calculate(matrixPtr m_matX, matrixPtr m_matY)
{
  if (m_matX->dimensions().m_rows != m_matX->dimensions().m_cols)
    throw std::invalid_argument("The matrix is not a square matrix"
                                " in operation inversion!\n");
  m_matDet = m_detOp.calculate(m_matX)->element({0,0});
  if (m_matDet == 0)
    throw std::invalid_argument("The matrix is not invertible because"
                                " its det = 0 in operation determinant!\n");

  m_resMatDim = m_matX->dimensions();
  m_resMat = new CDense (m_resMatDim,{{}});

  /* if the matrix is 1x1, its inverse is only
   * the inverse of its determinant */
  if (m_resMatDim.size() == 1)
  {
    m_resMatVal = 1/(m_detOp.calculate(m_matX)->element({0,0}));
    m_resMat->insert({0,0},m_resMatVal);
  }
  else
  {
    m_subDim = {m_resMatDim.m_rows-1, m_resMatDim.m_cols-1};
    m_subMat = matrixPtr(new CDense (m_subDim,{{}}));

    for (size_t row = 0; row < m_resMatDim.m_rows; ++row)
    {
      for (size_t col = 0; col < m_resMatDim.m_cols; ++col)
      {
        createSubMat(row,col, m_matX);
        m_subDet = m_detOp.calculate(m_subMat)->element({0,0});
        m_resMatVal = sign(row+1,col+1) * (m_subDet / m_matDet);
        /* check precision of values close to zero */
        if (isEqualToZero(m_resMatVal)) { m_resMatVal = 0; }
        m_resMat->insert({row,col},m_resMatVal);
      }
    }
  }

  return m_tranOp.calculate(matrixPtr(m_resMat));
}