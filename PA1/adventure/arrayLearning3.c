#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int number;
    char name[100];
} object;
typedef struct {
    object * array;
    size_t size, capacity;
} field;
int main ( ) {
    int result = 0;
    field data = {};
    object tmp = {};
    while( 1 ){
        printf("Enter number and name:\n");
        result = scanf(" %d", &tmp.number);
        if( result != 1 && result != EOF ) {
            printf("Nespravny vstup.\n");
            free(data.array);
            return 1;
        }
        else if( result == EOF ) {
            printf("EOF se povedl :)\n");
            free(data.array);
            return 0;
        }
        
        fgets(tmp.name, 100, stdin); 

        if( data.size >= data.capacity ){
            data.capacity = 1000 + data.capacity * 2;
            data.array = (object*) realloc( data.array, data.capacity * sizeof( data.array[0] ) );
        }

        data.array[data.size++] = tmp;
    }
    free(data.array);
    return 0;
}