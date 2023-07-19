#include <stdio.h>

int main ( void ) {
    int y = 0;
    int * x;
    x = &y;
    printf("the address of y is %p\n", (void*)x);
    printf("the right address of y is %p\n", (void*)&y);
    return 0;
}