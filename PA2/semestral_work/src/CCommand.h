#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include "CDatabase.h"

typedef std::shared_ptr<COperation> operationPtr;

/**
 * A class for assigning operation to its command.
 * It contains a database of all matrices and
 * operations. All produced matrices are stored
 * by "matrix_name_operation(_matrix_name)".
 */
class CCommand 
{
  private:
    CDatabase<matrixPtr> m_matrices;
    CDatabase<operationPtr> m_operations;
    std::string m_filename;
    std::string m_matrixA;
    std::string m_matrixB;
    CDimensions m_dimensions;
    std::string m_resultMatrix;
    /**
     * Read the matrix name or names or
     * dimensions from the terminal.
     * @param option choose what to read from the
     * terminal.
     * @return false if failed to load the data,
     * else true.
     */
    bool readMatrixMetaData(size_t option);
    /**
     * Read the matrix name and dimensions and
     * store its values to rawMatrix from the
     * given file.
     * @throw std::invalid_argument if the file
     * does not exist.
     * @throw std::invalid_argument if the matrix
     * name or dimensions cannot be loaded.
     * @throw std::invalid_argument if the values
     * are not double.
     * @param[out] rawMatrix a vector of matrix
     * values.
     * @return false if failed to load the data,
     * else true.
     */
    bool readFile(std::vector<double> &rawMatrix);
    /**
     * Read doubles as matrix values from the
     * terminal and store it to rawMatrix.
     * @throw std::invalid_argument if a value
     * is not a double.
     * @param[out] rawMatrix a vector of the
     * matrix values.
     * @return false if EOF, else true.
     */
    bool readValues(std::vector<double> & rawMatrix);
    /**
     * Check the amount of zeros in rawMatrix. If
     * there are more than 50% zeros then it is
     * considered as a sparse matrix, else dense.
     * @param[in] rawMatrix a vector of the
     * matrix values.
     * @return false if the matrix is sparse,
     * else true as it is dense.
     */
    bool checkDensity(const std::vector<double> &rawMatrix) const;
    /**
     * Check density to either create a new dense
     * or sparse matrix to the database by its
     * name, dimensions and values from rawMatrix.
     * @param[in] rawMatrix a vector of the
     * matrix values.
     * @return false if the name already exist,
     * else true.
     */
    bool createMatrix(std::vector<double> &rawMatrix);
    /**
     * Search for a matrix in the database.
     * @param[in] matrix the matrix name.
     * @return false if the matrix was not found,
     * else true.
     */
    bool findMatrix(const std::string &matrix) const;
  public:
    /**
     * Initialize the database of operations.
     */
    CCommand();
    /**
     * Read a file name to load and store the
     * matrix from the file to the database.
     * @return false if failed to load the data
     * from the terminal else true.
     */
    bool load();
    /**
     * Read a matrix and file name to save the
     * matrix to the given file to the database.
     * @return false if failed to load the data
     * from the terminal else true.
     */
    bool save();
    /**
     * Read a matrix name, dimensions and values
     * to create a new matrix to the database.
     * @return false if failed to load the data,
     * else true.
     */
    bool create();
    /**
     * Read a matrix name to print out the matrix
     * from the database to the terminal.
     * @return false if failed to load the data,
     * else true.
     */
    bool print();
    /**
     * Read a matrix name to remove the matrix
     * from the database.
     * @return false if failed to load the data,
     * else true.
     */
    bool del();
    /**
     * Read matrix names to add two matrices. If
     * the operation was once done it will be
     * rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool add();
    /**
     * Read matrix names to subtract two matrices.
     * If the operation was once done it will be
     * rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool sub();
    /**
     * Read matrix names to multiply two matrices.
     * If the operation was once done it will be
     * rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool mul();
    /**
     * Read a matrix name to transpose the matrix.
     * If the operation was once done it will be
     * rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool tra();
    /**
     * Read matrix names to merge two matrices.
     * If the operation was once done it will be
     * rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool mer();
    /**
     * Read a matrix name and dimensions to cut
     * the matrix by the given dimensions. If the
     * operation was once done it will be
     * rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool spl();
    /**
     * Read a matrix name to convert it the upper
     * triangular form. If the operation was once
     * done it will be rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool gem();
    /**
     * Read a matrix name to calculate the matrix
     * rank. If the operation was once done it
     * will be rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool rank();
    /**
     * Read a matrix name to calculate the matrix
     * determinant. If the operation was once
     * done it will be rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool det();
    /**
     * Read a matrix name to invert the matrix.
     * If the operation was once done it will be
     * rewritten by the new one.
     * @return false if failed to load the data,
     * else true.
     */
    bool inv();
    /**
     * Print out the help.txt to the terminal.
     */
    static void help();
    /**
     * Print out the commands.txt to the terminal.
     */
    static void commands();
    /**
     * Print out all the matrix names that are
     * stored in the database.
     */
    void matrices();
    /**
     * Use to end the program.
     * @return false.
     */
    static bool quit();
};