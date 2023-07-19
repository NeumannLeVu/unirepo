#include <stdio.h>
#include <stdlib.h>

/* zjistí, zda je pole již seřazené */
int jeSerazene (int *pole, int n) {
	while (--n >= 1) {
		if (pole[n] < pole[n-1])
			return 0;
	}
	return 1;
}

/* projde celé pole a aktuální prvek prohodí s náhodně vybraným prvkem v poli */
void zamichej(int * pole, int n) {
	for (int i = 0; i < n; i++) {
		int x = pole[i];
		int ii = rand() % n;
		pole[i] = pole[ii];
		pole[ii] = x;
	}
}

/* vlastní řadící algoritmus */
void bogosort(int * pole, int n) {
	while (!jeSerazene(pole, n))
		zamichej(pole, n);
}

int main(void) {
	int poleCisel[] = {78 , 4, -5, 45, 0, 89, 487, 36, 2, 87, -45};
	bogosort(poleCisel, 11);
	for (int i = 0; i < 11; i++)
		printf("%d ", poleCisel[i]);
	printf("\n");
	return 0;
}
