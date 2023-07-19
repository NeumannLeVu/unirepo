#include "CCommand.h"
#include <fstream>
#include <stdexcept>
#include "./matrices/CSparse.h"
#include "./operations/CAddition.h"
#include "./operations/CSubtraction.h"
#include "./operations/CTransposition.h"
#include "./operations/CMultiplication.h"
#include "./operations/CRank.h"
#include "./operations/CMerge.h"
#include "./operations/CSplit.h"
#include "./operations/CDeterminant.h"
#include "./operations/CInversion.h"

/* redefine a class template of numeric_limits<T> */
typedef std::numeric_limits<std::streamsize> NUM_LIMITS;

CCommand::CCommand()
: m_dimensions({0,0})
{
  m_operations.addData("add", operationPtr(new CAddition));
  m_operations.addData("sub", operationPtr(new CSubtraction));
  m_operations.addData("tra", operationPtr(new CTransposition));
  m_operations.addData("mul", operationPtr(new CMultiplication));
  m_operations.addData("rank", operationPtr(new CRank));
  m_operations.addData("mer", operationPtr(new CMerge));
  m_operations.addData("spl", operationPtr(new CSplit));
  m_operations.addData("gem", operationPtr(new CGEM));
  m_operations.addData("det", operationPtr(new CDeterminant));
  m_operations.addData("inv", operationPtr(new CInversion));
}

bool CCommand::readMatrixMetaData(size_t option)
{
  switch (option)
  {
    case 1:
      std::cout << "enter matrix name:" << std::endl;
      if (!(std::cin >> m_matrixA))
        return false;
      break;
    case 2:
      std::cout << "enter matrix names:" << std::endl;
      if (!(std::cin >> m_matrixA >> m_matrixB))
        return false;
      break;
    case 3:
      std::cout << "enter matrix name and dimensions:" << std::endl;
      if (!(std::cin >> m_matrixA >> m_dimensions.m_rows >> m_dimensions.m_cols))
        return false;
      break;
    default:
      std::cout << "enter matrix name and file name:" << std::endl;
      if (!(std::cin >> m_matrixA >> m_filename))
        return false;
      m_filename = "./examples/"+m_filename;
  }
  if (std::cin.eof()) {return false;}
  return true;
}

bool CCommand::readFile(std::vector<double> &rawMatrix)
{
  std::cout << "Enter file name:" << std::endl;
  if (!(std::cin >> m_filename)) {return false;}
  m_filename = "./examples/"+m_filename;
  std::ifstream matFile (m_filename);
  if (!matFile)
    throw std::invalid_argument("Cannot load "+m_filename+"\n");

  if (!(matFile >> m_matrixA) ||
      !(matFile >> m_dimensions.m_rows) ||
      !(matFile >> m_dimensions.m_cols))
    throw std::invalid_argument("Cannot load the matrix name "
                                "or dimensions from the file!\n");
  double value;
  for (size_t loadNum = 0; loadNum < m_dimensions.size(); ++loadNum)
  {
    if (matFile >> value)
      rawMatrix.push_back(value);
    else if (matFile.eof())
      break;
    else
      throw std::invalid_argument("Cannot load a value that is "
                                  "not a number from the file!\n");
  }
  matFile.close();
  return true;
}

bool CCommand::readValues(std::vector<double> &rawMatrix)
{
  std::cout << "enter matrix values:" << std::endl;
  std::string input;
  double value;

  for (size_t loadNum = 0; loadNum < m_dimensions.size(); ++loadNum)
  {
    if (std::cin >> value)
    {
      rawMatrix.push_back(value);
    }
    else if (std::cin.eof())
    {
      return false;
    }
    else
    {
      /* if a value cannot be loaded, then reset
       * cin state and read till '\n' */
      std::cin.clear();
      std::cin.ignore(NUM_LIMITS::max(), '\n');
      throw std::invalid_argument("Cannot load a value that is "
                                  "not a number from the terminal!\n");
    }
  }
  return true;
}

bool CCommand::checkDensity(const std::vector<double> &rawMatrix) const
{
  size_t amountOfZeros = 0,
         notWritten = m_dimensions.size() - rawMatrix.size();

  for (const auto & value : rawMatrix)
  {
    if (value == 0)
      amountOfZeros++;
    if (amountOfZeros + notWritten > m_dimensions.size()/2)
      return false;
  }
  return true;
}

bool CCommand::createMatrix(std::vector<double> &rawMatrix)
{
  if (checkDensity(rawMatrix))
  {
    if (!m_matrices.addData(m_matrixA,matrixPtr(new CDense(m_dimensions,rawMatrix))))
      return false;
    std::cout << m_matrixA << " was stored as a dense matrix.\n" << std::endl;
  }
  else
  {
    if (!m_matrices.addData(m_matrixA,matrixPtr(new CSparse(m_dimensions,rawMatrix))))
      return false;
    std::cout << m_matrixA << " was stored as a sparse matrix.\n" << std::endl;
  }
  return true;
}

