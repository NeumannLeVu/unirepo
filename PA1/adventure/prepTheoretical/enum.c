#include <stdio.h>

typedef enum {FALSE = 0, TRUE} BOOLEAN;

int main (void) {
	BOOLEAN b = TRUE;

	if (b == TRUE)
		printf("PRAVDA\n");
	else
		printf("NEPRAVDA\n");
	return 0;
}