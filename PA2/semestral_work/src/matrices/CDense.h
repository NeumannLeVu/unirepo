#pragma once
#include <vector>
#include <memory>
#include "CMatrix.h"

/**
 * An inhereted class from CMatrix that stores
 * dense matrices in a 2D vector of doubles.
 */
class CDense : public CMatrix 
{
  private:
    std::vector<std::vector<double>> m_dMatrix;
  public:
    /**
     * Initialize the 2D by given values and its
     * matrix dimensions by dimensions.
     * @param[in] dim struct of rows and columns.
     * @param[in] srcMat a vector of initial
     * values.
     */
    CDense(const CDimensions &dim, const std::vector<double> &srcMat);
    /**
     * Create a deep copy of the dense matrix.
     * @return a base matrix pointer to the dense
     * matrix copy.
     */
    std::shared_ptr<CMatrix> clone() const override;
    /**
     * Insert a new value to the 2D vector by a
     * given position.
     * @param[in] pos the value position (struct
     * of rows and columns).
     * @param[in] val a value to be inserted.
     * @return false if the coordinates were out
     * of range, else true and insert it.
     */
    bool insert(const CDimensions &pos, double val) override;
    /**
     * Access to a value from the 2D vector by a
     * given position.
     * @throw std::invalid_argument if the
     * position was out of the matrix range.
     * @param[in] pos the value position (struct
     * of rows and columns).
     * @return a copy of the value.
     */
    double element(const CDimensions &pos) const override;
    /**
     * Print out all matrix values with a bracket
     * format to a given ostream.
     * @param os a given ostream.
     */
    void print(std::ostream &os) const override;
    /**
     * Push all matrix values to a vector.
     * @return a vector of copied matrix values.
     */
    std::vector<double> getVectorForm() const override;
    /**
     * Push all row matrix values to a vector.
     * @return a vector of copied row values.
     */
    std::vector<double> getRow(size_t row) const override;
};