#include <stdio.h>

void alterXodd (int x, int size) {
    if ( ((x - 1) / size) % 2 != 0 ) {
        printf( "X" );
    }
    else {
        printf( " " );
    }
}

void alterXeven (int x, int size) {
    if ( ((x - 1) / size) % 2 == 0 ) {
        printf( "X" );
    }
    else {
        printf( " " );
    }
}

int main ( void ) {
    int numb, size;
    
    printf("Zadejte pocet poli:\n");
    if ( scanf( "%d", &numb ) != 1 || numb <= 0 ) {
        printf( "Nespravny vstup.\n" );
        return 1;
    }

    printf("Zadejte velikost pole:\n");
    if ( scanf( "%d", &size ) != 1 || size <= 0 ) {
        printf( "Nespravny vstup.\n" );
        return 1;
    }
    
    for( int y = 1; y <= numb * size + 2; y++ ) {
        if( y == 1 ) {
            printf( "+" );
            for( int x = 1; x <= numb * size; x++ ) {
                printf( "-" );
                if ( x == numb * size ) {
                    printf( "+\n" );
                }
            }            
        }
        else if ( y == numb * size + 2 ) {
            printf( "+" );
            for( int x = 1; x <= numb * size; x++ ) {
                printf( "-" );
                if ( x == numb * size ) {
                    printf( "+\n" );
                }
            }
        }
        else if ( ( (y - 2) / size ) % 2 != 0 ) {
            printf( "|" );
            for( int x = 1; x < numb * size + 2; x++ ) {
                if ( x == numb * size + 1 ) {
                    printf( "|\n" );
                }
                else {
                    alterXeven( x , size );
                }
            }            
        }  
        else {
            printf( "|" );
            for( int x = 1; x < numb * size + 2; x++ ) {
                if ( x == numb * size + 1 ) {
                    printf( "|\n" );
                }
                else {
                    alterXodd( x , size );
                }
            }
        }
    }
    return 0;
}
