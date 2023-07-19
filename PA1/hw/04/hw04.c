#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 1000000
#define ID 100000

//funkce na kontrolu vstupu 
int controlInput( int*id, int*to ) {
    int tmp1, tmp2, res = 0;
    char sign;
    
    res = scanf( " %c %d", &sign, &tmp1 );
    //pokud na vstup dostaneme znak +, pak zapiseme cislo
    if( ( res == 2 && sign == '+' && tmp1 >= 0 && tmp1 <= 99999 ) ) {
        *id = tmp1;
        return 1;
    }
    //pokud na vstup dostaneme znak ?, 
    //pak zazadame o dalsi vstup a dostaneme interval
    else if ( res == 2 && sign == '?' && 
        scanf( " %d", &tmp2 ) == 1 && tmp1 >= 0 
        && tmp2 >= tmp1 && tmp2 < MAX ) {
        *id = tmp1;
        *to = tmp2;
        return 2;
    }
    else if ( res == EOF ) {
        return 3;
    }
    return 0;
}

//funkce na kontrolu mnozstvi prvku
int *repFunc( int id ) {
    static int repeats[ID];
    repeats[id]++;
    return repeats;
}

//funkce na zapis vsech prvku, ktere prosli vstupem 
int *histFunc( int access, int id ) {
    static int history[MAX];
    history[access] = id;
    return history; 
}

//funkce na kontrolu mnozstvi prvku v intervalu
void interFunc( int id, int to, int hist[MAX] ) {
    int size = 0, uniq = 0;
    int interval[ID] = {0};
    
    size = to - id + 1;

    for( int i = id; i <= to; i++ ) {
        if( interval[hist[i]] == 0 ) {
            interval[hist[i]]++;
            uniq++;
        }
        interval[hist[i]]++;
    }
    printf("> %d / %d\n", uniq, size);
}

int main ( ) {
    int res = 0, id = 0, to = 0, access = 0;
    int *rep;
    int *hist;

    printf("Pozadavky:\n");
    
    //funkce bezi dokud neni nespravny vstup nebo EOF
    while( true ) {
        res = controlInput( &id, &to );
        if( res == 1 && access < MAX ) {
            rep = repFunc( id );
            if( rep[id] == 1 ) 
                printf( "> prvni navsteva\n" );
            else
                printf( "> navsteva #%d\n", rep[id] );
            hist = histFunc( access, id );
            access++; 
        }
        else if( res == 2 ) {
            if( to > access - 1 ) {
                printf( "Nespravny vstup.\n" );
                return 1;
            }
            else {
            interFunc( id, to, hist );
            continue;
            }
        }
        else if( res == 3 ) {
            return 0;
        }
        else {
            printf( "Nespravny vstup.\n" );
            return 1;
        }
    }
    return 0;
}