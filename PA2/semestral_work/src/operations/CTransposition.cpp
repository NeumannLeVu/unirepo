#include "CTransposition.h"
#include <stdexcept>

matrixPtr CTransposition::calculate(matrixPtr m_matX, matrixPtr m_matY)
{
  m_resMatDim = {m_matX->dimensions().m_cols, m_matX->dimensions().m_rows};
  m_resMat = new CDense (m_resMatDim,{{}});

  for (size_t row = 0; row < m_matX->dimensions().m_rows; ++row)
    for (size_t col = 0; col < m_matX->dimensions().m_cols; ++col)
    {
      m_resMatVal = m_matX->element({row,col});
      m_resMat->insert({col,row}, m_resMatVal);
    }

  return matrixPtr(m_resMat);
}