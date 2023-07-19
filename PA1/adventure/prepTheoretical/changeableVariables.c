#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

void printMaxAPrum(int tiskniMax, int tiskniPrum, int pocet, double d1, ...) {
	double prumer, maximum, cislo;
	va_list param;
	int i;

	prumer = d1;
	maximum = d1;
	va_start(param, d1);

	i = pocet - 1;
	while (i > 0) {
		cislo = va_arg(param, double);
		if(maximum < cislo) 
            maximum = cislo;
        prumer += cislo;     
		i--;
	}

	va_end(param);
	prumer = prumer / pocet;
	if (tiskniMax)
		printf("Nejvetsi cislo je %g. \n", maximum);
	if (tiskniPrum)
		printf("Prumer je %g. \n", prumer);
}

int main() {
	printMaxAPrum(1, 1, 4, 3.0, 5.0, 3.0, 6.0);
	return 0;
}