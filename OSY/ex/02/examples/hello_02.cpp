#include <iostream>
#include <vector> 
#include <chrono>
#include <thread>                                                          
#include <mutex>

using namespace std;
//-------------------------------------------
class ThreadClass                                                          // <--- #1
{
private:
  int g_cnt = 0;
  mutex m_mutex;
public:
  void Solve(int tid, int num)
  {
    for (int i = 1; i <= num; ++i)
    {
      m_mutex.lock();
      g_cnt += i;
      m_mutex.unlock();
    }
  }
  unsigned long long getSum() 
  {
    return g_cnt;
  }
};
 
int suma(int n) 
{
  return (1+n) * (n/2);
}

// mutex -> data struct, lock, unclock, remember threads in waiting, and owner
// lock -> blocking: if already locked, the thread in kernel will be sleeping -> zero cpu usage
// unlock

// cond_wait::wait() = while (unlock + wait() {waiting for others to wake me up} + lock), must be while, because can be waken up without intention (broadcast) -> can be taken by other thread
// in C you need to make while by yourself

//-------------------------------------------
int main ( int argc, char * argv [] )
{
  ThreadClass     threadObj;    
  vector<thread>  threads;
  int             threadNum = 2;

  // Check arguments
  // if ( argc != 2 || sscanf(argv[1], "%d", &threadNum) != 1 )
  // {
  //   printf("Usage: %s number_of_threads\n", argv[0]);
  //   return 1;
  // }

  // printf("Main:     Start\n");
  
  int num1, num2;
  cin >> num1 >> num2;
  int nums[2] = {num1, num2};
  cout << num1 << " " << num2 << endl;

  // Create threads
  for ( int i = 0; i < threadNum; i++ )
  {
    printf("Main:     Creating thread %d\n", i);
    threads.push_back( thread(&ThreadClass::Solve, &threadObj, i, nums[i]) );       // <--- #2
  }

  // Wait for threads
  for ( int i = 0; i < threadNum; i++ )
    threads[i].join();                                                  

  unsigned long long res = threadObj.getSum();

  unsigned long long res2 = suma(num1) + suma(num2);

  cout << "thr: " << res << " vs formula: " << res2 << endl;
  return 0;
}

