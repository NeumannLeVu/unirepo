#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main ( void ) {
    char * line = NULL; 
    size_t size = 0;
    FILE * file = fopen( "mujSoubor.txt", "rw" );
    
    while( getline( &line, &size, file ) != -1 ) {
        if ( *line == '\n' ) break;
        printf("|*\n");
        printf("Your original line is %s", line);
        printf("|*\n");
    }
    fclose( file );
    
    free(line);
    return 0;
}