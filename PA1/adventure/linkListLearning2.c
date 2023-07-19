#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Struktura popisujici prvek spojoveho seznamu
typedef struct Node {
	int m_Value; // hodnota
	struct Node * m_Next; // ukazatel na dalsi prvek
} TNode;

// Prazdny seznam = NULL
void listCreate ( TNode ** head ) { // O(1)
    *head = NULL;
}

int listEmpty ( TNode * head ) { // O(1)
    return head == NULL; // to stejne co return !head;
}

// Vytvoreni prvku spojoveho seznamu
TNode * nodeCreate ( int value, TNode * next ) { // O(1)
    TNode * node = (TNode *) malloc ( sizeof(*node) );
    node->m_Value = value;
    node->m_Next = next;
    return node;
}

// Funkce zrusi prvek a vrati ukazatel na dalsi prvek
TNode * nodeDelete ( TNode * node ) { // O(1)
    TNode * next = node->m_Next; // nutna pomocna promenna
    free (node);
    return next;
}

// Vytvorime novy prvek a nastavime mu aktualni head jako next
// a nasledne jen zmenime ukazatel na head
void listPushFront ( TNode ** head, int value ) { // O(1)
    *head = nodeCreate ( value, *head );
}

// Smazani seznamu = postupne prochazime a mazeme prvky
// az nam zbyde NULL, koncime
void listDelete ( TNode ** head ) { // O(n)
    TNode * current = *head;
    while ( current != NULL ) {
        current = nodeDelete (current);
    }
    *head = NULL;
}

// Spocitani delky seznamu (iterativne)
size_t listCount ( TNode * head ) { // O(n)
    size_t count = 0;

    // Zakladni cyklus pro praci se spojovym seznamem
    TNode * current = head;
    while ( current != NULL ) {
        ++count; // akce ktera se ma provest
        current = current->m_Next;
    }

    return count;
}

// Funkce pro vypis prvku spojoveho seznamu
void listPrint ( TNode * head ) { // O(n)
    TNode * current = head;
    printf("Head");
    while ( current != NULL ) {
        printf(" -> %d", current->m_Value);
        current = current->m_Next;
    }
    printf("\n");
}

void listPushBack ( TNode ** head, int value ) { // O(n)
    // Pridani na zacatek a konec prazdneho seznamu je totez
    if ( listEmpty (*head) ) {
        listPushFront ( head, value );
        return;
    }

    // Musime projit seznam, abychom nasli jeho konec
    TNode * current = *head;
    while ( current->m_Next != NULL ) {
        current = current->m_Next;
    }
    // v current bude na konci cyklu ulozen posledni prvek

    current->m_Next = nodeCreate ( value, NULL );
    // za poslednim prvkem nakonec jen vytvorime novy prvek
}

// Funkce odstrani prvek ze zacatku spojoveho seznamu
// navratova hodnota 0 = neni co odstranit, 1 = prvek byl odstranen
// odstraneny prvek se ulozi do vstupne-vystupniho parametru value
int listPopFront ( TNode ** head, int * value ) { // O(1)
    if ( listEmpty (*head) ) return 0;
    *value = (*head)->m_Value;
    *head = nodeDelete ( *head );
    return 1;
}

// Stejna semantika jako odstranovani ze zacatku, ale z konce
int listPopBack ( TNode ** head, int * value ) {
    if ( listEmpty (*head) ) return 0;

    // Odstraneni z jednoprvkoveho seznamu je stejne zepredu i zezadu
    if ( (*head)->m_Next == NULL )
        return listPopFront ( head, value );

    // Mame alespon 2 prvky, posunujeme se na konec
    TNode * previous = *head, * current = (*head)->m_Next;
    while ( current->m_Next != NULL ) {
        previous = current;
        current = current->m_Next;
    }
    // v current bude na konci cyklu ulozen posledni prvek
    // v previous bude ulozen predposledni

    *value = current->m_Value; // nastaveni odstranovane hodnoty
    previous->m_Next = nodeDelete (current); // nodeDelete vraci NULL
    return 1;
}

// Funkce odstrani ze seznamu vsechny vyskyty prvku value
// navratova hodnota = pocet odstranenych prvku
size_t listRemove ( TNode ** head, int value ) {
    if ( listEmpty (*head) ) return 0; // nic jsem neodstranil
    size_t removedCount = 0;

    TNode * previous = NULL, * current = *head;
    while ( current != NULL ) {
        // Nechci mazat, jdu dale
        if ( current->m_Value != value ) {
            previous = current;
            current = current->m_Next;
            continue;
        }

        ++removedCount;

        // Pokud mazu ze zacatku, musim zmenit head pointer
        if ( previous == NULL )
            current = *head = nodeDelete (current);
        else
            current = previous->m_Next = nodeDelete (current);
    }

    return removedCount;
}

// Otoceni spojoveho seznamu s vyuzitim pomocneho seznamu
void listReverse ( TNode ** head ) {
    TNode * helper = NULL;
    int value;

    // Umyslne je zde vyuzito popFront a pushFront,
    // jelikoz maji casovou slozitost O(1), tedy celkova
    // slozitost reverse bude O(n) a ne O(n^2)
    while ( listPopFront ( head, &value ) )
        listPushFront ( &helper, value );

    *head = helper;
}

// Asserty pro kontrolu funkcnosti programu
int main ( void ) {
    TNode * head;
    listCreate ( &head );
    assert ( listEmpty (head) );
    assert ( listCount (head) == 0 );
    for ( int i = 1; i <= 10; ++i )
        listPushFront ( &head, i );
    assert ( !listEmpty (head) );
    listPrint (head); // 10 9 8 7 6 5 4 3 2 1
    assert ( listCount (head) == 10 );

    listDelete ( &head );
    listPrint (head); // nic
    assert ( listEmpty (head) );

    for ( int i = 1; i <= 10; ++i )
        listPushBack ( &head, i );
    listPrint (head); // 1 2 3 4 5 6 7 8 9 10
    assert ( listCount (head) == 10 );

    int value;
    for ( int i = 1; i <= 5; ++i )
        assert ( listPopFront ( &head, &value ) && value == i );
    listPrint (head); // 6 7 8 9 10
    assert ( listCount (head) == 5 );

    for ( int i = 10; i >= 8; --i )
        assert ( listPopBack ( &head, &value ) && value == i );
    listPrint (head); // 6 7
    assert ( listCount (head) == 2 );

    for ( int i = 4; i <= 7; ++i )
        listPushBack ( &head, i );
    listPrint (head); // 6 7 4 5 6 7
    assert ( listCount (head) == 6 );

    listReverse ( &head );
    listPrint (head); // 7 6 5 4 7 6
    assert ( listCount (head) == 6 );

    assert ( listRemove ( &head, 4 ) == 1 );
    listPrint (head); // 7 6 5 7 6
    assert ( listCount (head) == 5 );

    assert ( listRemove ( &head, 7 ) == 2 );
    listPrint (head); // 6 5 6
    assert ( listCount (head) == 3 );

    assert ( listRemove ( &head, 6 ) == 2 );
    listPrint (head); // 5
    assert ( listCount (head) == 1 );

    assert ( listRemove ( &head, 9 ) == 0 );
    assert ( listCount (head) == 1 );

    assert ( listRemove ( &head, 5 ) == 1 );
    listPrint (head); // nic
    assert ( listCount (head) == 0 );
    assert ( listEmpty (head) );

    listDelete ( &head );
    return 0;
}
