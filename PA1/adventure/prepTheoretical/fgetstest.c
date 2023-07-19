#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main ( void ) {
    char name[128];
    while( fgets ( name, sizeof(name), stdin ) != NULL ) {
        if ( *name == '\n' )
            break;
        //realloc needed
        printf("Your original line is %s", name);
        printf("|*\n");
    }
    return 0;
}