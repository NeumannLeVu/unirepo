#include <stdio.h>
#define arrsize 15


int main ( ) {
    char * ptr;
    char array[10] = "abc de";

    ptr = array;

    printf( "your char[%d] is %c\n", 0, *&*&*&*&*&*&*&*(ptr+1));
    return 0;
}