bool CCommand::findMatrix(const std::string &matrix) const
{
  if (!m_matrices.findData(matrix))
    return false;
  return true;
}

bool CCommand::load()
{
  std::vector<double> rawMatrix;

  try
  {
    if (!readFile(rawMatrix))
    {
      std::cout << "Failed to load the matrix!\n" << std::endl;
      return false;
    }
    if (!createMatrix(rawMatrix))
      std::cout << m_matrixA << " already exists in the database!\n" << std::endl;
    else
      std::cout << m_matrixA << " was successfully loaded from " << m_filename << "\n" << std::endl;
  }
  catch(std::invalid_argument &err)
  {
    std::cout << err.what() << std::endl;
  }
  return true;
}

bool CCommand::save()
{
  if (!readMatrixMetaData(4)) {return false;}
  if (!findMatrix(m_matrixA))
  {
    std::cout << "The matrix does not exist!\n" << std::endl;
    return true;
  }
  std::ofstream outF(m_filename);
  if (!(outF << m_matrixA << " " <<
      m_dimensions.m_rows << " " <<
      m_dimensions.m_cols << "\n"))
  {
    std::cout << "Matrix name and dimensions could not be loaded!\n" << std::endl;
    return true;
  }

  for (size_t row = 0; row < m_dimensions.m_rows; ++row)
  {
    for (size_t col = 0; col < m_dimensions.m_cols; ++col)
    {
      outF << m_matrices.getData(m_matrixA)->element({row, col}) << " ";
    }
    outF << "\n";
  }
  std::cout << m_matrixA << " was successfully saved to " << m_filename << "\n" << std::endl;
  return true;
}

bool CCommand::create()
{
  if (!readMatrixMetaData(3)) {return false;}
  std::vector<double> rawMatrix;

  try
  {
    if (!readValues(rawMatrix)) {return false;}
    if (!createMatrix(rawMatrix))
      std::cout << m_matrixA << " already exists in the database!\n" << std::endl;
  }
  catch(std::invalid_argument &err)
  {
    std::cout << err.what() << std::endl;
  }
  return true;
}

bool CCommand::print()
{
  if (!readMatrixMetaData(1)) {return false;}

  if ( !m_matrices.findData(m_matrixA) )
    std::cout << m_matrixA << " does not exist!\n" << std::endl;
  else
    std::cout << *m_matrices.getData(m_matrixA) << std::endl;
  return true;
}

bool CCommand::del()
{
  if (!readMatrixMetaData(1)) {return false;}

  if (!m_matrices.rmData(m_matrixA))
    std::cout << m_matrixA << " does not exist!\n" << std::endl;
  else
    std::cout << m_matrixA << " was removed.\n"  << std::endl;
  return true;
}

