#include <stdio.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>

// prevzato z proseminaru cvut fit

int main ( int argc, char * argv[] ) {
    int max, primes = 0;
    char * sieve;

    if( argc < 2 
        || sscanf( argv[1], "%d", &max ) != 1
        || max <= 1 ) {
            printf( "Nespravny vstup.\n" );
            return 1;
        }

    sieve = ( char* ) malloc( max * sizeof( *sieve ) );
    for( int i = 0; i < max; i++ )
        sieve[i] = 1;
    sieve[0] = sieve [1] = 0;

    for( int i = 2; i < max; i++ )
        if( sieve[i] ) {
            //printf( " %d", i );
            if( i < sqrt( INT_MAX ) )
                for( int j = i * i; j < max; j += i )
                    sieve[j] = 0;
            primes++;
        }
    printf( "\nCelkem: %d\n", primes );
    free( sieve );
    return 0;
}
