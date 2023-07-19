#include <stdio.h>

void vloz(int a[], int n, int x) {
	int i = n - 1;
	for (; i >= 0 && a[i] > x; i--)
		a[i+1] = a[i]; /* odsun */
	a[i+1] = x; /* vlozeni */
}

void insertSort(int a[], int n) {
	for (int k = 1; k < n; k++)
		vloz(a, k, a[k]);
}

void vypisPole( int pole[], int velikost ) {
    for (int i = 0; i < velikost; ++i )
        printf(" %d", pole[i]);
    printf("\n");
}

int main () {
    int pole[] = {78 , 4, -5, 45, 0, 89, 487, 36, 2, 87, -45};
    int velikost = sizeof(pole)/sizeof(int);
    insertSort( pole, velikost );
    vypisPole( pole, velikost );
    return 0;
}