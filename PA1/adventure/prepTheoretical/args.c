#include <stdio.h>
#include <string.h>

int main ( int argc, char * argv[] ) {
    if ( argc < 2 ) {
        printf("nula\n");
        return 0;
    }

    //printf("%s\n", argv[1]);
    char * str = argv[1];

    if ( !strcmp(str, "jedna") ) {
        printf("jedna\n");
    }
    else if ( !strcmp(str, "dva") ) {
        printf("dva\n");
    }
    else {
        printf("neco jineho\n");
    }
    return 0;
}