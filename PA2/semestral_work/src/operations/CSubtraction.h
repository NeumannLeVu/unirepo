#pragma once
#include "COperation.h"

/**
 * An inhereted operation class that subtract two
 * matrices. The result matrix elements are
 * created by subtracting values from the given
 * matrices on the same coordinates.
 */
class CSubtraction : public COperation
{
  public:
    /**
     * @throw std::invalid_arguments if the
     * matrices have different dimensions.
     * @param[in] m_matX a pointer to a matrix.
     * @param[in] m_matY a pointer to a matrix.
     * @return a pointer to the result matrix.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};