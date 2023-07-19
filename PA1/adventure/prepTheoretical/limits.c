#include <stdio.h>
#include <limits.h>

int main ( void ) {
    int x = INT_MAX, y;
    y = x + 1;
    printf("int max %d\nx = %d\ny = %d\n", INT_MAX, x, y);
    return 0;
}