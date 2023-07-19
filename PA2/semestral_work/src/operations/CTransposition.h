#pragma once
#include "COperation.h"

/**
 * An inhereted operation class that creates the
 * transpose of a matrix by flipping the values
 * over its diagonal.
 */
class CTransposition : public COperation
{
  public:
    /**
     * Switch rows and column of each element.
     * @param[in] m_matX a pointer to a matrix.
     * @param[in] m_matY nullptr.
     * @return a pointer to the transposed matrix.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};