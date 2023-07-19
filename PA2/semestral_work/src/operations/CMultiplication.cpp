#include "CMultiplication.h"
#include <stdexcept>

double CMultiplication::scalarMul(std::vector<double> rowX,
                                  std::vector<double> rowY)
{
  double newValue = 0;
  for (size_t i = 0; i < rowX.size(); ++i)
    newValue += (rowX[i] * rowY[i]);
  return newValue;
}

matrixPtr CMultiplication::calculate(matrixPtr m_matX, matrixPtr m_matY)
{
  if (m_matX->dimensions().m_cols != m_matY->dimensions().m_rows)
    throw std::invalid_argument("The first matrix has different column size "
                                "with the second matrix row size in operation multiplication!\n");

  m_resMatDim = {m_matX->dimensions().m_rows,
                 m_matY->dimensions().m_cols};
  m_resMat = new CDense (m_resMatDim,{{}});
  /* the second matrix is transposed, so the
   * columns can be represented as rows in scalar
   * multiplication */
  matrixPtr matY_tra = tran.calculate(m_matY->clone());

  for (size_t rowX = 0; rowX < m_matX->dimensions().m_rows; ++rowX)
    for (size_t rowY = 0; rowY < matY_tra->dimensions().m_rows; ++rowY)
    {
      m_resMatVal = scalarMul(m_matX->getRow(rowX),
                              matY_tra->getRow(rowY));
      if (isEqualToZero(m_resMatVal)) { m_resMatVal = 0; }
      m_resMat->insert({rowX,rowY}, m_resMatVal);
    }

  return matrixPtr(m_resMat);
}