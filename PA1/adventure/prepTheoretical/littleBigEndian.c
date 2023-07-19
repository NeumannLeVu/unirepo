#include <stdio.h>

union {
	short int x;
	int y;
} testData;

int main ( ) {
    testData.y = 0x1234;

    if (sizeof(testData.x) == sizeof(testData.y))
        printf("unknown\n");
    else if (testData.x == 0x1234)
        printf("little-endian\n");
    else
        printf("big-endian\n");
    return 0;
}