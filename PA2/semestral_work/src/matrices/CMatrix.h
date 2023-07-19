#pragma once
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "CDimensions.h"

/**
 * An abstract class for representing matrices.
 * Neither rows or columns should be zero!
 */
class CMatrix 
{
  protected:
    CDimensions m_dim;
  public:
    /**
     * Initialize the matrix dimensions by given
     * dimensions.
     * @throw std::invalid_argument if either of
     * the dimension is equal to zero.
     * @throw std::invalid_argument if there are
     * more values than its size.
     * @param[in] dim struct of rows and columns.
     * @param[in] rawMat a vector of values.
     */
    CMatrix(const CDimensions &dim,
            const std::vector<double> &rawMat);
    virtual ~CMatrix() = default;
    /**
     * Create a deep copy of the asked matrix.
     * @return a pointer to the matrix copy.
     */
    virtual std::shared_ptr<CMatrix> clone() const = 0;
    /**
     * Access to the matrix dimensions (struct of
     * rows and columns).
     * @return _m_dim_.
     */
    const CDimensions &dimensions() const;
    /**
     * Insert a new value to the matrix by a
     * given position.
     * @param[in] pos the value position (struct
     * of rows and columns).
     * @param[in] val a value to be inserted.
     * @return false if the coordinates were out
     * of range, else true and insert it.
     */
    virtual bool insert(const CDimensions &pos, double val) = 0;
    /**
     * Access to a value from the matrix by a
     * given position.
     * @throw std::invalid_argument if the
     * position was out of the matrix range.
     * @param[in] pos the value position (struct
     * of rows and columns).
     * @return a copy of the value.
     */
    virtual double element(const CDimensions &pos) const = 0;
    /**
     * Print out all matrix values to an ostream.
     * @param[out] os a reference to an ostream.
     */
    virtual void print(std::ostream &os) const = 0;
    /**
     * Access to all matrix values in a vector.
     * @return a vector of copied matrix values.
     */
    virtual std::vector<double> getVectorForm() const = 0;
    /**
     * Access to all matrix values in a given row.
     * @param[in] row the row index.
     * @return a vector of the copied row values.
     */
    virtual std::vector<double> getRow(size_t row) const = 0;
};

/**
 * Print all values of a matrix to ostream.
 * @param[in,out] os - a reference to the ostream.
 * @param[in] m - a reference to the matrix.
 * @return ostream with the printed matrix.
 */
std::ostream & operator<<(std::ostream &os, const CMatrix & m);