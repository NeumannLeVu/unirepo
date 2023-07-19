#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Prevede vsecha pismena v retezci na mala */
void strToLower (const char * str) {
    
    char * string = strdup(str);

    printf("our string is %s\n", string);

    /*
    int i = 0;
	while ( i < 7 ) {
		*(string+i) = tolower(*(string+i));
	    i++;
	}
    */

    char * tmp = string;
	while (*tmp) {
		*tmp = tolower(*tmp);
	    tmp++;
	}

    printf("our lowered string is %s\n", string);

    free(string);
}

/* Vyplni pole hodnotami 0 */
void zeroFill (int * array, int len) {
	while (len --)
		*array++ = 0;
	/* priorita postfixoveho ++ je vyssi nez priorita operatoru *
	* tedy vyraz se chape takto: *(array++)
	* inkrement se vztahuje k ukazateli, ktery projde postupne cele
	* pole. Protoze se jedna o postfixovou variantu, vyraz v zavorkach ma hodnotu
	* puvodniho ukazatele, ktery je nasledne dereferencovany a na misto kam smeruje
	* je umistena 0. Zvetsena hodnota ukazatele se pouzije v dalsi iteraci
	*/
}

/* Zvetsi vsechna cisla v poli o 1 */
void incAllElements (int * array, int len) {
	while (len --)
		(*array++)++;
	/* Kompaktni zapis vyuzivajici priorit operatoru lze prepsat: (*(array++))++
	* Vnitrni ++ posouva ukazatel po poli.Dereference pracuje s puvodni
	* (nezvetsenou hodnotou) ukazatele, kterou dereferencuje a pomoci
	* vnejsiho ++ zvetsi o 1. Zvetsena hodnota ukazatele bude pouzita v dalsi
	iteraci. Lze prepsat i na verzi: ++ * array++;
	*/
}

int main ( void ) {
    int array[] = {1,2,3,4,5,6,7,8,9,0};

    zeroFill( array, 10 );

    printf("Array is ");
    for( int i = 0; i < 10; ++i )
        printf(" %d", array[i]);
    printf("\n");

    strToLower( "AbEcDe" );

    return 0;
}