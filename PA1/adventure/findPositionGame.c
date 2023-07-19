#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Tento program je prevzat z: https://gitlab.fit.cvut.cz/wrzecond/pa1-2021-cviceni/blob/master/cv05/game.c

// "Konstanty" pro nas program
#define MINS -10.0
#define MAXS  10.0
#define DIST  0.05

// Funkce slouzici k nacteni cisla
// pri uspechu vrati 1 a ulozi cislo do numPtr
// pri neuspechu vrati 0 a numPtr zachova
int loadNumber ( double * numPtr ) {
    int res;
    double num;
    // Nacitame, dokud nedosahneme uspechu
    while ( (res = scanf("%lf", &num)) != 1 ) { 
        // EOF = konecna, tudy cesta nevede
        if ( res == EOF ) return 0;

        // Vycistime vstup a zkusime to znovu
        printf("Toto neni cislo, zkus to znova.\n");
        while ( (res = getchar()) != '\n' && res != EOF );
    }

    // Uspesne nacteno, ulozime cislo a skoncime
    *numPtr = num;
    return 1;
}

// Funkce slouzici k nacteni souradnic,
// tedy dvou desetinnych cisel
// vraci uspech pokud se nactou obe dve cisla
int loadCoordinates ( double * x, double * y ) {
    printf("Zadej souradnice:\n");
    return loadNumber(x) && loadNumber(y);
}

// Funkce slouzici k naskalovani vystupu intu
// z rand() na pole v nasi hre
double scaleInt ( int x ) {
    return ( ( ((double) x / RAND_MAX) *
              (MAXS - MINS ) ) + MINS );
}

// Funkce, ktera pseudonahodne vygeneruje cil
void generateTarget ( double * x, double * y ) {
    srand(time(NULL));
    int x1 = rand(), x2 = rand();
    *x = scaleInt(x1);
    *y = scaleInt(x2);
}

// Funkce, ktera spocita vzdalenost mezi dvema
// body v rovine (lze pouzit take hypot z math.h)
double distance ( double lx, double ly,
                  double rx, double ry ) {
    double diffX = (rx - lx), diffY = (ry - ly);
    return sqrt(diffX * diffX + diffY * diffY);
}

int main ( void ) {
    // Budeme potrebovat aktualni souradnice hrace, cile,
    // predchozi se soucasnou vzdalenosti a pocet pokusu
    double playerX, playerY, targetX, targetY,
           previousDistance, playerDistance;
    int tryCount = 1;

    // Na zacatku vygenerujeme cil a vypocitame vzdalenost
    // vuci pocatecni pozici [0;0]
    generateTarget(&targetX, &targetY);
    previousDistance = distance(0, 0, targetX, targetY);

    // Dokud hrac dava, nacitame od nej souradnice
    while ( loadCoordinates (&playerX, &playerY) ) {
        // Spocitame aktualni vzdalenost hrace
        playerDistance = distance(playerX, playerY,
                                  targetX, targetY);

        // Pokud jsme dost blizko, vyhravame a hra konci
        if ( playerDistance <= DIST ) {
            printf("Hori! Cil: %f %f. Pocet pokusu: %d\n",
                    targetX, targetY, tryCount);
            return 0;
        }

        // Jinak vypiseme informaci o poloze
        printf(playerDistance < previousDistance ?
                "Prihoriva.\n" : "Sama voda.\n");

        // Aktualizujeme vzdalenost a pocet pokusu
        previousDistance = playerDistance;
        ++tryCount;
    }

    // Hrac zadal EOF = vzdal to
    printf("Vzdals to :-( Cil: %f %f\n", targetX, targetY);
    return 0;
}
