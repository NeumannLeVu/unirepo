#include <stdio.h>

typedef union{
	struct {
		unsigned char byte1;
		unsigned char byte2;
		unsigned char byte3;
		unsigned char byte4;
	} bytes;
	unsigned int i;
}prekrytyInt;

int main(void) {
	prekrytyInt prInt;
	prInt.i = 0x12345678;
	printf("Reprezentace cisla 0x%x v pameti je 0x%x 0x%x 0x%x 0x%x.\n",
		prInt.i, prInt.bytes.byte1, prInt.bytes.byte2, prInt.bytes.byte3, prInt.bytes.byte4);
	return 0;
}
