#include <stdio.h>
#include <math.h>
#include <float.h>

double epsilon ( double t, double p ) {
    return fabs( t - p ) <= 1024 * DBL_EPSILON * ( t + p );
}

int main ( void ) {
    double a, b, c, perimetr1 = 0, s1 = 0, area1 = 0,
           x, y, z, perimetr2 = 0, s2 = 0, area2 = 0;
    char d, e, foo;
    char * obrazec1;
    char * obrazec2;

    printf( "Obrazec #1\n" );
    scanf( " %c", &d );

    if ( d == 'S' && scanf( " %lf%c", &a, &foo ) == 2 && foo == '\n' && a > 0 ) {
        perimetr1 = a * 4;
        area1 = a * a;
        obrazec1 = (char *) "ctverec #1";
    }
    else if ( d == 'R' && scanf( " %lf %lf%c", &a, &b, &foo ) == 3 && foo == '\n' && a > 0 && b > 0 && a != b ) {
        perimetr1 = 2 * ( a + b );
        area1 = a * b;
        obrazec1 = (char *) "obdelnik #1";
    }
    else if ( d == 'T' && scanf( " %lf %lf %lf%c", &a, &b, &c, &foo ) == 4 && a > 0 && b > 0 && c > 0 && foo == '\n' && a + b > c && b + c > a && a + c > b && !epsilon ( a + b, c ) && !epsilon ( a + c, b ) && !epsilon ( b + c, a ) ) {
        perimetr1 = ( a + b + c );
        s1 = perimetr1 / 2;
        area1 = sqrt( s1 * ( s1 - a ) * ( s1 - b ) * ( s1 - c ) );
        obrazec1 = (char *) "trojuhelnik #1";
    }
    else {
        printf("Nespravny vstup.\n");
        return 1;
    }
    
    printf( "Obrazec #2\n" );
    scanf( " %c", &e );
    
    if ( e == 'S' && scanf( " %lf%c", &x, &foo ) == 2 && foo == '\n' && x > 0 ) {
        perimetr2 = x * 4;
        area2 = x * x;
        obrazec2 = (char *) "ctverec #2";
    }
    else if ( e == 'R' && scanf( " %lf %lf%c", &x, &y, &foo ) == 3 && x > 0 && y > 0 && x != y && foo == '\n' ) {
        perimetr2 = 2 * ( x + y );
        area2 = x * y;
        obrazec2 = (char *) "obdelnik #2";
    }
    else if ( e == 'T' && scanf( " %lf %lf %lf%c", &x, &y, &z, &foo ) == 4 && x > 0 && y > 0 && z > 0 && foo == '\n' && x + y > z && y + z > x && x + z > y && !epsilon ( x + y, z ) && !epsilon ( x + z, y ) && !epsilon ( z + y, x ) ) {
        perimetr2 = ( x + y + z );
        s2 = perimetr2 / 2;
        area2 = sqrt( s2 * ( s2 - x ) * ( s2 - y ) * ( s2 - z ) );
        obrazec2 = (char *) "trojuhelnik #2";
    } 
    else {
        printf("Nespravny vstup.\n");
        return 1;
    }
    
    if ( epsilon (perimetr1, perimetr2) ) { 
        printf( "Obvod: %s = %s\n", obrazec1, obrazec2 );
    }
    else if ( perimetr1 > perimetr2 ) {
        printf( "Obvod: %s > %s\n", obrazec1, obrazec2 );
    }
    else {
        printf( "Obvod: %s < %s\n", obrazec1, obrazec2 );
    }

    if ( epsilon (area1, area2) ) { 
        printf( "Obsah: %s = %s\n", obrazec1, obrazec2 );
    }
    else if ( area1 > area2 ) {
        printf( "Obsah: %s > %s\n", obrazec1, obrazec2 );
    }
    else {
        printf( "Obsah: %s < %s\n", obrazec1, obrazec2 );
    }

    return 0;
}