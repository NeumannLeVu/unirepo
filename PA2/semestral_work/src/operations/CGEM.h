#pragma once
#include "COperation.h"

/**
 * An inhereted operation class that converts a
 * matrix to the upper triangular form using the
 * Gauss Elimination Method, further info at:
 * https://en.wikipedia.org/wiki/Gaussian_elimination.
 */
class CGEM : public COperation
{
  private:
    matrixPtr m_matrix_gem;
    size_t m_swapCounter;
    /**
     * Swap the m_matrix_gem rows.
     * @param[in] firstRow the first row index.
     * @param[in] secondRow the second row index.
     */
    void swapRows (size_t firstRow,
                   size_t secondRow);
    /**
     * Search for the greatest non-zero row as
     * the pivot row and swap it with the top row,
     * then increase the amount of m_swapCounter.
     * @param[in] pivotRow the pivot row index.
     * @param[in] col the column index that uses
     * pivoting.
     * @return true if rows need to be swapped,
     * else false.
     */
    bool partialPivoting(size_t pivotRow, size_t col);
  public:
    /**
     * Keep the number of swaps.
     * @return _m_swapCounter_.
     */
    size_t NumOfSwaps() const;
    /**
     * Convert the given matrix to the upper
     * triangular form.
     * @param m_matX a pointer to a matrix.
     * @param m_matY nullptr.
     * @return a pointer to the matrix in the
     * upper triangular matrix form.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};