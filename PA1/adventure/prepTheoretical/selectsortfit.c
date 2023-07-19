#include <stdio.h>

void vymena(int * p, int * q) {
	int pom = *p;
	*p = *q;
	*q = pom;
}

void selectSort(int a[], int n) {
	for (int i = 0; i < n - 1; i++) {
		int imin = i;
		for (int j = i + 1; j < n; j++)
			if (a[j] < a[imin])
				imin = j;
		if (imin != i)
			vymena(&a[imin], &a[i]);
	}
}

void vypisPole( int pole[], int velikost ) {
    for (int i = 0; i < velikost; ++i )
        printf(" %d", pole[i]);
    printf("\n");
}

int main () {
    int pole[] = {78 , 4, -5, 45, 0, 89, 487, 36, 2, 87, -45};
    int velikost = sizeof(pole)/sizeof(int);
    selectSort( pole, velikost );
    vypisPole( pole, velikost );
    return 0;
}