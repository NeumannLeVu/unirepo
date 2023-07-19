/**
 * @author Le Vu Neumann
 * @version 1.0
 * @date 8.6.2022
 *
 * @mainpage
 * Welcome to my semester project from BI-PA2
 * about the matrix calculator. The Application
 * is able to load and store one matrix in/to a
 * file. It can provide operations such as matrix
 * addition, subtraction, multiplication, GEM,
 * rank, inversion, transposition, merge and
 * split. For further information use the "help"
 * or "commands" command.
 */

#include "CApplication.h"

/* headers for the test purposes ------------------------------------------------------------------------------------ */
typedef std::shared_ptr<CMatrix> matrixPtr;
#include <string>
#include "CDatabase.h"
#include "./matrices/CDense.h"
#include "./matrices/CSparse.h"
#include "./operations/CAddition.h"
#include "./operations/CSubtraction.h"
#include "./operations/CTransposition.h"
#include "./operations/CMultiplication.h"
#include "./operations/CRank.h"
#include "./operations/CMerge.h"
#include "./operations/CSplit.h"
#include "./operations/CGEM.h"
#include "./operations/CDeterminant.h"
#include "./operations/CInversion.h"
#include <cassert>
/* headers for the test purposes ------------------------------------------------------------------------------------ */

/* compare two doubles with the precision of
 * 2.27374e-13 */
bool isEqual (const double &valA, const double &valB)
{
  return fabs(valA - valB) <= 1024 * 
         std::numeric_limits<double>::epsilon() * 
         (fabs(valA) + fabs(valB));
}

