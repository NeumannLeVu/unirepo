#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void func ( int**ptr, int * size, int * cap, int * numb ) {
    int tmp;
    if(*size >= *cap){
        *cap = (*cap) * 3 + 4;
        *ptr = (int*) realloc( *ptr, (*cap) * sizeof(int) );
    }

    printf("size: %d, cap:%d\n", *size, *cap);
    printf("sizeof ptr: %ld\n", sizeof(*ptr));
    
    (*ptr)[*size] = *numb;
    printf("ptr[%d] = %d\n", *size, (*ptr)[*size]);
}

int main ( ) {
    int * ptr = { }, numb, size = 0, cap = 0, res = 0;

    while ( 1 ) {
        printf("enter\n");
        res = scanf("%d", &numb);
        if(res != 1) {
            free(ptr);
            return 1;
        }
        func(&ptr, &size, &cap, &numb);
        size++;
    }
    free(ptr);
    return 0;
}