#include "CMerge.h"

matrixPtr CMerge::calculate(matrixPtr m_matX, matrixPtr m_matY)
{
  if (m_matX->dimensions().m_rows != m_matY->dimensions().m_rows)
    throw std::invalid_argument("Matrices have different rows"
                                " in operation merge!\n");

  m_resMatDim = {m_matX->dimensions().m_rows,
              m_matX->dimensions().m_cols + m_matY->dimensions().m_cols};
  m_resMat = (new CDense (m_resMatDim, {{}}));

  for (size_t row = 0; row < m_resMatDim.m_rows; ++row)
  {
    for (size_t col = 0; col < m_resMatDim.m_cols; ++col)
    {
      /* if the number of columns of the new
       * matrix reaches the number of the first
       * one, then the second one will be read */
      if (col < m_matX->dimensions().m_cols)
      {
        m_resMatVal = m_matX->element({row,col});
        m_resMat->insert({row,col}, m_resMatVal);
      }
      else
      {
        m_resMatVal = m_matY->element({row,col - m_matX->dimensions().m_cols});
        m_resMat->insert({row,col}, m_resMatVal);
      }
    }
  }

  return matrixPtr(m_resMat);
}
