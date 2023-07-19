#ifndef __PROGTEST__
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#endif /* __PROGTEST__ */

int leapControl( int y ) {
    if( ( y % 4 == 0 && ( ( y % 400 == 0 || y % 100 != 0 ) && y % 4000 != 0 ) ) && y >= 1600 )
        return 1;
    else
        return 0;    
}

void leapYear ( int y1, int y2, int m1, int d1, int m2, int d2, long long * leaps ) {
    
    long long tmp1 = 0;

    if( y1 == y2 && leapControl( y1 ) && ( m1 < 2 || ( m1 == 2 && d1 < 29 ) ) && ( m2 < 2 || ( m2 == 2 && d2 < 29 ) ) )
        tmp1 = tmp1 + 0;
    else if( y1 == y2 && leapControl( y1 ) && ( m1 > 1 && d1 > 28 ) && ( m2 > 1 && d2 > 28 ) )
        tmp1 = tmp1 + 0;
    else if( y1 == y2 && leapControl ( y1 ) && ( m1 < 2 || ( m1 == 2 && d1 < 29 ) ) && ( m2 > 2 ) )
        tmp1++;
    else if( y1 < y2 && leapControl( y1 ) && leapControl( y2 ) == 0 && ( m1 < 2 || ( m1 == 2 && d1 < 29 ) ) )
        tmp1++;
    else if( y1 < y2 && leapControl( y1 ) && leapControl( y2 ) && ( m1 < 2 || ( m1 == 2 && d1 < 29 ) ) && ( m2 < 2 || ( m2 == 2 && d2 < 29 ) ) )
        tmp1++;
    else if( y1 < y2 && leapControl( y1 ) && leapControl( y2 ) == 0 && ( m1 > 2 ) )
        tmp1 = tmp1 + 0;
    else if( y1 < y2 && leapControl( y1 ) && leapControl( y2 ) && ( m1 > 2 ) && ( m2 > 2 ) )
        tmp1++;
    else if( y1 < y2 && leapControl( y1 ) && leapControl( y2 ) && ( m1 < 2 || ( m1 == 2 && d1 < 29 ) ) && ( m2 > 2 ) ) {
        tmp1++;
        tmp1++;
    }
    else if( y1 < y2 && leapControl( y1 ) && leapControl( y2 ) && ( m1 > 2 ) && ( m2 < 2 || ( m2 == 2 && d2 < 29 ) ) )
        tmp1 = tmp1 + 0;
    else if( y1 < y2 && leapControl( y1 ) && leapControl( y2 ) == 0 && ( m1 < 2 || ( m1 == 2 && d1 < 29 ) ) && ( m2 > 2 ) )
        tmp1++;
    else if( y1 < y2 && leapControl( y1 ) && leapControl( y2 ) == 0 && ( m1 > 2 ) && ( m2 < 2 || ( m2 == 2 && d2 < 29 ) ) )
        tmp1 = tmp1 + 0;
    else if( y1 < y2 && leapControl( y1 ) == 0 && leapControl ( y2 ) && ( m2 < 2 || ( m2 == 2 && d2 < 29 ) ) )
        tmp1 = tmp1 + 0;
    else if( y1 < y2 && leapControl( y1 ) == 0 && leapControl ( y2 ) && ( m2 > 2 ) )
        tmp1++;

    for( y1 = y1 + 1; y1 < y2; y1++ ) {
        if( ( y1 % 4 == 0 && ( ( y1 % 400 == 0 || y1 % 100 != 0 ) && y1 % 4000 != 0 ) ) && y1 >= 1600 ) {
            tmp1++;
        }
    }
    *leaps = tmp1;
}

