#include <stdio.h>

int main ( void ) {
    unsigned int x, y, z;
    printf("Zadejte barvu v RGB formatu:\n");
    if (scanf(" rgb ( %u , %u , %u ) ", &x, &y, &z) != 3|| (x | y | z) > 255 || feof(stdin)) {
        printf("Nespravny vstup.\n");
        return 0;
    }
    printf("#%02X%02X%02X\n", x, y, z);
    return 0;
}
