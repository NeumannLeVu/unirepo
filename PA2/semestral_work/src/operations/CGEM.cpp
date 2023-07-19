#include "CGEM.h"

void CGEM::swapRows(size_t firstRow, size_t secondRow)
{
//  m_matrix_gem->getRow(firstRow).swap(m_matrix_gem->getRow(secondRow));

  double firstValue, secondValue;

  for (size_t col = 0; col < m_matrix_gem->dimensions().m_cols; ++col)
  {
    firstValue = m_matrix_gem->element({firstRow,col});
    secondValue = m_matrix_gem->element({secondRow,col});

    m_matrix_gem->insert({firstRow,col}, secondValue);
    m_matrix_gem->insert({secondRow,col},firstValue);
  }
}

/* the top row is assumed to be the first pivot */
bool CGEM::partialPivoting(size_t pivotRow, size_t col)
{
  size_t lowestRow = m_matrix_gem->dimensions().m_rows - 1;
  double rowFirstVal,
         pivotFirstVal = m_matrix_gem->element({pivotRow,col});

  for (size_t row = lowestRow; row > pivotRow; --row)
  {
    rowFirstVal = m_matrix_gem->element({row,col});
    if (rowFirstVal != 0)
    {
      if (std::fabs(rowFirstVal) > std::fabs(pivotFirstVal))
      {
        pivotFirstVal = rowFirstVal;
        swapRows(row, pivotRow);
        m_swapCounter++;
      }
    }
  }

  return pivotFirstVal != 0;
}

size_t CGEM::NumOfSwaps() const
{
  return m_swapCounter;
}

/* using partial pivoting to avoid division by
 * values close to zero */
matrixPtr CGEM::calculate(matrixPtr m_matX, matrixPtr m_matY)
{
  m_matrix_gem = m_matX->clone();
  m_resMatDim = m_matrix_gem->dimensions();
  m_swapCounter = 0;
  double coefficient, rowFirstVal, pivotFirstVal,
         valueOfRow, valueOfPivot;
  size_t pivotRow = 0, pivotCol = 0;

  /* subtract each row by the multiple of the
   * pivot row */
  for (; pivotRow < m_resMatDim.m_rows && pivotCol < m_resMatDim.m_cols; ++pivotCol)
  {
    /* if the greatest value in the column is
     * a non-zero number, then after the
     * subtraction decrease the pivot/top row */
    if (partialPivoting(pivotRow, pivotCol))
    {
      for (size_t row = pivotRow + 1; row < m_resMatDim.m_rows; ++row)
      {
        rowFirstVal = m_matrix_gem->element({row,pivotCol});
        pivotFirstVal = m_matrix_gem->element({pivotRow,pivotCol});
        coefficient = rowFirstVal / pivotFirstVal;
        for (size_t col = pivotCol; col < m_resMatDim.m_cols; ++col )
        {
          valueOfRow = m_matrix_gem->element({row,col});
          valueOfPivot = m_matrix_gem->element({pivotRow,col});
          m_resMatVal = valueOfRow - valueOfPivot * coefficient;
          if (isEqualToZero(m_resMatVal)) { m_resMatVal = 0; }
          m_matrix_gem->insert({row,col},m_resMatVal);
        }
      }
      ++pivotRow;
    }
    /* else the greatest value in the column is
     * not a non-zero number, then stay on the
     * same pivot/top row */
  }

  return m_matrix_gem;
}