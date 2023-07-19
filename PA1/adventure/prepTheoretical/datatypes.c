#include <stdio.h>

int main ( void ) {
    long l = 123456789012345678;
    printf(" %ld\n", l);

    long i = 123456789012345678;
    printf(" %d\n", i);

    double digits = 1e4;
    printf(" %lf\n", digits);

    digits = 1e-4;
    printf(" %lf\n", digits);

    digits = .1e1;
    printf(" %lf\n", digits);

    digits = (3,9);
    printf(" %lf\n", digits);

    return 0;
}