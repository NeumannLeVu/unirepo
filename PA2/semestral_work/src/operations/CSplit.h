#pragma once
#include "COperation.h"

/**
 * An inhereted operation class that cuts a
 * matrix by the given dimensions.
 */
class CSplit : public COperation
{
  public:
    /**
     * Split the matrix by given dimensions.
     * @throw std::invalid_argument if the given
     * dimensions are out of the matrix range.
     * @param m_matX a pointer to a matrix.
     * @param m_matY a pointer to the result
     * matrix with the dimension of the cut.
     * @return _m_matY_.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};