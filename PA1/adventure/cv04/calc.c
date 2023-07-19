#include<stdio.h>

int main () {
    double num1, num2, result2 = 0;
    int result = 0;
    char sign, equal;

    printf("Zadejte vzorec:\n");
    
    if (scanf(" %lf %c", &num1, &sign) == 2) {
        if ( sign == '+' ) {
            scanf(" %lf %c", &num2, &equal);
            if (equal == '=') {
                result2 = num1 + num2;
                printf("%g\n", result2);
            }
            else {
                printf("Nespravny vstup.\n");
                return 0;
            }                
        }
        else if ( sign == '-' ) {
            scanf(" %lf %c", &num2, &equal);
            if (equal == '=') {
                result2 = num1 - num2;
                printf("%g\n", result2);
            }
            else {
                printf("Nespravny vstup.\n");
                return 0;
            }                
        }
        else if ( sign == '*' ) {
            scanf(" %lf %c", &num2, &equal);
            if (equal == '=') {
                result2 = num1 * num2;
                printf("%g\n", result2);
            }
            else {
                printf("Nespravny vstup.\n");
                return 0;
            }                
        }
        else if ( sign == '/' ) {
            scanf(" %lf %c", &num2, &equal);
            if (equal == '=' && num2 != 0) {
                result = num1 / num2;
                printf("%i\n", result);
            }
            else {
                printf("Nespravny vstup.\n");
                return 0;
            }                
        }
        else {
            printf("Nespravny vstup.\n");
        }
    }
    else {
        printf("Nespravny vstup.\n");
    }
    return 0;
}