#include <stdio.h>

int main ( void ) {
    int cislo, soucet = 0;
	char jmenoSouboru[] = "soubor1.txt";
	FILE * soubor;
	soubor = fopen(jmenoSouboru, "r"); //musi byt zakoncen 0;
	do {
		fscanf(soubor, "%d", &cislo);
		printf("%d ", cislo); soucet += cislo;
	} while (cislo);
	fclose(soubor);
	printf("\nsoucet cisel je : %d\n", soucet);
	return 0;
}