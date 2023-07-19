#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// prevzato z proseminaru PA1 cvut fit

int match ( const char * needle, const char * hayHeap ) {
    while( *needle && *hayHeap) {
        //printf( "found match check BEFORE ITERATION: %d, %d\n", *needle, *hayHeap );
        if( *needle != *hayHeap ) {
            printf( "exit1 the match function\n\n" );
            return 0;
        }
        //printf( "found match check BEFORE: %d, %d\n", *needle, *hayHeap );
        needle ++;
        hayHeap ++;
        //printf( "found match check AFTER: %d, %d\n", *needle, *hayHeap );
    }

    return 1;
}

const char * strCaseStr ( const char * needle, const char * hayHeap ) {
    int res = 0;
    for( ; *hayHeap; hayHeap++ ) {
        //printf( "\ninput chars: %c, %c\n", *needle, *hayHeap );
        res = match ( needle, hayHeap );
        //printf( "result of match check: %d\n", res );
        if( res ) {
            return hayHeap;
        }
    }
    return NULL;
}

void stripLF ( char * line ) {
    int l = strlen ( line );
    if ( l > 0 && line[l-1] == '\n' ) {
        line[l-1] = '\0';
    }
}

int main ( ) {
    char needle[100];
    char * hayHeap = NULL;
    size_t hayHeapSize = 0;

    fgets( needle, sizeof (needle), stdin );
    stripLF ( needle );

    while( getline ( &hayHeap, &hayHeapSize, stdin ) != -1 ) {
        //stripLF ( hayHeap );
        if( strCaseStr (needle, hayHeap ) )
            printf( "Nalezeno\n\n" );
        else 
            printf( "Nenalezeno\n\n" );
    }

    free ( hayHeap );
    return 0;
}