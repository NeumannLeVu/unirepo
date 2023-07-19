#pragma once
#include "COperation.h"

/**
 * An inhereted operation class that adds two
 * matrices. The result matrix elements are
 * created by adding values from the given
 * matrices on the same coordinates.
 */
class CAddition : public COperation
{
  public:
    /**
     * Add two matrices to the result matrix.
     * @throw std::invalid_argument if the
     * matrices have different dimensions.
     * @param[in] m_matX a pointer to the first
     * matrix.
     * @param[in] m_matY a pointer to the second
     * matrix.
     * @return a pointer to the result matrix.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};