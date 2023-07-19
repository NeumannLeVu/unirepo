#include <stdio.h>

int main ( void ) {
    for ( int i = -128 ; i < 128 ; ++i )
        printf("%d %c\n", i, i);
    return 0;
}