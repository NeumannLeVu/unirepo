#include <stdio.h>
#include <math.h>

int main ( void ){
    unsigned int a, b, c;
    printf("Enter numbers of lenghts: ");
    while ( scanf( "%u %u %u", &a, &b, &c ) != 3 || a + b <= c || b + c <= a || a + c <= b ){
        printf("Wrong input, try again!\n");
        
        while( fgetc ( stdin ) != '\n'){

        }

    }
    int perimeter = a + b + c;
    double s = perimeter / (double) 2;
    double area = sqrt( s*(s-a)*(s-b)*(s-c) );
    printf ( "The area is %g cm2.\n", area );
    return 0;
}