#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char m_Name[101];
    long long m_Amount;
} TObject;

/*--------------------cmpObjects--------------------*/
int cmpObjects ( const void * aPtr, const void * bPtr ) {
    TObject *ptr1 = (TObject*)aPtr, *ptr2 = (TObject*)bPtr;
    return ptr2->m_Amount - ptr1->m_Amount;
}

/*--------------------displayPosition--------------------*/
int displayPosition( TObject ** storage, size_t following, size_t * size, long long * summary, int * g ) {
    size_t * tmpArray, tmp = 1, i = 0, count = 0, z = 0, f = 0, x = 0, d = 0;
    long long sum = 0;

    if( *size == 0 ) {
        tmpArray = NULL;
        return 0;
    }

    tmpArray = (size_t *) malloc( following * sizeof( *tmpArray ) );

    while( i < following ) {
        if( (*storage)[ i ].m_Amount == (*storage)[ i + 1 ].m_Amount ) {
            tmp++;
            i++;
        }
        else if( (*storage)[ i ].m_Amount >= (*storage)[ i + 1 ].m_Amount ) {
            tmpArray[ count ] = tmp;
            tmp = 1;
            count++;
            i++;
        }
        else {
            free( tmpArray );
            return 0;
        }

        if( i + 1 > *size ) { 
            while( z < i ) {
                if( tmpArray[ f ] == 1 ) {
                    if( *g )
                        printf( "%ld. %s, %lldx\n", x + tmpArray[ f ], (*storage)[ z ].m_Name, (*storage)[ z ].m_Amount );
                    f++;
                    x++;
                    z++;
                }
                else {
                    for( d = 0; d < tmpArray[ f ]; d++ ) {
                        if( *g )
                            printf( "%ld.-%ld. %s, %lldx\n", x + 1, x + tmpArray[ f ], (*storage)[ z ].m_Name, (*storage)[ z ].m_Amount );
                        z++;
                    }
                    x = x + tmpArray[ f ];
                    f++;
                }
            }

            for( size_t f = 0; f < i; f++ ) {
                sum = (*storage)[f].m_Amount + sum;
            }
            *summary = sum;

            free( tmpArray );
            return 0;
        }
    }

    if( *size > following && ( (*storage)[ i - 1 ].m_Amount > (*storage)[ i ].m_Amount ) )
        i--;

    if( *size > following && ( (*storage)[ i - 1 ].m_Amount == (*storage)[ i ].m_Amount ) ) {
        while( ( ( i + 1 ) < *size ) && ( i >= following ) && ( (*storage)[ i ].m_Amount == (*storage)[ i + 1 ].m_Amount ) ) {
            tmp++;
            i++;
        }

        tmpArray[ count ] = tmp;
        while( z < i ) {
            if( tmpArray[ f ] == 1 ) {
                if( *g )
                    printf( "%ld. %s, %lldx\n", x + tmpArray[ f ], (*storage)[ z ].m_Name, (*storage)[ z ].m_Amount );
                f++;
                x++;
                z++;
            }
            else {
                for( d = 0; d < tmpArray[ f ]; d++ ) {
                    if( *g )
                        printf( "%ld.-%ld. %s, %lldx\n", x + 1, x + tmpArray[ f ], (*storage)[ z ].m_Name, (*storage)[ z ].m_Amount );
                    z++;
                }
                x = x + tmpArray[ f ];
                f++;
            }
        }
    }
    else if( *size > following && ( (*storage)[ i - 1 ].m_Amount > (*storage)[ i ].m_Amount ) ) {
        while( z <= i ) {
            if( tmpArray[ f ] == 1 ) {
                if( *g )
                    printf( "%ld. %s, %lldx\n", x + tmpArray[ f ], (*storage)[ z ].m_Name, (*storage)[ z ].m_Amount );
                f++;
                x++;
                z++;
            }
            else {
                for( d = 0; d < tmpArray[ f ]; d++ ) {
                    if( *g )
                        printf( "%ld.-%ld. %s, %lldx\n", x + 1, x + tmpArray[ f ], (*storage)[ z ].m_Name, (*storage)[ z ].m_Amount );
                    z++;
                    if( d == 10){
                        break;
                    }
                }
                x = x + tmpArray[ f ];
                f++;
            }
        }
    }
    else {
        free( tmpArray );
        return 0;
    }

    for( size_t f = 0; f <= i; f++ ) {
            sum = (*storage)[f].m_Amount + sum;
    }
    *summary = sum;

    free( tmpArray );
    return 1;
}

/*--------------------objectCheck--------------------*/
int objectCheck( TObject object, TObject *** storage, size_t * index, size_t ** size ) {     
    int result = 0;

    for( size_t i = 0; i < (**size); i++ ) {
        result = strcmp( (**storage)[i].m_Name, object.m_Name );
        if( result == 0 ) {
            *index = i;
            return 1;
        }
    }
    return 0;
}

/*--------------------storeObjects--------------------*/
void storeObjects( TObject ** storage, TObject object, size_t * size, size_t * capacity ) {
    size_t index = 0; 

    if( *size >= *capacity ) {
        *capacity = sizeof( **storage ) + (*capacity) * 2;
        (*storage) = (TObject*) realloc( (*storage), (*capacity) * sizeof( **storage ) );
    }
    
    if( objectCheck( object,  &storage , &index, &size ) == 1 ) { 
        (*storage)[index].m_Amount ++;
    }
    else {
        (*storage)[*size] = object;
        (*size)++;
    }
}

/*--------------------loadObjects--------------------*/
int loadObjects( TObject * object ) {
    char sign;
    int input_sign = scanf( " %c", &sign );

    if( ( input_sign != 1 || ( sign != '+' && sign != '#' 
        && sign != '?' ) ) && input_sign != EOF )
        return 0;
    else if( input_sign == EOF )
        return -1;
    else if( sign == '?' )
        return 3;
    else if( sign == '#' )
        return 2;

    if( int input_str = scanf(" %100s", object->m_Name ) == 1 ) {
        int len = strlen( object->m_Name );
        if( sign == '+' && input_str == 1 && len < 100 && object->m_Name[len] == '\0' ) {
            object->m_Amount = 1;
            return 1;
        }
        else {
            return 0;
        }
    }

    return 4;
}

/*--------------------main--------------------*/
int main ( ) {
    TObject tmp = { };
    TObject * storage = { };
    int result = 0, res = 0, g = 0;
    size_t size = 0, capacity = 0;
    long long following; 
    long long summary = 0;
    
    printf( "Pocet sledovanych:\n" );
    res = scanf( " %lli", &following );
    if( res != 1 || following <= 0 ) {
        printf("Nespravny vstup.\n");
        return 1;
    }
    else {
        printf( "Pozadavky:\n" );
        while( 1 ) {
            result = loadObjects ( &tmp );        
            if( result == 1 ) {
                storeObjects( &storage, tmp, &size, &capacity );
            }
            else if( result == 2 ) {
                qsort( storage, size, sizeof( *storage ), cmpObjects );
                g = 1;
                displayPosition( &storage, following, &size, &summary, &g );
                printf( "Nejprodavanejsi zbozi: prodano %lld kusu\n", summary );
            }
            else if( result == 3 ) {
                qsort( storage, size, sizeof( *storage ), cmpObjects );
                g = 0;
                displayPosition( &storage, following, &size, &summary, &g );
                printf( "Nejprodavanejsi zbozi: prodano %lld kusu\n", summary );
            }
            else if( result == -1 ) {
                free( storage );
                return 0;
            }
            else{
                printf("Nespravny vstup.\n");
                free( storage );
                return 1;
            }
        }
    }
    return 0;
}