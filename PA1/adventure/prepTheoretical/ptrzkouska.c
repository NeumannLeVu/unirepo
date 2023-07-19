#include <stdio.h>

int main ( ) {
    int x = 0, *ptr;//, *null;
    ptr = &x;

    *ptr = 5;
    
    //null = NULL;
    //*null = 0; crush
    //void * nothing = &x;
    //*nothing = 5; crush

    int pole[]={1,2,3,4};
    int * array = pole;

    *(array + 2) = 10;
    int * array2;
    array2 = array + 2;

    int i = array2 - array;

    int sizes = array2 < array;

    printf("i = %d\n", i);

    printf("sizes = %d\n", sizes);

    printf("x = %d\n", x);

    printf("address in array = %p\n", (void*)array);
    return 0;
}