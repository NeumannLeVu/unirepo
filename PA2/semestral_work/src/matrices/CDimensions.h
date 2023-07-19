#pragma once
#include <iostream>

/**
 * A struct that stores the dimensions of the
 * matrix as rows and columns.
 */
struct CDimensions
{
  /**
   * matrix rows and values.
   */
  size_t m_rows;
  size_t m_cols;
  /**
   * Initialize the matrix rows and columns by
   * default values.
   */
  CDimensions() = default;
  /**
   * Initialize the matrix rows and columns by
   * given values.
   * @param[in] rows - the number of rows.
   * @param[in] cols - the number of columns.
   */
  CDimensions(const size_t &rows, const size_t &cols);
  /**
   * Multiply matrix rows and columns as the
   * matrix size.
   * @return the multiple value.
   */
  size_t size() const;
  /**
   * Compare dimensions by comparing rows with
   * other rows and columns with other columns.
   * @param[in] other dimensions of the other
   * matrix.
   * @return true if both values are equal, else
   * false.
   */
  bool operator==(const CDimensions &other) const;
  /**
   * Negation of the operator ==.
   * @param[in] other dimensions of the other
   * matrix.
   * @return true if at least one value is not
   * equal, else false.
   */
  bool operator!=(const CDimensions &other) const;
};