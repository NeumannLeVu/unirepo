#include <stdio.h>
#include <stdlib.h>

void vypisPole(int pole[], int velikostPole) {
	for(int i=0; i<velikostPole;i++)
		printf("%5d", pole[i]);
	printf("\n");
}

int * vratPoleNahodCisel(int velikostPole) {
	int * pole = (int*)malloc(velikostPole * sizeof(int));
	for(int i = 0; i < velikostPole; i++)
		pole[i] = rand()%100+1;
	return pole;
}

int main(void) {
	int * pole = vratPoleNahodCisel(100);
	vypisPole(pole, 100);
	free( pole );
	return 0;
}