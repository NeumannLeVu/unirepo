#include <stdio.h>
#include <stdlib.h>

int x = 7;

void f1(int x){
	printf("%d \n", x);
}

void f2(){
	printf("%d \n", x);
}

int main() {
	int x = 11;
	printf("%d \n", x);
	{
		int x = 5;
		{
			int x = 6;
			printf("%d \n", x);
		}
		printf("%d \n", x);
	}
	f1(-3);
	f2();
	return 0;
}

