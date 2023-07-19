#include <stdio.h>

int main(void) {
	int i = 1, j = 9;

DOSKOK:
	for (; j > 1; j++) {
		i = 1;
        printf("\n");
        //printf("j = %d\n", j);
		do {
			if( i == j) {
				j--;
				goto DOSKOK;
			}
			printf("i: %d ", i);
			i++;
		} while (i < 10);
	}
    printf("\n");
	return 0;
}