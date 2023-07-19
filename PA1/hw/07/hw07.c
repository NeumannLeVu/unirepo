#include<stdio.h>
#include<stdlib.h>

//compare the cubes in the holder 
int compCubes( const void * aPtr, const void * bPtr ) {
  int *ptr1 = (int*)aPtr, *ptr2 = (int*)bPtr;
  return (*ptr2 > *ptr1) - (*ptr1 > *ptr2);
}

//return the index of next unique cube in holder with index >= position
//if the index was found, return a value >= 0
//else return -1
int findUniqIndex( int * holder, int amount, int position) {
  for( int k = position + 1; k < amount + 1; k++ ) {
    if( k == amount || holder[k] != holder[position] )
      return k;
  }
  return -1;
}

//print to stdout the tower
void printTower( int * towerArr, int lenght ) {
  for( int i = 0; i < lenght; i++ ) {
    if( i == 0 )
      printf("%d", towerArr[i]);
    else
      printf(", %d", towerArr[i]);
  }
  printf("\n");
}

//return the number of possibilities
int recTower( int * holder, int amount, int position, int * towerArr, int lenght ) {
  int result = 0;

  //conditonal case
  if( position >= amount ) {
    if( lenght == 0 )
      return 0;
    printTower( towerArr, lenght );
    return 1;
  }

  int nextIndex = findUniqIndex( holder, amount, position );
  if( nextIndex >= 0 )
    result += recTower( holder, amount, nextIndex , towerArr, lenght );

  towerArr[lenght] = holder[position]; 
  result += recTower( holder, amount, position + 1, towerArr, lenght + 1 );

  return result;
}

void buildTower( int * holder, int amount ) {
  
  int * towerArr;
  towerArr = (int*) malloc(sizeof(*towerArr) * amount);

  printf("Celkem: %d\n", recTower( holder, amount, 0, towerArr, 0 ));

  free( towerArr );
}

//on error return 0
//else retrun 1
int loadAmount( int * amount ) {
  printf("Pocet kostek:\n");
  if( scanf(" %d", amount) != 1 || *amount <= 0 ) {
    printf("Nespravny vstup.\n");
    return 0;
  }
  return 1;
}

//on error return 0
//else return 1
int loadCubes( int amount, int ** holder ) {
  //entry values - holder is for storing cubes
  int cubeSize;
  *holder = (int*) malloc(sizeof(**holder) * amount);

  printf("Velikosti:\n");
  for( int j = 0; j < amount; ++j ) {
    if( scanf(" %d", &cubeSize) == 1 && cubeSize > 0 )
      (*holder)[j] = cubeSize;
    else {
      printf("Nespravny vstup.\n");
      free( *holder );
      return 0;
    }
  }
  return 1;
}

//Problem: build tower with cubes
int main ( ) {

  int amount;
  if( loadAmount( &amount ) != 1 )
    return EXIT_FAILURE;

  int * holder;
  if( loadCubes( amount, &holder ) != 1 )
    return EXIT_FAILURE;

  qsort( holder, amount, sizeof(*holder), compCubes );

  buildTower( holder, amount );

  free( holder );
  return EXIT_SUCCESS;
}
