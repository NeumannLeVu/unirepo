#pragma once
#include "COperation.h"
#include "CDeterminant.h"
#include "CTransposition.h"

/**
 * An inhereted operation class that creates the
 * inverse of a matrix. An invertible matrix must
 * be squared and its multiplication with its
 * inverse results in the identity matrix.
 */
class CInversion : public COperation
{
  private:
    double m_matDet{};
    double m_subDet{};
    CDimensions m_subDim{0,0};
    CDeterminant m_detOp;
    CTransposition m_tranOp;
    matrixPtr m_subMat;
    /**
     * Create a sub matrix without the given row
     * and column.
     * @param rowNotToTake the row index to avoid.
     * @param colNotToTake the column index to
     * avoid.
     * @param m_matX - the given matrix.
     */
    void createSubMat(const size_t &rowNotToTake,
                      const size_t &colNotToTake,
                      const matrixPtr &m_matX);
    /**
     * Each element has a sign determined by its
     * position by (-1)^(row+col).
     * @param row the row index.
     * @param col the column index.
     * @return the sign of the position.
     */
    static double sign(const size_t &row, const size_t &col);
  public:
    /**
     * Invert the given matrix.
     * @throw std::invalid_argument if the matrix
     * is not an invertible matrix.
     * @param m_matX a pointer to a matrix.
     * @param m_matY nullptr.
     * @return a pointer the inverted matrix.
     */
    matrixPtr calculate(matrixPtr m_matX,
                        matrixPtr m_matY = nullptr) override;
};