#include "CMatrix.h"
#include <stdexcept>

CMatrix::CMatrix(const CDimensions &dim,
                 const std::vector<double> &rawMat)
         : m_dim(dim)
{
  if (!dim.size())
    throw std::invalid_argument("The size of CMatrix"
                                " cannot be zero!\n");
  if (rawMat.size() > dim.size())
    throw std::invalid_argument("The source matrix has more values"
                                " than declared dimensions!\n");
}

const CDimensions &CMatrix::dimensions() const
{
  return m_dim;
}

std::ostream & operator<<(std::ostream &os, const CMatrix & m)
{
  m.print(os);
  return os;
}
