#include <stdio.h>
#include<stdlib.h>

typedef struct {
	int pocet;
	int pole[];
} OtevrenePole;

OtevrenePole * vytvor(int pocet) {
	OtevrenePole *p;
	p = (OtevrenePole*) malloc(sizeof (*p) + pocet * sizeof(int));
	p->pocet = pocet;
	return p;
}

int main(void) {
	OtevrenePole kopieP;
	OtevrenePole *p = vytvor(10);

	for (int i = 0; i < p->pocet; p->pole[i++] = i);
	for (int i = 0; i < p->pocet; printf("%d ", p->pole[i++]));
	printf("\n");

	kopieP = *p; //troubles

	printf("Velikost struktury s otevrenym polem je %d bytu.\n", sizeof(*p));
	printf("Adresa p: %d\np->pocet: %d\np->pole:  %d\n", p, &p->pocet, p->pole);

	//printf("Velikost kopie struktury s otevrenym polem je %d bytu.\n", sizeof(kopieP));
	//printf("Adresa kopieP: %d\nkopieP.pocet: %d\nkopieP.pole:  %d\n", &kopieP, &kopieP.pocet, kopieP.pole);

	//for (int i = 0; i < kopieP.pocet; printf("%d ", kopieP.pole[i++]));

	free(p); /* nezapomeňme uvolnit paměť */
	return 0;
}