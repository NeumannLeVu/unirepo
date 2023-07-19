#include <stdio.h>
#include <stdlib.h>

double version = 1.125;
static int sum = 0;

void prictiDvojnasobek (int co) {
	int pom = 2 * co;
    sum = sum + pom;
}

int main() {
	int pocetCiselDelitelnych7 = 0;
	printf("Verze programu je %g\n", version);
	for (int i = 0; i < 100; i++) {
		int jeDelitelne7 = i % 7 == 0;
		if (jeDelitelne7)
			pocetCiselDelitelnych7++;
		prictiDvojnasobek(i);
	}
	printf("Pocet cisel delitelnych 7 v intervalu 0-99 je %d \n", pocetCiselDelitelnych7);
	printf("sum dvojnasobku cisel v intervalu 0-99 je %d \n", sum);
	return 0;
}
