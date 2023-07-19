#include <stdio.h>
#include <limits.h>

int main ( void ) {
    int x = INT_MAX, y, z;

    //overflow;
    y = x + 1;

    z = INT_MIN - 1;

    printf("max = %d\nmin = %d\ny = %d\nz = %d\n", INT_MAX, INT_MIN, y, z);
    return 0;
}