long long daysCounter ( int y1, int y2, int m1, int d1, int m2, int d2, long long leaps ) {
    int months[13] = { 0, 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int mdays = 0;
    long long days = 0, ydays = 0;

    //inside one year
    if( y1 == y2 ) {
        days = ( months[m2] + d2 ) - ( months[m1] + d1 ) + leaps;
        return days;
    }
    //outside one year
    else {
        ydays = ( long long ) ( y2 - y1 - 1 ) * 365;
        mdays = ( ( 365 + months[m2] + d2 ) - ( months[m1] + d1 ) );
        days = ( ydays + mdays + leaps );
        return days;
    }

    
    return 0;
}

long long energyCounter ( int y1, int y2, int m1, int m2, int d1, int d2, int h1, int h2, int i1, int i2, long long leaps ) {
    int secs = 0, mins1 = 0, mins2 = 0, mins = 0, hrs1 = 0, hrs2 = 0, hrs = 0; 
    long long int result = 0, days = 0;;

    int minscons[60] = { 0, 4, 5, 2, 3, 3, 1, 5, 4, 1,
                            4 + 2, 4, 5, 2, 3, 3, 1, 5, 4, 1, 
                            5 + 2, 4, 5, 2, 3, 3, 1, 5, 4, 1, 
                            2 + 2, 4, 5, 2, 3, 3, 1, 5, 4, 1,
                            3 + 2, 4, 5, 2, 3, 3, 1, 5, 4, 1,
                            3 + 2, 4, 5, 2, 3, 3, 1, 5, 4, 1 };
    int hrscons[24] = { 0, 4, 5, 2, 3, 3, 1, 5, 4, 1,
                           4 + 2, 4, 5, 2, 3, 3, 1, 5, 4, 1, 
                           5 + 2, 4, 5, 2 };
    //within one day
    if( daysCounter( y1, y2, m1, d1, m2, d2, leaps ) == 0 ) {
        if( i1 <= i2 && h1 <= h2 ) {
            secs = ( i2 - i1 ) * 200;
            if( i1 < 60 && i2 <= 60 ) {
                for( int j = 0; j <= i1; j++ ){
                    mins1 = minscons[j] + mins1;
                }
                for( int k = 0; k <= i2; k++ ){
                    mins2 = minscons[k] + mins2;
                }
            }
            if( h1 < 23 && h2 <= 23 ) {
                for( int j = 0; j <= h1; j++ ){
                    hrs1 = minscons[j] + hrs1;
                }
                for( int k = 0; k <= h2; k++ ){
                    hrs2 = minscons[k] + hrs2;
                }
            }
            
            hrs = hrs2 - hrs1;
            mins = mins2 - mins1 + ( h2 - h1 ) * 12200;
        }
        else if ( i1 > i2 && h1 <= h2 ) {
            secs = ( 60 - i1 + i2 ) * 200;
            for( int j = i1+1; j <= 59; j ++ ){
                mins1 = minscons[j] + mins1;          
            }
            for( int k = 0; k <= i2; k++ ){
                mins2 = minscons[k] + mins2;
            }
            mins = mins1 + mins2 + 5;
            hrs = ( h2 - h1 - 1 ) * 12200;
            for( int j = 0; j <= h1; j++ ){
                hrs1 = minscons[j] + hrs1;
            }
            for( int k = 0; k <= h2; k++ ){
                hrs2 = minscons[k] + hrs2;
            }
            hrs = hrs2 - hrs1 + hrs;
        }

        result = secs + mins + hrs;
    }
    else {
        days = ( daysCounter( y1, y2, m1, d1, m2, d2, leaps ) - 1 ) * 292886;
        secs = (60 - i1 + i2) * 200;
        //minutes for i1
        for( int j = i1 + 1; j <= 59; j++ ) {
            mins1 = minscons[j] + mins1;           
        }
        //minutes for i2
        for( int k = 0; k <= i2; k++ ){
            mins2 = minscons[k] + mins2;
        }
        mins = mins1 + mins2 + 5;
        //hours
        hrs = ( 23 - h1 + h2 ) * 12200;
        for( int j = h1 + 1; j <= 23; j++ ) {
            hrs1 = hrscons[j] + hrs1;
        }
        for( int k = 0; k <= h2; k++ ) {
            hrs2 = hrscons[k] + hrs2;
        }
        hrs = hrs + hrs1 + hrs2 + 6;
        result = hrs + mins + secs + days;
    }
    return result;
}

int energyConsumption ( int y1, int m1, int d1, int h1, int i1, int y2, int m2, int d2, int h2, int i2, long long * consumption ) {
    long long leaps = 0;

    //osetreni vstupu 1
    if( leapControl( y1 ) && ( m1 == 2 ) && ( d1 > 29 ) ) {
        return 0;
    }
    else if( ( m1 == 2 && d1 > 28 ) && !leapControl( y1 ) ){
        return 0;       
    }

    if( y1 <= 0 || m1 <= 0 || d1 <= 0 || h1 < 0 || i1 < 0 || m1 > 12 || h1 > 23 || i1 > 59 ||
        ( ( m1 == 1 || m1 == 3 || m1 == 5 || m1 == 7 || m1 == 8 || m1 == 10 || m1 == 12 ) && d1 > 31 ) || 
        ( ( m1 == 4 || m1 == 6 || m1 == 9 || m1 == 11 ) && d1 > 30 ) ) {
        return 0;
    }

    if( leapControl( y1 ) && ( m2 == 2 ) && ( d2 > 29 ) ) {       
        return 0;       
    }
    else if( ( m2 == 2 && d2 > 28 ) && !leapControl( y2 ) ){   
        return 0;       
    }

    if( y2 <= 0 || m2 <= 0 || d2 <= 0 || h2 < 0 || i2 < 0 || m2 > 12 || h2 > 23 || i2 > 59 || 
        ( ( m2 == 1 || m2 == 3 || m2 == 5 || m2 == 7 || m2 == 8 || m2 == 10 || m2 == 12 ) && d2 > 31 ) || 
        ( ( m2 == 4 || m2 == 6 || m2 == 9 || m2 == 11 ) && d2 > 30 ) ) {
        return 0;
    }

    //osetreni vstupu 2
    if( y1 > y2 ) {
        return 0;
    }
    else if( ( y1 == y2 ) && ( m1 > m2 ) ) {
        return 0;
    }
    else if( ( y1 == y2 ) && ( m1 == m2 ) && ( d1 > d2 ) ) {
        return 0;
    }
    else if( ( y1 == y2 ) && ( m1 == m2 ) && ( d1 == d2 ) && ( h1 > h2 ) ) {
        return 0;
    }
    else if( ( y1 == y2 ) && ( m1 == m2 ) && ( d1 == d2 ) && ( h1 == h2 ) && ( i1 > i2 ) ) {
        return 0;
    }

    //number of leap years
    leapYear( y1, y2, m1, d1, m2, d2, &leaps );

    //day counter
    daysCounter( y1, y2, m1, d1, m2, d2, leaps );

    printf( "consumption energy: %lli\n", energyCounter ( y1, y2, m1, m2, d1, d2, h1, h2, i1, i2, leaps ) );

    * consumption = energyCounter ( y1, y2, m1, m2, d1, d2, h1, h2, i1, i2, leaps );

    return 1;
}

#ifndef __PROGTEST__
int main ( int argc, char * argv [] )
{
  long long int consumption;

  assert ( energyConsumption ( 2021, 10,  1, 13, 15,
                               2021, 10,  1, 18, 45, &consumption ) == 1
           && consumption == 67116LL );
  assert ( energyConsumption ( 2021, 10,  1, 13, 15,
                               2021, 10,  2, 11, 20, &consumption ) == 1
           && consumption == 269497LL );
  assert ( energyConsumption ( 2021,  1,  1, 13, 15,
                               2021, 10,  5, 11, 20, &consumption ) == 1
           && consumption == 81106033LL );
  assert ( energyConsumption ( 2024,  1,  1, 13, 15,
                               2024, 10,  5, 11, 20, &consumption ) == 1
           && consumption == 81398919LL );
  assert ( energyConsumption ( 1900,  1,  1, 13, 15,
                               1900, 10,  5, 11, 20, &consumption ) == 1
           && consumption == 81106033LL );
  assert ( energyConsumption ( 2021, 10,  1,  0,  0,
                               2021, 10,  1, 12,  0, &consumption ) == 1
           && consumption == 146443LL );
  assert ( energyConsumption ( 2021, 10,  1,  0, 15,
                               2021, 10,  1,  0, 25, &consumption ) == 1
           && consumption == 2035LL );
  assert ( energyConsumption ( 2021, 10,  1, 12,  0,
                               2021, 10,  1, 12,  0, &consumption ) == 1
           && consumption == 0LL );
  assert ( energyConsumption ( 2021, 10,  1, 12,  0,
                               2021, 10,  1, 12,  1, &consumption ) == 1
           && consumption == 204LL );
  assert ( energyConsumption ( 2021, 11,  1, 12,  0,
                               2021, 10,  1, 12,  0, &consumption ) == 0 );
  assert ( energyConsumption ( 2021, 10, 32, 12,  0,
                               2021, 11, 10, 12,  0, &consumption ) == 0 );
  assert ( energyConsumption ( 2100,  2, 29, 12,  0,
                               2100,  2, 29, 12,  0, &consumption ) == 0 );
  assert ( energyConsumption ( 2400,  2, 29, 12,  0,
                               2400,  2, 29, 12,  0, &consumption ) == 1
           && consumption == 0LL ); 

return 0;
}
#endif /* __PROGTEST__ */
