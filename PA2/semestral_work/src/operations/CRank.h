#pragma once
#include "COperation.h"
#include "CGEM.h"

/**
 * An inhereted operation class that calculates
 * the rank of a matrix, by giving the number of
 * non-zero rows. Row counting stops till the
 * lesser number of either rows or columns.
 */
class CRank : public COperation
{
  private:
    size_t m_rank{};
    size_t m_numbOfZeroRows{};
    size_t m_minOfDim{};
    CGEM m_gem;
    /**
     * Compare the value of rows and columns.
     * @param dim matrix dimensions (struct of
     * rows and columns).
     * @return the lesser value of either rows or
     * columns.
     */
    static size_t minOfRowOrCol (const CDimensions & dim);
    /**
     * Count the number of zeros in a row.
     * @param matRow a vector of the row values.
     * @return 1 if the row contains only zeros,
     * else 0.
     */
    static size_t zeroRows(const std::vector<double> &matRow);
  public:
    /**
     * Count the number of rows till the lesser
     * value of either row or column.
     * @param m_matX a pointer to a matrix.
     * @param m_matY nullptr.
     * @return a pointer to the result matrix
     * that stores the rank.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};