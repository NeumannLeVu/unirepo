#include <stdio.h>

void vymena(int * p, int * q) {
	int pom;
	pom = *p;
	*p = *q;
	*q = pom;
}

void bubbleSort(int a[], int n) {
	int vymeneno = 0;
    do {
		vymeneno = 0;
		for (int i = 1; i < n; i++)
			if (a[i-1]>a[i]) {
				vymena(&a[i-1], &a[i]);
				vymeneno = 1;
			}
		n--;
	} while (vymeneno);
}

void vypisPole( int pole[], int velikost ) {
    for (int i = 0; i < velikost; ++i )
        printf(" %d", pole[i]);
    printf("\n");
}

int main () {
    int pole[] = {78 , 4, -5, 45, 0, 89, 487, 36, 2, 87, -45};
    int velikost = sizeof(pole)/sizeof(int);
    bubbleSort( pole, velikost );
    vypisPole( pole, velikost );
    return 0;
}