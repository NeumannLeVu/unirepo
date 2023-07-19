#include <errno.h> /* obsahuje definici globální proměnné errno, pro ukládání kódů */
                   /* chyby v případě neúspěchu některých standardních funkcí */
#include <stdio.h>
#include <string.h> /* obsahuje deklaraci funkce strerror(), vrací */
                    /* řetězec odpovídající kódu chyby v errno */

int main (void) {
    char jmSouboru[] = "neco.txt";
    FILE * soubor = fopen(jmSouboru,"r");
    if (soubor != NULL) {
        fclose(soubor);
        printf("Soubor %s se podarilo otevrit.\n", jmSouboru);
    } else {
        int chyba = errno; /* aby nám ji nepřepsala další chyba */
        fprintf(stderr, "Soubor %s se nepodarilo otevrit. Chyba:%s\n", jmSouboru, strerror(chyba));
    }
    return 0;
}
