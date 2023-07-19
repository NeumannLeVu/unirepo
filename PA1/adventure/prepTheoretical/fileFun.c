#include <stdio.h>

int main(void) {
    FILE * zalohaStdOut = stdout; /* uschovej pro obnovení */
    stdout = fopen("mujSoubor.txt","w"); /* přesměruj výstup */
    printf("Zapisuji na stdout. \n");
    fclose(stdout);

    stdout = zalohaStdOut;
    printf("A zase na obrazovku....\n");
    return 0;
}
