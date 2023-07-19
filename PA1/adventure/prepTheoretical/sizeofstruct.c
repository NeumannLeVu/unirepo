#include <stdio.h>

int main ( void ) {
    struct size {
        char ch1[10];
        int i;
        char s[1];
        long long l;
        char ch2[2];
    };

    printf("size of struct is %zd\n", sizeof(struct size));
    
}