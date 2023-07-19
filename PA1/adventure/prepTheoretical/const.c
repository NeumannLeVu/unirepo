#include <stdio.h>

int main ( ) {
    const int x = 20;

    //variable having fixed
    printf("old x = %d\n", x);

    //wrong change of fixed variable
    //
    //x = 25;
    //printf(" %d\n", x);
    //

    int const * ptr;

    ptr = &x;

    //*ptr = 25;

    printf("new x = %d\n", x);

    printf("address of x = %p\n", (void*)&x);

    return 0;
}
