#include "CSplit.h"

matrixPtr CSplit::calculate(matrixPtr m_matX, matrixPtr m_matY)
{
  /* dimension variables are used for better code
   * clarity */
  size_t rowY = m_matY->dimensions().m_rows,
         rowX = m_matX->dimensions().m_rows,
         colY = m_matY->dimensions().m_cols,
         colX = m_matX->dimensions().m_cols;

  if (rowY > rowX || colY > colX)
    throw std::invalid_argument("The result matrix would be out range"
                                " in the operation split!\n");
  m_resMatDim = m_matY->dimensions();
  for (size_t row = 0; row < m_resMatDim.m_rows; ++row)
    for (size_t col = 0; col < m_resMatDim.m_cols; ++col)
    {
      m_resMatVal = m_matX->element({row,col});
      m_matY->insert({row,col}, m_resMatVal);
    }

  return m_matY;
}