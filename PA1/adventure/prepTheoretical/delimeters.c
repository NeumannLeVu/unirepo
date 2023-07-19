#include <stdio.h>

int main ( void ) {
    int v1[9] = {1,2,3,4,5,6,7,8,9};
    for ( int i = 0 ; i < 9 ; ++i )
        printf("%d\n", *(i+v1));

    char peklo[6] = "Peklo";
    printf("\n");
    for ( int i = 0 ; i < 6 ; ++i )
        printf("%c\n", *(i+peklo));

    //validni vyraz z dusledku *(i+peklo) == *(peklo+i)
    printf("%c\n", 4["Peklo"]);

    printf("Success\n");
    return 0;
}