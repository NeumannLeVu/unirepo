#ifndef __PROGTEST__
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <climits>
#include <cfloat>
#include <cassert>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include <string>
#include <vector>
#include <array>
#include <iterator>
#include <set>
#include <list>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <stack>
#include <deque>
#include <memory>
#include <functional>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <stdexcept>
#include <condition_variable>
#include <pthread.h>
#include <semaphore.h>
#include "progtest_solver.h"
#include "sample_tester.h"
using namespace std;
#endif /* __PROGTEST__ */
//------------------------------------------------------------------------------------------------------------------------------------------------------------

// debug taken from https://stackoverflow.com/questions/276102/catching-all-unhandled-c-exceptions
struct FooException: std::runtime_error {
    FooException(const std::string& what): std::runtime_error(what) {}
};
// debug

using PackWrapper = pair<AProblemPack, size_t>;

class CProblemWrapper {
public:
  size_t m_compID;
  shared_ptr<PackWrapper> m_problemPack;

  CProblemWrapper (size_t id, shared_ptr<PackWrapper> pack) 
  : m_compID(id), m_problemPack(pack) {} 
};

class CSolverWrapper {
public:
  AProgtestSolver m_solver;
  shared_ptr<queue<CProblemWrapper>> m_problemQueue;

  CSolverWrapper (AProgtestSolver solv, shared_ptr<queue<CProblemWrapper>> q) 
  : m_solver(solv), m_problemQueue(q) {}
};

mutex g_mtxSolver;
shared_ptr<CSolverWrapper> g_Solver;

mutex g_mtxSolverQueue;
queue<shared_ptr<CSolverWrapper>> g_solverQueue;
condition_variable g_readySolverQueue;

atomic_int g_activeLoaders = 0;
atomic_int g_activeWorkers = 0;

class CCompanyWrapper {
  ACompany m_comp;
  size_t m_compId;
  list<shared_ptr<PackWrapper>> m_compPacks;
  int thrId = 0;
public:
  mutex m_mtxCompPacks;
  condition_variable m_sendSignal;
  CCompanyWrapper(ACompany company, size_t id) : m_comp(company), m_compId(id) {}
  CCompanyWrapper(const CCompanyWrapper & other) 
  : m_comp(other.m_comp), m_compId(other.m_compId), thrId(other.thrId) {
    // should shut up the compilator
  }

  thread m_loadThr;
  thread m_sendThr;
  void createThrs(int i) {
    thrId = i;
    m_loadThr = thread(&CCompanyWrapper::loadProblems, this);
    m_sendThr = thread(&CCompanyWrapper::sendProblems, this);
  }

  void loadProblems() {
    while(1) {
      PackWrapper pack = {m_comp->waitForPack(), 0};
      if (pack.first == nullptr) {
        g_activeLoaders--;
        if (g_activeLoaders == 0) {
          if (g_Solver != nullptr && g_Solver->m_solver->hasFreeCapacity()) {
            unique_lock<mutex> solverQueueLock(g_mtxSolverQueue);
            g_solverQueue.push(g_Solver);
          }
          g_readySolverQueue.notify_all();
        }
        break;
      }

      shared_ptr<PackWrapper> packPtr = make_shared<PackWrapper>(pack);
      m_mtxCompPacks.lock();
      m_compPacks.push_back(packPtr);
      m_mtxCompPacks.unlock();

      unique_lock<mutex> solverLock (g_mtxSolver);
      for (size_t i = 0; i < pack.first->m_Problems.size(); ++i) {
        if (g_Solver == nullptr) {
          g_Solver = make_shared<CSolverWrapper>(createProgtestSolver(), make_shared<queue<CProblemWrapper>>());
        }
        g_Solver->m_solver->addProblem(pack.first->m_Problems[i]);
        g_Solver->m_problemQueue->emplace(m_compId, packPtr);

        if (!g_Solver->m_solver->hasFreeCapacity()) {
          unique_lock<mutex> solverQueueLock(g_mtxSolverQueue);
          g_solverQueue.push(g_Solver);
          g_Solver = nullptr;
          solverQueueLock.unlock();
          g_readySolverQueue.notify_one();
        }       
      }
    }
  }
  void sendProblems() {
    while(1) {
      unique_lock<mutex> packLock (m_mtxCompPacks);
      m_sendSignal.wait(packLock, [this](){return ((!m_compPacks.empty()) && m_compPacks.front()->first->m_Problems.size() == m_compPacks.front()->second) || g_activeWorkers.load()==0;});
      if (m_compPacks.empty() && g_activeWorkers.load()==0) {break;}
      if (!m_compPacks.empty() && m_compPacks.front()->first->m_Problems.size() == m_compPacks.front()->second) {
        auto sendPack = m_compPacks.front(); m_compPacks.pop_front();
        packLock.unlock();
        auto res = sendPack->first;
        m_comp->solvedPack(res);
      }
    }
  }
  void updateProblemSol(const CProblemWrapper &problem) {
    unique_lock<mutex> packLock (m_mtxCompPacks);
    shared_ptr<PackWrapper> pack = problem.m_problemPack;
    pack->second++;
    packLock.unlock();
    m_sendSignal.notify_one();
    if (pack->second > pack->first->m_Problems.size()) {
      throw invalid_argument("More solved then actually is!\n");
    }
  }
};

