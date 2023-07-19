#pragma once
#include <memory>
#include "../matrices/CMatrix.h"
#include "../matrices/CDense.h"
#include "../matrices/CDimensions.h"
#include <cmath>
#include <cfloat>
#include <limits>

typedef std::shared_ptr<CMatrix> matrixPtr;

/**
 * An abstract operation class that represents
 * all operations upon matrices.
 */
class COperation 
{
  protected:
    CDense * m_resMat = nullptr;
    CDimensions m_resMatDim{};
    double m_resMatVal = 0;
    /**
     * Any absolute value of the number less than
     * 2.27374e-13 is considered to be zero!
     * @param[in] val
     * @return true if the value is considered
     * as zero, else false.
     */
    static bool isEqualToZero(const double &valA)
    {
      return std::fabs(valA) <= 1024 * std::numeric_limits<double>::epsilon();
    };
  public:
    virtual ~COperation() = default;
    /**
     * The result of each operation is stored
     * into a new matrix.
     * @param[in] m_matX a pointer to the first
     * matrix.
     * @param[in] m_matY a pointer to the second
     * matrix, for unary operations nullptr.
     * @return a pointer to the result matrix.
     */
    virtual matrixPtr calculate(matrixPtr m_matX,
                                matrixPtr m_matY = nullptr) = 0;
};