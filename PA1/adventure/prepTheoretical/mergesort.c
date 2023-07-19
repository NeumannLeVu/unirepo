#include <stdio.h>
#include <stdlib.h>

void vypisPole( int pole[], int velikost ) {
    for (int i = 0; i < velikost; ++i )
        printf(" %d", pole[i]);
    printf("\n");
}

void merge(int a[], int b[], int levy, int pravy, int poslPravy) {
	int poslLevy = pravy - 1, i = levy, prvniLevy = levy;

	while (levy <= poslLevy && pravy <= poslPravy)
		b[i++] = (a[levy] < a[pravy]) ? a[levy++] : a[pravy++];

	while (levy <= poslLevy)
		b[i++] = a[levy++];
	while (pravy <= poslPravy)
		b[i++] = a[pravy++];
}

void mergeSortRek(int a[], int pom[], int prvni, int posl) {
	if (prvni < posl) {
		int stred = (prvni + posl)/2;
		mergeSortRek(a, pom, prvni, stred);
		mergeSortRek(a, pom, stred + 1, posl);
		merge(a, pom, prvni, stred + 1, posl);
        //vypisPole( a, posl );
		for (int i = prvni; i <= posl; i++)
			a[i] = pom[i];
	}
    else return;
}

void mergeSort(int a[], int n) {
	int * pom = (int*)malloc(n * sizeof(int));
	mergeSortRek(a, pom, 0, n - 1);
	free(pom);
}

int main () {
    int pole[] = {78 , 4, -5, 45, 0, 89, 487, 36, 2, 87, -45};
    int velikost = sizeof(pole)/sizeof(int);
    mergeSort( pole, velikost );
    vypisPole( pole, velikost );
    return 0;
}