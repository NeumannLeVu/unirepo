#include <stdio.h>

int main (void) {
	int a[5] = { 1, 3, 5, 7, 9 };
	char b[] = "test";

	printf("%d %c\n", 1[a], 2[b]); /* 3 s */
	printf("%d\n", "help!"[5][a]); /* 1 */ /*why??*/
	return 0;
}