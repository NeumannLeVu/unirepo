#pragma once
#include "COperation.h"
#include "CTransposition.h"

/**
 * An inhereted operation class that multiplies
 * two matrices where the result elements are the
 * scalar multiplication of the first matrix row
 * and the second matrix column.
 */
class CMultiplication : public COperation
{
  private:
    CTransposition tran;
    /**
     * Sums all the multiple of elements in the
     * same position in the given rows.
     * @param[in] rowX - values of the given row.
     * @param[in] rowY - values of the given row.
     * @return the sum value.
     */
    static double scalarMul(std::vector<double> rowX,
                            std::vector<double> rowY);
  public:
    /**
     * Multiply two matrices.
     * @throw std::invalid_argument if the
     * matrices have different the first one's
     * column size with the second one's row size
     * @param[in] m_matX a pointer to the first
     * matrix.
     * @param[in] m_matY a pointer to the second
     * matrix.
     * @return a pointer to the result matrix.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};