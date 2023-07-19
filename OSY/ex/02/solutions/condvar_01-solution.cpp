/********************************************************************************
  - Main thread creates 4 working threads (T0, T1, T2, T3).
    - Fist shift:   T0 and T1 should be working,  T2 and T3 should be sleeping.
    - Second shift: T0 and T1 should be sleeping, T2 and T3 should be working.
  - There is some problem with synchonization. Try to correct it.

    1) Thread output is improved only. 

    2) T0 or T1 wakes up too early.  
       - two different reasons to wait
         a)      0 <= g_Cnt < 10 000  T2/T3 are waiting
         b) 10 000 <= G_Cnt < 50 000  T0/T1 are waiting
       - 2 condition variables are needed
       - only 1 mutex is needed  

    3) T2 and T3 start waiting too late
       - Start waiting only if necessary
 
      T1 or T3 starts waiting too late
       - Start waiting only if necessary
*********************************************************************************/

#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

class CounterClass
{
private:
  int                  g_Cnt;
  mutex                g_Mtx1; 
  condition_variable   g_Cond1, g_Cond2;

public: 
  CounterClass()
  {
    g_Cnt = 0;
  }

  /*************************************/
  void firstShift(int tid)
  {
    int val;

    unique_lock<mutex> ul (g_Mtx1);
    ul.unlock();
    while ( 1 )
    {
      ul.lock();
      if ( g_Cnt < 10000 ) g_Cnt++;
      val = g_Cnt;
      ul.unlock();
      if ( val >= 10000 ) break;
    }

    //this_thread::sleep_for( chrono::seconds( rand() % 2 ) );     // <--- #2
    ul.lock();
    g_Cond2.notify_all();
    g_Cond1.wait(ul, [ this ] () { return ( g_Cnt >= 50000 ); } );
    cout << "Thread " << tid << ":  counter = " << g_Cnt << endl;
  }

  /*************************************/
  void secondShift(int tid)
  {
    int val;

    //this_thread::sleep_for(chrono::seconds(1));                   // <--- #1
    unique_lock<mutex> ul (g_Mtx1);
    g_Cond2.wait(ul, [ this ] () { return  ( g_Cnt >= 10000 ); } );
    ul.unlock();

    while ( 1 )
    {
      ul.lock();
        if ( g_Cnt < 50000 ) g_Cnt++;
        val = g_Cnt;
      ul.unlock();
      if ( val >= 50000 ) break;
    }

    ul.lock();
    g_Cond1.notify_all();
    cout << "Thread " << tid << ":  counter = " << g_Cnt << endl;
  }
};

/*************************************/
int main ( int argc, char * argv [] )
{
  CounterClass   counterObj;
  vector<thread> workers;


  for ( int i = 0; i < 4; i ++ )
    workers.push_back ( ( i < 2) ? 
      thread(&CounterClass::firstShift, &counterObj, i) : 
      thread(&CounterClass::secondShift, &counterObj, i) );
    
  for ( auto & w : workers )
    w.join (); 

  return 0;
} 
