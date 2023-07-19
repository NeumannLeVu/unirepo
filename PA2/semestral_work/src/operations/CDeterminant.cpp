#include "CDeterminant.h"
#include <stdexcept>

/* the determinant is being calculated by
 * multiplication of the values on diagonal from
 * the gem of the given matrix  */
matrixPtr CDeterminant::calculate(matrixPtr m_matX, matrixPtr m_matY)
{
  if (m_matX->dimensions().m_rows != m_matX->dimensions().m_cols)
    throw std::invalid_argument("The matrix is not a squared matrix"
                                " in operation determinant!\n");

  auto matX_gem = gem.calculate(m_matX);
  double m_det = 1;
  /* the sign of determinant is also given by the
   * number of swaps in gem */
  size_t m_sign = gem.NumOfSwaps() % 2;
  m_resMatDim = {1,1};
  m_resMat = new CDense (m_resMatDim,{{}});

  for (size_t index = 0; index < m_matX->dimensions().m_rows; ++index)
  {
    m_det *= matX_gem->element({index,index});
  }
  if (m_sign) { m_det *= (-1); }
  m_resMat->insert({0,0},m_det);

  return matrixPtr(m_resMat);
}