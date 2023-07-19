#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int * array;
    size_t size, capacity;
} typ;

int main ( ) {
    int numbers, size = 0, capacity = 0;
    int * pole = {};

    pole = (int*) malloc( 2 * sizeof( pole ) );

    printf("enter a number\n");

    while( scanf(" %d", &numbers) == 1 ) {
        if(pole == NULL){
            printf("NULL\n");
            free(pole);
            return 1;
        }
        if( size >= capacity ) {
            capacity = capacity * 2 + 4;
            pole = (int*) realloc( pole, capacity * sizeof(int) );
        }
        printf("size: %d\ncapacity: %d\n", size, capacity);
        printf("your number is %d\n", pole[size++] = numbers );
        printf("enter a number\n");
    }

    printf("konec\n");

    free(pole);
    return 0;
}

