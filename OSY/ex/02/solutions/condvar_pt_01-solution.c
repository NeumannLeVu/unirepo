/********************************************************************************
  - Main thread creates 4 working threads (T0, T1, T2, T3).
    - Fist shift:   T0 and T1 should be working,  T2 and T3 should be sleeping.
    - Second shift: T0 and T1 should be sleeping, T2 and T3 should be working.
  - There is some problem with synchonization. Try to correct it.

    1) Thread output is improved only. 

    2) T0 or T1 wakes up too early.  
       - two different reasons to wait
         a)      0 <= g_Cnt < 10 000  T2/T3 are waiting
         b) 10 000 <= g_Cnt < 50 000  T0/T1 are waiting
       - 2 condition variables are needed
       - only 1 mutex is needed  

    3) T2 and T3 start waiting too late
       - Start waiting only if necessary
 
      T1 or T3 starts waiting too late
       - Start waiting only if necessary
*********************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdint.h>
#include <unistd.h>

int              g_Cnt = 0;
pthread_mutex_t  g_Mtx1;
pthread_cond_t   g_Cond1, g_Cond2;

/*************************************/
void * thr1 ( void * threadid )
{
  int val;
  int tid = (int) (intptr_t) threadid;
  
  while ( 1 )
  {
    pthread_mutex_lock ( &g_Mtx1 );
    if ( g_Cnt < 10000 ) 
      g_Cnt ++;
    val = g_Cnt;
    pthread_mutex_unlock ( &g_Mtx1 );
    if ( val >= 10000 ) 
      break;
  }

  /* sleep( rand() % 2 ); */           /* <--- #2 */
  pthread_mutex_lock ( &g_Mtx1 );
  pthread_cond_broadcast ( &g_Cond2 );
  while ( g_Cnt < 50000 ) pthread_cond_wait ( &g_Cond1, &g_Mtx1 );
  pthread_mutex_unlock ( &g_Mtx1 );

  printf ( "Thread %d: counter = %d\n", tid, g_Cnt );
  return NULL;
}

/*************************************/
void * thr2 ( void * threadid )
{
  int val;
  int tid = (int) (intptr_t) threadid;
   
  /*  sleep(1); */                      /* <--- #1 */
  pthread_mutex_lock ( &g_Mtx1 );
  while ( g_Cnt < 10000 ) pthread_cond_wait ( &g_Cond2, &g_Mtx1 );
  pthread_mutex_unlock ( &g_Mtx1 );

  while ( 1 )
  {
    pthread_mutex_lock ( &g_Mtx1 );
    if ( g_Cnt < 50000 ) 
      g_Cnt ++;
    val = g_Cnt;
    pthread_mutex_unlock ( &g_Mtx1 );
    if ( val == 50000 ) 
      break;
  }
  pthread_mutex_lock ( &g_Mtx1 );
  pthread_cond_broadcast ( &g_Cond1 );
  pthread_mutex_unlock ( &g_Mtx1 );
  printf ( "Thread %d: counter = %d\n", tid, g_Cnt );
  return NULL;
}

/*************************************/
int main ( int argc, char * argv [] )
{
  int              i;
  pthread_t        thrID[4];
  pthread_attr_t   attr;
   
  pthread_attr_init ( &attr );
  pthread_attr_setdetachstate ( &attr, PTHREAD_CREATE_JOINABLE );

  pthread_mutex_init ( &g_Mtx1, NULL );
  pthread_cond_init  ( &g_Cond1, NULL );
  pthread_cond_init  ( &g_Cond2, NULL );

  for ( i = 0; i < 4; i ++ )
    if ( pthread_create ( &thrID[i], &attr, i < 2 ? thr1 : thr2, (void *)(intptr_t) i ) )
    {
      perror ( "pthread_create" );
      return 1;    
    }
  pthread_attr_destroy ( &attr );  
    
  for ( i = 0; i < 4; i ++ )
    pthread_join ( thrID[i], NULL );  

  pthread_cond_destroy ( &g_Cond1 );
  pthread_cond_destroy ( &g_Cond2 );
  pthread_mutex_destroy ( &g_Mtx1 );

  return 0;
} 
