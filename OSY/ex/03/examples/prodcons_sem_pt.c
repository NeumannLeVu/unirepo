/**************************************************************************
  - Producer/consumer synchronized by semphores
  - There are 4 errors in the code. => Try to find then.
**************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdint.h>
#include <unistd.h>

#define BUFFER_SIZE 5

/* semafor - ma citac a frontu vlaken, wait -> citac > 0 -> dekrementuje, pokud citac 0 -> blokujici, post -> probudi jedno z cekajicih vlaken, pokud nekdo neceka, tak se inkrementuje citac -> v budoucnu, problem, protoze se neuspi nejake vlakno*/
/* sem_init -> pshared -> pro vetsi mnozstvi procesu */

/* prdocon -> synchronizace, fronta prazdna -> konzument ceka a naopak */

struct
{
  int m_ID;
  int m_Val;
} g_Buffer[BUFFER_SIZE];

int              g_Pos = 0;
pthread_mutex_t  g_Mtx;
sem_t            g_Full, g_Free;

// 4 mistakes

/* -------------------------------------- */
void * prodFunc ( intptr_t  id )
{
  int i, j, a = 0;
  
  for ( i = 0; ; i ++ )
  {
    for ( j = 0; j < 5000; j ++ ) /* it takes some time to "produce" */
      a += j;
    sem_wait ( &g_Free );
    pthread_mutex_lock ( &g_Mtx );
    // sem_wait ( &g_Free ); // if no space -> producent blocked // mistake 4 asymetric -> wait and not unlock
    g_Buffer[g_Pos] . m_ID  = id;
    g_Buffer[g_Pos] . m_Val = i;
    g_Pos ++;
    // sem_post ( &g_Full );
    printf ( "Producer %d: saved item %d\n", (int)id, i);
    pthread_mutex_unlock ( &g_Mtx );
    sem_post ( &g_Full );
  }
  // printf ( "Producer %d: saved item %d\n", (int)id, i); // mistake 1
  return NULL;
}

/* -------------------------------------- */
void * consFunc ( intptr_t  id )
{
  int from, val;
  while ( 1 )
  {
    sem_wait ( &g_Full ); // mistake 4 asymetric -> first wait -> if can be in, then lock
    pthread_mutex_lock ( &g_Mtx );
    g_Pos --; // first come back and then take
    from = g_Buffer[g_Pos] . m_ID;
    val = g_Buffer[g_Pos] . m_Val;
    // g_Pos --; // mistake 3
    printf ( "Consumer %d: received item %d from %d\n", (int)id, val, from );
    pthread_mutex_unlock ( &g_Mtx );
    sem_post ( &g_Free );
  }
  return NULL;
}

/* -------------------------------------- */
int main ( int argc, char * argv [] )
{
  int              prod, cons, i;
  pthread_t      * thrID;
  pthread_attr_t   attr;
  
  if ( argc != 3 
       || sscanf ( argv[1], "%d", &prod ) != 1
       || sscanf ( argv[2], "%d", &cons ) != 1
       || prod < 1 
       || cons < 1 )
  {
    printf ( "Usage: %s <prod> <cons>\n", argv[0] );
    return 1;
  }
   
  /* Allocation and initialization */
  thrID = (pthread_t *) malloc ( sizeof ( *thrID ) * ( prod + cons ) );
  pthread_attr_init ( &attr );
  pthread_attr_setdetachstate ( &attr, PTHREAD_CREATE_JOINABLE );

  pthread_mutex_init ( &g_Mtx, NULL );
  // sem_init ( &g_Free, 0, 0 ); // mistake 2, Free -> number of free spaces
  // sem_init ( &g_Full, 0, BUFFER_SIZE );

  sem_init ( &g_Free, 0, BUFFER_SIZE );
  sem_init ( &g_Full, 0, 0 );

  /* Create consumer threads */
  for ( i = 0; i < cons; i ++ )
    if ( pthread_create ( &thrID[i], &attr, (void*(*)(void*)) consFunc, (void*)(intptr_t) (i + 1) ) )
    {
      perror ( "pthread_create" );
      return 1;    
    }
  /* Create producer threads */
  for ( i = 0; i < prod; i ++ )
    if ( pthread_create ( &thrID[i + cons], &attr, (void*(*)(void*)) prodFunc, (void*)(intptr_t) (i + 1) ) )
    {
      perror ( "pthread_create" );
      return 1;    
    }

  /* Wait for all child threads */
  for ( i = 0; i < prod + cons; i ++ )
    pthread_join ( thrID[i], NULL );  

  /* Free resources */
  pthread_attr_destroy ( &attr ); 
  pthread_mutex_destroy ( &g_Mtx );
  sem_destroy ( &g_Free );
  sem_destroy ( &g_Full );
  free ( thrID );

  return 0;
} 

