#pragma once
#include "COperation.h"
#include "CGEM.h"

/**
 * An inhereted operation class that calculates
 * the determinant of a matrix using the GEM. The
 * result matrix stores the determinant of the
 * given matrix.
 */
class CDeterminant : public COperation
{
  private:
    CGEM gem;
  public:
    /**
     * Calculate the determinant of the matrix.
     * @throw std::invalid_argument if the matrix
     * is not a squared one.
     * @param[in] m_matX a pointer to a matrix.
     * @param[in] m_matY nullptr.
     * @return a pointer to the result matrix.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};