int main()
{
  CApplication calculator;
  calculator.run();

  /* test begin ----------------------------------------------------------------------------------------------------- */
  /* operational names ---------------------------------------------------------------------------------------------- */
  std::string add = "add";
  std::string sub = "sub";
  std::string tra = "tra";
  std::string mul = "mul";
  std::string rank = "rank";
  std::string mer = "mer";
  std::string spl = "spl";
  std::string gem = "gem";
  std::string det = "det";
  std::string inv = "inv";

  /* operational database ------------------------------------------------------------------------------------------- */
  CDatabase<std::shared_ptr<COperation>> t_op;
  t_op.addData(add, std::shared_ptr<COperation>(new CAddition));
  t_op.addData(sub, std::shared_ptr<COperation>(new CSubtraction));
  t_op.addData(tra, std::shared_ptr<COperation>(new CTransposition));
  t_op.addData(mul, std::shared_ptr<COperation>(new CMultiplication));
  t_op.addData(rank, std::shared_ptr<COperation>(new CRank));
  t_op.addData(mer, std::shared_ptr<COperation>(new CMerge));
  t_op.addData(spl, std::shared_ptr<COperation>(new CSplit));
  t_op.addData(gem, std::shared_ptr<COperation>(new CGEM));
  t_op.addData(det, std::shared_ptr<COperation>(new CDeterminant));
  t_op.addData(inv, std::shared_ptr<COperation>(new CInversion));

  /* matrix names --------------------------------------------------------------------------------------------------- */
  std::string matrixA = "matrixA";
  std::string matrixB = "matrixB";
  std::string matrixC = "matrixC";
  std::string matrixD = "matrixD";
  std::string matrixE = "matrixE";
  std::string matrixF = "matrixF";
  std::string matrixG = "matrixG";
  std::string matrixH = "matrixH";
  std::string matrixI = "matrixI";
  std::string matrixJ = "matrixJ";
  std::string matrixK = "matrixK";
  std::string matrixL = "matrixL";
  std::string matrixM = "matrixM";
  std::string matrixN = "matrixN";
  std::string matrixO = "matrixO";
  std::string matrixP = "matrixP";
  std::string matrixQ = "matrixQ";
  std::string matrixR = "matrixR";

  /* matrix database ------------------------------------------------------------------------------------------------ */
  CDatabase<matrixPtr> t_mat;
  t_mat.addData(matrixA, matrixPtr(new CDense({3, 3}, {1, 2, 3,
                                                       4, 5, 6,
                                                       7, 8, 9})));
  t_mat.addData(matrixB, matrixPtr(new CSparse({3, 3}, {1, 0, 0,
                                                        0, 1, 0,
                                                        0, 0, 1})));
  t_mat.addData(matrixC, matrixPtr(new CDense({3, 2}, {1, 1,
                                                       2, 2,
                                                       3, 3})));
  t_mat.addData(matrixD, matrixPtr(new CDense({2, 3}, {1, 2, 3,
                                                       1, 2, 3})));
  t_mat.addData(matrixE, matrixPtr(new CSparse({1, 1}, {1})));
  t_mat.addData(matrixF, matrixPtr(new CSparse({3, 4}, {1, 2, 3, 4,
                                                        0, 1, 0, 0,
                                                        0, 0, 1, 0})));
  t_mat.addData(matrixG, matrixPtr(new CSparse({4, 3}, {1, 2, 3,
                                                        0, 1, 1,
                                                        0, 0, 1,
                                                        0, 0, 0})));
  t_mat.addData(matrixH, matrixPtr(new CSparse({3, 3}, {0, 0, 0,
                                                        0, 1, 0,
                                                        1, 0, 0})));
  t_mat.addData(matrixI, matrixPtr(new CDense({3, 3}, {0, 0, 0,
                                                       0, 1, 0,
                                                       0, 0, 0})));
  t_mat.addData(matrixJ, matrixPtr(new CDense({3, 3}, {0, 0, 1,
                                                       0, 1, 0,
                                                       1, 0, 0})));
  t_mat.addData(matrixK, matrixPtr(new CDense({3, 3}, {3, 5, 3,
                                                       9, 3, 1,
                                                       4, 1, 5})));
  t_mat.addData(matrixL, matrixPtr(new CDense({3, 3}, {7, 8, 9,
                                                       4, 5, 6,
                                                       1, 2, 3})));
  t_mat.addData(matrixM, matrixPtr(new CDense({3, 4}, {1, 0, 2, 3,
                                                       4, 0, 5, 6,
                                                       7, 0, 8, 9})));
  t_mat.addData(matrixN, matrixPtr(new CDense({3, 4}, {0, 0, 0, 0,
                                                       0, 0, 0, 0,
                                                       0, 0, 0, 1})));
  t_mat.addData(matrixO, matrixPtr(new CDense({3, 3}, {2, 1, 1,
                                                       1, 3, 1,
                                                       1, 1, 5})));
  t_mat.addData(matrixP, matrixPtr(new CDense({3, 3}, {0.75, 0.25, 0,
                                                       0, 0.5, 0.5,
                                                       0.6, 0.4, 0})));
  t_mat.addData(matrixQ, matrixPtr(new CDense({2, 2}, {2, 2,
                                                       -2, 2})));
  t_mat.addData(matrixR, matrixPtr(new CSparse({1, 1}, {0})));

  /* addition test -------------------------------------------------------------------------------------------------- */
  std::string space = "_";
  std::vector<double> test = {2, 2, 3,
                              4, 6, 6,
                              7, 8, 10};
  t_mat.addData(matrixA + space + add + space + matrixB, t_op.getData(add)->calculate(t_mat.getData(matrixA),
                                                                                      t_mat.getData(matrixB)));
  assert(t_mat.getData(matrixA + space + add + space + matrixB)->getVectorForm() == test);

  /* subtraction test ----------------------------------------------------------------------------------------------- */
  test = {0, 0, 0,
          0, 0, 0,
          0, 0, 0};  t_mat.addData(matrixB + space + sub + space + matrixB, t_op.getData(sub)->calculate(t_mat.getData(matrixB),
                                                                                      t_mat.getData(matrixB)));
  assert(t_mat.getData(matrixB + space + sub + space + matrixB)->getVectorForm() == test);

  /* multiplication tests ------------------------------------------------------------------------------------------- */
  test = {2, 4, 6,
          4, 8, 12,
          6, 12, 18};
  t_mat.addData(matrixC + space + mul + space + matrixD, t_op.getData(mul)->calculate(t_mat.getData(matrixC),
                                                                                      t_mat.getData(matrixD)));
  assert(t_mat.getData(matrixC + space + mul + space + matrixD)->getVectorForm() == test);

  test = {14, 14,
          14, 14};
  t_mat.addData(matrixD + space + mul + space + matrixC, t_op.getData(mul)->calculate(t_mat.getData(matrixD),
                                                                                      t_mat.getData(matrixC)));
  assert(t_mat.getData(matrixD + space + mul + space + matrixC)->getVectorForm() == test);

  test = {1};
  t_mat.addData(matrixE + space + mul + space + matrixE, t_op.getData(mul)->calculate(t_mat.getData(matrixE),
                                                                                      t_mat.getData(matrixE)));
  assert(t_mat.getData(matrixE + space + mul + space + matrixE)->getVectorForm() == test);

  /* rank tests ----------------------------------------------------------------------------------------------------- */
  test = {3};
  t_mat.addData(matrixF + space + rank, t_op.getData(rank)->calculate(t_mat.getData(matrixF)));
  assert(t_mat.getData(matrixF + space + rank)->getVectorForm() == test);

  t_mat.addData(matrixG + space + rank, t_op.getData(rank)->calculate(t_mat.getData(matrixG)));
  assert(t_mat.getData(matrixG + space + rank)->getVectorForm() == test);

  t_mat.addData(matrixO + space + rank, t_op.getData(rank)->calculate(t_mat.getData(matrixO)));
  assert(t_mat.getData(matrixO + space + rank)->getVectorForm() == test);

  t_mat.addData(matrixP + space + rank, t_op.getData(rank)->calculate(t_mat.getData(matrixP)));
  assert(t_mat.getData(matrixP + space + rank)->getVectorForm() == test);

  test = {2};
  t_mat.addData(matrixH + space + rank, t_op.getData(rank)->calculate(t_mat.getData(matrixH)));
  assert(t_mat.getData(matrixH + space + rank)->getVectorForm() == test);

  t_mat.addData(matrixM + space + rank, t_op.getData(rank)->calculate(t_mat.getData(matrixM)));
  assert(t_mat.getData(matrixM + space + rank)->getVectorForm() == test);

  t_mat.addData(matrixQ + space + rank, t_op.getData(rank)->calculate(t_mat.getData(matrixQ)));
  assert(t_mat.getData(matrixQ + space + rank)->getVectorForm() == test);

  test = {1};
  t_mat.addData(matrixN + space + rank, t_op.getData(rank)->calculate(t_mat.getData(matrixN)));
  assert(t_mat.getData(matrixN + space + rank)->getVectorForm() == test);

  test ={0};

  t_mat.addData(matrixR + space + rank, t_op.getData(rank)->calculate(t_mat.getData(matrixR)));
  assert(t_mat.getData(matrixR + space + rank)->getVectorForm() == test);

  /* merge test ----------------------------------------------------------------------------------------------------- */
  test = {1, 2, 3, 1, 0, 0,
          4, 5, 6, 0, 1, 0,          7, 8, 9, 0, 0, 1};
  t_mat.addData(matrixA + space + mer + space + matrixB, t_op.getData(mer)->calculate(t_mat.getData(matrixA),
                                                                                      t_mat.getData(matrixB)));
  assert(t_mat.getData(matrixA + space + mer + space + matrixB)->getVectorForm() == test);

  /* split test ----------------------------------------------------------------------------------------------------- */
  CDimensions dim_test{2, 2};
  test = {1, 2,
          4, 5};
  t_mat.addData(spl + space + matrixA, t_op.getData(spl)->calculate(t_mat.getData(matrixA),
                                                                    matrixPtr(new CDense(dim_test, {}))));
  assert(t_mat.getData(spl + space + matrixA)->getVectorForm() == test);

  /* determinant test ----------------------------------------------------------------------------------------------- */
  test = {-1};
  t_mat.addData(matrixJ + space + det, t_op.getData(det)->calculate(t_mat.getData(matrixJ)));
  assert(t_mat.getData(matrixJ + space + det)->getVectorForm() == test);

  test = {22};
  t_mat.addData(matrixO + space + det, t_op.getData(det)->calculate(t_mat.getData(matrixO)));
  assert(t_mat.getData(matrixO + space + det)->getVectorForm() == test);

  /* troll xd */
  test = {-0.075};
  t_mat.addData(matrixP + space + det, t_op.getData(det)->calculate(t_mat.getData(matrixP)));
  assert(isEqual(t_mat.getData(matrixP + space + det)->getVectorForm().at(0), test.at(0)));

  test = {8};
  t_mat.addData(matrixQ + space + det, t_op.getData(det)->calculate(t_mat.getData(matrixQ)));
  assert(t_mat.getData(matrixQ + space + det)->getVectorForm() == test);

  /* test end ------------------------------------------------------------------------------------------------------- */

  return EXIT_SUCCESS;
}