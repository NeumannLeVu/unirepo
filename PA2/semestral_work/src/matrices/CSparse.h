#pragma once
#include <map>
#include <utility>
#include <functional>
#include "CMatrix.h"

/**
 * An inhereted class from CMatrix that stores
 * sparse matrices in a map of values and its
 * coordinates.
 */
class CSparse : public CMatrix 
{
  private:
    std::map <std::pair<size_t,size_t>, double> m_sMatrix;
  public:
    /**
     * Initialize the map by given values and its
     * matrix dimensions by dimensions. If a
     * given value is zero, then it is ignored.
     * @param[in] dim struct of rows and columns.
     * @param[in] srcMat a vector of initial
     * values.
     */
    CSparse(const CDimensions &dim, const std::vector<double> &srcMat);
    /**
     * Create a deep copy of the sparse matrix.
     * @return a base matrix pointer to the
     * sparse matrix copy.
     */
    std::shared_ptr<CMatrix> clone() const override;
    /**
     * Insert a new value to the map by a given
     * position. If a given value is 0, then
     * it will not store the value.
     * @param[in] pos the value position (struct
     * of rows and columns).
     * @param[in] val a value to be inserted.
     * @return false if the coordinates were out
     * of range, else true and insert it.
     */
    bool insert(const CDimensions &pos, double val) override;
    /**
     * Access to a value from the map by a given
     * position. If insert 0 and the element was
     * a non-zero value then remove it.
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