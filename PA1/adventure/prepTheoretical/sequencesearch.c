#include <stdio.h>
#include <string.h>

/* vrať index prvku v poli, -1, pokud tam prvek není */
int hledejSeZarazkou(int pole[], int volny, int x) {
	int i = 0;
	pole[volny] = x; /* uložení zarážky */
	while (pole[i] != x)
		i++;
	if (i < volny)
		return i; /* hodnota nalezena */
	return -1; /* hodnota nenalezena */
}

/* vrať index prvku v poli, -1, pokud tam prvek není */
int hledej(int pole[], int delkaPole, int x) {
	int i = 0;
	while (i < delkaPole && pole[i] != x)
		i++;
	if (i < delkaPole)
		return i; /* hodnota nalezena */
	return -1; /* hodnota nenalezena */
}

int main ( int argc, char * argv[] ) {
    char sflag[] = "flag";
    int pole[10] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, };

    if ( !strcmp ( sflag, argv[1] ) ) {
        int res2 = hledejSeZarazkou( pole, 9, 3);
        if ( res2 == -1 ) printf("flag used, hodnota nenalezena\n");
        else printf("flag used, hodnota nalezena, i = %d\n", res2);
    }
    else {
        int res1 = hledej( pole, 10, 3);
        if ( res1 == -1) printf("flag not used, hodnota nenalezena\n");
        else printf("flag not used, hodnota nalezena, i = %d\n", res1);
    }

    return 0;
}