#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[100];
    int number;
} play;

int main ( ) {
    int i = 0;
    play array[5];
    while( i < 5 ) {
        printf("Enter number and name: ");
        scanf(" %d", &array->number);
        fgets(array->name, 100, stdin);
        array->name[strlen(array->name) - 1] = 0;
        printf("Your number and name is: %d%s\n", array->number,  array->name);
        i++;
    }
    return 0;
}