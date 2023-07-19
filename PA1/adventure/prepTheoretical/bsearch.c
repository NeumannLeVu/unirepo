#include <stdio.h>
#include <stdlib.h>

/*
int hledejPulenim(int pole[], int pocet, int x) {
	int dolni = 0, horni = pocet - 1;
	while (dolni <= horni) {
		int stred = (dolni + horni)/2;
		if (x < pole[stred])
			horni = stred - 1;
		else if (x > pole[stred])
			dolni = stred + 1;
		else
			return stred;
	}
	return -1; // nenalezen 
}
*/

void printPole(int * pole, int n) {
	for (int i = 0; i < n; i++)
		printf("%4d ", pole[i]);
	printf("\n");
}

int intCmp(const void * a, const void * b) {
	const int * ia = (const int *)a; /* přetypování */
	const int * ib = (const int *)b;

	return (*ia > *ib) - (*ia < *ib);
}

int main(void) {
	int pole[] = { 7, 3, 4, 1, -1, 23, -43, 2, -4, 5, -102, 544, 87, 4598, 9, 254 };
	int hledam;
	int * nalezeno;
	int velikostPole = sizeof(pole)/sizeof(pole[0]);

	printf("Razeni cisel: neserazene \n");
	printPole(pole, velikostPole);
	qsort(pole, velikostPole, sizeof(int), intCmp); /* razeni */
	hledam = -1;
	nalezeno = (int*)bsearch(&hledam, pole, velikostPole, sizeof(pole[0]), intCmp);
	printf("Razeni cisel: serazene \n");
	printPole(pole, velikostPole);
	if (nalezeno != NULL)
		printf("Prvek nalezen na indexu %ld.\n", nalezeno - pole );
	else
		printf("Prvek nenalezen.\n");
	
    
    //printf("NALEZENO IS %d\n", *nalezeno);
    
    return 0;
}
