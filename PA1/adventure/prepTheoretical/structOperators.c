#include <stdio.h>

typedef struct TComplex {
	double re, im;
} TCOMPLEX;

int main (void) {
	TCOMPLEX x, *y = &x;

	x.re = 10;  /* <=> (&x)->re  = 10; */
	y->im  = 20;  /* <=> (*y).im = 20; */

    printf("x.re %lf\n", x.re);
    printf("y->im %lf\n", y->im);

	return 0;
}