#include "CAddition.h"
#include <stdexcept>

matrixPtr CAddition::calculate(matrixPtr m_matX, matrixPtr m_matY)
{
  if (m_matX->dimensions() != m_matY->dimensions())
    throw std::invalid_argument("The matrices have different dimensions"
                                " in operation addition!\n");

  m_resMatDim = m_matX->dimensions();
  m_resMat = new CDense (m_resMatDim,{{}});

  for (size_t row = 0; row < m_matX->dimensions().m_rows; ++row)
    for (size_t col = 0; col < m_matX->dimensions().m_cols; ++col)
    {
      m_resMatVal = m_matX->element({row,col}) + m_matY->element({row,col});
      /* check precision of values close to zero */
      if (isEqualToZero(m_resMatVal)) { m_resMatVal = 0; }
      m_resMat->insert({row,col}, m_resMatVal);
    }

  return matrixPtr(m_resMat);
}