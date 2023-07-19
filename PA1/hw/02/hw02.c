#include <stdio.h>
#include <math.h>
#include <limits.h>

//locating the interval where the number is in 
void borderCheck( long long position, int base, long long * border,
                  int * sector, long long * borderreal ) {
    long long bordermax = 0, interval = 0, realborder = 0;
    int i = 0;

    for( i = 0 ; position > bordermax; i++ ) {
        bordermax = i * ( base - 1 ) * pow( base, i - 1) + bordermax;
        interval = i * ( base - 1 ) * pow( base, i - 1);
    }
    i--;
    realborder = pow( base, i - 1 );

    *borderreal = realborder;
    *border = bordermax - interval;
    *sector = i;
}

//the function is below
void findNumber( long long position, long long border,
                 int sector, int base, long long borderreal );

//position of the digit
void findDigit( long long position, long long border, int sector, unsigned * digit ) {
    long long digitlength = 0;
    
    digitlength = ( ( position - border - 1 ) % sector );
    *digit = digitlength + 1;
}

//finding the number and its digit position
int main ( ) {
    long long position, border = 0, borderreal = 0;
    unsigned digit = 0;
    int base, sector = 0, input = 0;
    char pointer = '^';
    
    //input position of the digit and its base
    printf( "Pozice a soustava:\n" );
    while( ( input = scanf( " %lld %d", &position, &base ) ) == 2 
        && base > 1 && base < 37 && position >= 0 && input != EOF) {
        if( position == 0 ) {
            printf( "0\n" );
            printf( "^\n" );
            continue;
        }

        borderCheck( position, base, &border, &sector, &borderreal );

        findNumber( position, border, sector, base, borderreal );  
        
        findDigit( position, border, sector, &digit);  
        printf( "\n%*c\n", digit, pointer );
    }

    if( ( input != 2 || base < 2 || base > 36 || position <= 0 ) && input != EOF ) {
        printf("Nespravny vstup.\n");
        return 1;
    }

    return 0;
}

//determine the number and convert it to the right numerical system
void findNumber( long long position, long long border,
                 int sector, int base, long long borderreal ) {
    long long result = 0, final = 0;
    char numb = '0';
    
    result = ( ( position - (border + 1) ) / sector ) + (borderreal);
    
    for( int i = sector - 1 ; i >= 0 ; i-- ) {
        final = result / pow( base, i );       
        //sorry for spaghetti code :'(
        switch ( final ) {
            case 0:
                numb = '0';
                break;
            case 1:
                numb = '1';
                break;
            case 2:
                numb = '2';
                break;
            case 3:
                numb = '3';
                break;
            case 4:
                numb = '4';
                break;
            case 5:
                numb = '5';
                break;
            case 6:
                numb = '6';
                break;
            case 7:
                numb = '7';
                break;
            case 8:
                numb = '8';
                break;
            case 9:
                numb = '9';
                break;
            case 10:
                numb = 'a';
                break;
            case 11:
                numb = 'b';
                break;
            case 12:
                numb = 'c';
                break;
            case 13:
                numb = 'd';
                break;
            case 14:
                numb = 'e';
                break;
            case 15:
                numb = 'f';
                break;
            case 16:
                numb = 'g';
                break;
            case 17:
                numb = 'h';
                break;
            case 18:
                numb = 'i';
                break;
            case 19:
                numb = 'j';
                break;
            case 20:
                numb = 'k';
                break;
            case 21:
                numb = 'l';
                break;
            case 22:
                numb = 'm';
                break;
            case 23:
                numb = 'n';
                break;
            case 24:
                numb = 'o';
                break;
            case 25:
                numb = 'p';
                break;
            case 26:
                numb = 'q';
                break;
            case 27:
                numb = 'r';
                break;
            case 28:
                numb = 's';
                break;
            case 29:
                numb = 't';
                break;
            case 30:
                numb = 'u';
                break;
            case 31:
                numb = 'v';
                break;
            case 32:
                numb = 'w';
                break;
            case 33:
                numb = 'x';
                break;
            case 34:
                numb = 'y';
                break;
            case 35:
                numb = 'z';
                break;
            default:
                printf( "Over the permitted remainder! Not cool! >:-(\n" );
                break;
        } 
        printf( "%c", numb);     
        result = result - final * pow( base, i );     
    }
}

//please do not copy my work :-]