class COptimizer {
public:
  COptimizer () {
    g_Solver = nullptr;
    while(!g_solverQueue.empty()) {g_solverQueue.pop();}
    g_activeLoaders = 0;
    g_activeWorkers = 0;
  }
  static bool usingProgtestSolver(void) {
    return true;
  }
  
  static void checkAlgorithm(AProblem problem) {
    // dummy implementation if usingProgtestSolver() returns true
  }

  void addCompany(ACompany company) {
    size_t compId = m_companies.size();
    m_companies.push_back(make_shared<CCompanyWrapper>(company, compId));
  }

  void start(int threadCount) {
    g_activeLoaders.store(m_companies.size());
    g_activeWorkers.store(threadCount);
    
    for (size_t i = 0; i < m_companies.size(); ++i) {
      m_companies[i]->createThrs(i);
    }

    for (int i = 0; i < threadCount; ++i) {
      m_workerThrs.push_back(thread(&COptimizer::worker, this));
    }
  }

  void stop(void) {
    for (auto &comp : m_companies) {
      comp->m_loadThr.join();
    }
    // printf("=================== LOADERS BYE BYE ===================\n");
    for (auto &worker : m_workerThrs) {
      worker.join();
    }
    // printf("=================== WORKERS BYE BYE ===================\n");
    for (auto &comp :m_companies) {
      comp->m_sendThr.join();
    }
    // printf("=================== SENDERS BYE BYE ===================\n");
  }
private:
  void worker() {
    while(1) {
      unique_lock<mutex> solverQueueLock (g_mtxSolverQueue);
      g_readySolverQueue.wait(solverQueueLock, [](){return !g_solverQueue.empty() || g_activeLoaders.load()==0;});
      if (!g_solverQueue.empty()) {
        auto solver = g_solverQueue.front(); g_solverQueue.pop();
        solverQueueLock.unlock();
        solver->m_solver->solve();
        while (!solver->m_problemQueue->empty()) {
          CProblemWrapper problem = solver->m_problemQueue->front(); solver->m_problemQueue->pop();
          try {
            m_companies[problem.m_compID]->updateProblemSol(problem);
          }
          catch (invalid_argument &e) {
            cerr << e.what() << std::endl;
          }
        }
      }
      if (g_solverQueue.empty() && g_activeLoaders.load()==0) {
        g_activeWorkers--;
        if (g_activeWorkers.load()==0) {
          for (auto &c : m_companies) {
            unique_lock<mutex> packLock (c->m_mtxCompPacks);
            c->m_sendSignal.notify_one();
          }
        }
        break;
      }
    }
  }
  vector<shared_ptr<CCompanyWrapper>> m_companies;
  vector<thread> m_workerThrs;
};

// TODO: COptimizer implementation goes here
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef __PROGTEST__
int main(void) {
  // debug taken from https://stackoverflow.com/questions/276102/catching-all-unhandled-c-exceptions
  std::set_terminate([]() {
  try {
    std::rethrow_exception(std::current_exception());
  } catch (const FooException& e) {
    std::cerr << "Unhandled FooException: " << e.what() << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "Unhandled exception: " << e.what() << std::endl;
  } catch (...) {
    std::cerr << "Unhandled exception of unknown type" << std::endl;
  }
  std::abort();
  });
  // debug


  COptimizer optimizer;
  ACompanyTest company = make_shared<CCompanyTest>();
  optimizer.addCompany(company);
  ACompanyTest company2 = make_shared<CCompanyTest>();
  optimizer.addCompany(company2);
  optimizer.start(1);
  optimizer.stop();
  if (!company->allProcessed()) {
    // printf("WRONG PACKS PROCESSED 1 ****************************************************************************************************************\n");
    throw logic_error("(some) problems were not correctly processsed +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
  }
  if (!company2->allProcessed()) {
    // printf("WRONG PACKS PROCESSED 2 ****************************************************************************************************************\n");
    throw logic_error("(some) problems were not correctly processsed +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
  }
  return 0;
}
#endif /* __PROGTEST__ */