bool CCommand::add()
{
  if (!readMatrixMetaData(2)) {return false;}

  if (!findMatrix(m_matrixA) || !findMatrix(m_matrixB))
  {
    std::cout << m_matrixA << " or " << m_matrixB << " do not exist!\n" << std::endl;
  }
  else
  {
    m_resultMatrix = m_matrixA + "_add_" + m_matrixB;
    if (m_matrices.findData(m_resultMatrix))
      m_matrices.rmData(m_resultMatrix);
    try
    {
      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("add")->calculate(m_matrices.getData(m_matrixA),
                                                                m_matrices.getData(m_matrixB)));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

bool CCommand::sub()
{
  if (!readMatrixMetaData(2)) { return false; }

  if (!findMatrix(m_matrixA) || !findMatrix(m_matrixB))
  {
    std::cout << m_matrixA << " or " << m_matrixB << " do not exist!\n" << std::endl;
  }
  else
  {
    m_resultMatrix = m_matrixA + "_sub_" + m_matrixB;
    if (m_matrices.findData(m_resultMatrix))
      m_matrices.rmData(m_resultMatrix);
    try
    {
      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("sub")->calculate(m_matrices.getData(m_matrixA),
                                                                m_matrices.getData(m_matrixB)));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

bool CCommand::mul()
{
  if (!readMatrixMetaData(2)) { return false; }

  if (!findMatrix(m_matrixA) || !findMatrix(m_matrixB))
  {
    std::cout << m_matrixA << " or " << m_matrixB << " do not exist!\n" << std::endl;
  }
  else
  {
    try
    {
      m_resultMatrix = m_matrixA + "_mul_" + m_matrixB;
      if (m_matrices.findData(m_resultMatrix))
        m_matrices.rmData(m_resultMatrix);

      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("mul")->calculate(m_matrices.getData(m_matrixA),
                                                                m_matrices.getData(m_matrixB)));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

bool CCommand::tra()
{
  if (!readMatrixMetaData(1)) { return false; }

  if (!findMatrix(m_matrixA))
  {
    std::cout << m_matrixA << " does not exist!\n" << std::endl;
  }
  else
  {
    try
    {
      m_resultMatrix = m_matrixA + "_tra";
      if (m_matrices.findData(m_resultMatrix))
        m_matrices.rmData(m_resultMatrix);
      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("tra")->calculate(m_matrices.getData(m_matrixA)));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

bool CCommand::mer()
{
  if (!readMatrixMetaData(2)) { return false; }

  if (!findMatrix(m_matrixA) || !findMatrix(m_matrixB))
  {
    std::cout << m_matrixA << " or " << m_matrixB << " do not exist!\n" << std::endl;
  }
  else
  {
    try
    {
      m_resultMatrix = m_matrixA + "_mer_" + m_matrixB;
      if (m_matrices.findData(m_resultMatrix))
        m_matrices.rmData(m_resultMatrix);
      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("mer")->calculate(m_matrices.getData(m_matrixA),
                                                                m_matrices.getData(m_matrixB)));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

bool CCommand::spl()
{
  if (!readMatrixMetaData(3)) { return false; }

  if (!findMatrix(m_matrixA))
  {
    std::cout << m_matrixA << " does not exist!\n" << std::endl;
  }
  else if (m_dimensions.size() == 0)
  {
    std::cout << "The given dimensions contains zero!\n" << std::endl;
  }
  else
  {
    try
    {
      m_resultMatrix = m_matrixA + "_spl";
      matrixPtr cutMatrix {(new CDense ({m_dimensions},{{}}))};
      if (m_matrices.findData(m_resultMatrix))
        m_matrices.rmData(m_resultMatrix);
      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("spl")->calculate(m_matrices.getData(m_matrixA), cutMatrix));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

bool CCommand::gem()
{
  if (!readMatrixMetaData(1)) { return false; }

  if (!findMatrix(m_matrixA))
  {
    std::cout << m_matrixA << " does not exist!\n" << std::endl;
  }
  else
  {
    try
    {
      m_resultMatrix = m_matrixA + "_gem";
      if (m_matrices.findData(m_resultMatrix))
        m_matrices.rmData(m_resultMatrix);

      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("gem")->calculate(m_matrices.getData(m_matrixA)));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

bool CCommand::rank()
{
  if (!readMatrixMetaData(1)) { return false; }

  if (!findMatrix(m_matrixA))
  {
    std::cout << m_matrixA << " does not exist!\n" << std::endl;
  }
  else
  {
    try
    {
      m_resultMatrix = m_matrixA + "_rank";
      if (m_matrices.findData(m_resultMatrix))
        m_matrices.rmData(m_resultMatrix);

      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("rank")->calculate(m_matrices.getData(m_matrixA)));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

bool CCommand::det()
{
  if (!readMatrixMetaData(1)) { return false; }

  if (!findMatrix(m_matrixA))
  {
    std::cout << m_matrixA << " does not exist!\n" << std::endl;
  }
  else
  {
    try
    {
      m_resultMatrix = m_matrixA + "_det";
      if (m_matrices.findData(m_resultMatrix))
        m_matrices.rmData(m_resultMatrix);
      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("det")->calculate(m_matrices.getData(m_matrixA)));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

bool CCommand::inv()
{
  if (!readMatrixMetaData(1)) { return false; }

  if (!findMatrix(m_matrixA))
  {
    std::cout << m_matrixA << " does not exist!\n" << std::endl;
  }
  else
  {
    try
    {
      m_resultMatrix = m_matrixA + "_inv";
      if (m_matrices.findData(m_resultMatrix))
        m_matrices.rmData(m_resultMatrix);
      m_matrices.addData(m_resultMatrix,
                         m_operations.getData("inv")->calculate(m_matrices.getData(m_matrixA)));
      std::cout << "Operation was executed and stored as " << m_resultMatrix << std::endl;
      std::cout << *m_matrices.getData(m_resultMatrix) << std::endl;
    }
    catch(std::invalid_argument &err)
    {
      std::cout << err.what() << std::endl;
    }
  }
  return true;
}

void CCommand::help()
{
  std::ifstream helpFile ("./helpfiles/help.txt");
  std::string helpLines;
  while (!helpFile.eof())
  {
    getline(helpFile, helpLines);
    std::cout << helpLines << std::endl;
  }
  helpFile.close();
}

void CCommand::commands()
{
  std::cout << "\n";
  std::ifstream cmdFile ("./helpfiles/commands.txt");
  std::string cmdLines;
  while (!cmdFile.eof())
  {
    getline(cmdFile, cmdLines);
    std::cout << cmdLines << std::endl;
  }
  cmdFile.close();
}

void CCommand::matrices()
{
  std::cout << "Matrix names in the database:\n";
  m_matrices.printData();
}

bool CCommand::quit()
{
  return false;
}

