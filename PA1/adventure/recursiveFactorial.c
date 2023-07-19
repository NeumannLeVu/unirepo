#include <stdio.h>

int calls;

unsigned long long recFactorial ( int n ) {
    unsigned long long sum = 0;
    calls++;
    return ( n == 1 && n - 1 == 0 ) ? 1 : sum = n * recFactorial( n - 1 );
}

int main () {
    int n;
    printf( "Enter a number for factorial:\n" );
    scanf( " %d", &n );
    unsigned long long res = recFactorial( n );
    printf( "Factorial of %d is %llu\n", n, res );
    printf("Calls: %d\n", calls);
}