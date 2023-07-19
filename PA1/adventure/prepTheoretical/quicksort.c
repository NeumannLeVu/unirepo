#include <stdio.h>
#include <stdlib.h>

int compareFunction ( const void * a, const void * b ) {
    int A = *(int*) a, B = *(int*) b;
    //if ( A - B > 0 ) return 1;
    //else if ( B - A > 0 ) return -1;
    //else return 0;
    return ( A - B ) ? 1 : ( B - A ) ? -1 : 0;
}

void vypisPole( int pole[], int velikost ) {
    for (int i = 0; i < velikost; ++i )
        printf(" %d", pole[i]);
    printf("\n");
}

int main () {
    int pole[] = {78 , 4, -5, 45, 0, 89, 487, 36, 2, 87, -45};
    int velikost = sizeof(pole)/sizeof(int);
    qsort( pole, velikost, sizeof(int), compareFunction );
    vypisPole( pole, velikost );
    return 0;
}

/* MANIACI
typedef struct student {
	char jmeno[MAXDELKA];
	char prijmeni[MAXDELKA];
	float prumer;
} Student;

 //vrací int, jestliže je první prvek menší, pak záporné èíslo
 //jestliže je vìtší, pak kladné číslo pokud jsou stejné, nulu

int porovnejPodleProspechu(const void * a, const void * b) {
	Student aa = *(Student*)a;
	Student bb = *(Student*)b;
	if (aa.prumer < bb.prumer)
		return -1;
	if (aa.prumer > bb.prumer)
		return 1;
	return 0;
}
int porovnejPodleJmena(const void * a, const void * b) {
	Student aa = *(Student*)a;
	Student bb = *(Student*)b;
	int podlePrijmeni = strcmp(aa.prijmeni,bb.prijmeni);
	if (podlePrijmeni)
		return podlePrijmeni;

	// prijmeni se shoduji, rozdel podle jmena
	return strcmp(aa.jmeno,bb.jmeno);
}
int main(int argc, char * argv[]) {
	Student studenti[]= {{"Pepa","Novak",1.2},
		                 {"Petr","Prochazka",1.8},
		                 {"Chuck","Norris",0.99},
		                 {"Pepa","Zdepa",3.8},
		                 {"Petr","Novak",1.1}
		                };

	qsort((void*)studenti, 5, sizeof(Student), porovnejPodleProspechu);
	// qsort((void*)studenti,5,sizeof(Student),porovnejPodleJmena);

	for (int i = 0; i < 5; i++)
		printf("%10s, %10s, %5g \n",
		    studenti[i].prijmeni, studenti[i].jmeno, studenti[i].prumer);
	printf("\n");
	return 0;
}
*/