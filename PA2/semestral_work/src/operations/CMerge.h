#pragma once
#include "COperation.h"

/**
 * An inhereted operation class that merges two
 * matrices with equal rows.
 */
class CMerge : public COperation
{
  public:
    /**
     * Merge two matrices.
     * @throw std::invalid_argument if the
     * matrices have different rows
     * @param[in] m_matX a pointer to the first
     * matrix.
     * @param[in] m_matY a pointer to the second
     * matrix.
     * @return a pointer to the merged matrix.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};