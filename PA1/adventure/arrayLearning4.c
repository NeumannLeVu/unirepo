#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[100];
    int number;
} play;

int main ( ) {
    //int i = 0;
    int res = 0;
    char *inp;
    play * array;

    array = (play*) malloc( 5 * sizeof(*array) );

    while( 1 ) {
        printf("Enter number and name: ");
        res = scanf(" %d", &array->number);
        inp = fgets( array->name, 100, stdin );
        array->name[strlen(array->name) - 1] = 0;
        printf("Your number and name is: %d%s\n", array->number,  array->name);
        
        if( res == 0 || inp == NULL ){
            printf("Nespravny vstup\n");
            free(array);
            return 1;
        }
        else if( res == EOF ){
            free(array);
            return 0;
        } 
    }
    return 0;

    free(array);
}