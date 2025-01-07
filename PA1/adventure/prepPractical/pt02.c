/* 
Student registration system

Parafráze zadání (jedná se o jednodušší verzi zadání, která měla vystačit na 10 bodů, pro plný počet nebyl omezen ani počet jmen ani jejich délka)

Ukolem je vytvořit rozhraní pro správu studentů ucházejících se o splnění zkoušky.
Na vstupu jsou zadáná jména studentů ve formátu X: Jmeno1 Jmeno2 Jmeno3,
kde „X“ je buď písmeno „R“ (zaregistroval se na zkoušku) nebo „P“ (přišel na zkoušku).

Jmeno1, Jmeno2 a Jmeno3 má maximálně 32 znaků a může být zadáno jedno až tři jména studenta, přičemz mezi jmény je právě jedna mezera.
BONUS: Pocet jmen nebyl omezeny a jejich velikost taky nebyla omezena.

Jména studentů jsou stejná i pakliže nejsou ve stejném pořadí, nebo mají jinak velká písmena
Ladislav Vagner == Vagner Ladislav == LaDIslAV VagNER.

Ukolem je:
1) vypsat ty studenty, kteří se zaregistrovali na zkoušku, ale nepřišli
2) vypsat ty studenty, kteří přišli na zkoušku, ale nezaregistrovali se

Výpis jmen studentů musí být ve stejnem pořadí jako při zadání jmen a také case-sensitivite jako na vstupu.
např. vstup Franta PEPA jeDnička → výstup Franta PEPA jeDnička
Poradi vypsání ruznych jmen studentu neni urceno, Progtest si jej upraví.

Pokud byli zadáni studenti přihlášní na zkoušku se stejným jménem např. Jarda Pepa == PePA jaRDA,
ale registrován byl pouze jeden student s tímto jménem (např. JArda PePA), tak platí priorita toho, který byl na vstupu zadaný jako první.

Nespravny Vstup:
1) Nejdrive se zadavaji Registrovani studenti a poté Přítomní. Pokud na vstupu je zadán Registrovaný student až po přítomném je vstup chybný.
2) Na začátku řádky není identifikátor P nebo R.
! prádný vstup není nesprávný vstup 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 32
#define MAX_WORDS 3

typedef struct TList {
    struct TList *next;
    char *name;
} TLIST;

TLIST *createItem(char *name) {
    TLIST *newItem = (TLIST *)malloc(sizeof(TLIST));
    newItem->name = (char *)malloc(strlen(name) + 1);
    strcpy(newItem->name, name);
    newItem->next = NULL;
    return newItem;
}

void delItem(TLIST *item) {
    free(item->name);
    free(item);
}

TLIST *add2List(TLIST **list, TLIST *last, char *name) {
    TLIST *newItem = createItem(name);
    if (*list == NULL)
        *list = newItem;
    else
        last->next = newItem;
    return newItem;
}

void delList(TLIST *list) {
    if (list == NULL)
        return;
    delList(list->next);
    delItem(list);
}

void strLwr(char *str) {
    for (char *p = str; *p; p++)
        *p = tolower(*p);
}

// return tokenized string in the array of words
char **tokenizer(char *s) {
    char *tok1 = strtok(s, " "),
         **arr = (char **)malloc(MAX_WORDS * sizeof(char*));
    for(int i = 0; i < MAX_WORDS; ++i) {
        arr[i] = tok1 ? tok1 : (char*) " ";
        tok1 = strtok(NULL, " ");
    }
    return arr;
}

// Compare function for qsort
int cmpStr(const void *a, const void *b) {
    const char **strA = (const char **)a;
    const char **strB = (const char **)b;
    return strcmp(*strA, *strB);
}

int compareNames(char *s1, char *s2) {
    // make a deep copy to not modify the original string
    char *n1 = (char *)malloc(strlen(s1) + 1),
         *n2 = (char *)malloc(strlen(s2) + 1);
    strcpy(n1, s1); strcpy(n2, s2);
    // case insensitive comparison
    strLwr(n1); strLwr(n2);
    // sort words for orderless comparison
    char **arr1 = tokenizer(n1), 
         **arr2 = tokenizer(n2);
    qsort(arr1, MAX_WORDS, sizeof(char *), cmpStr);
    qsort(arr2, MAX_WORDS, sizeof(char *), cmpStr);
    int isSameStr = 0;
    for (int i = 0; i < MAX_WORDS; ++i) {
        if (strcmp(arr1[i], arr2[i]) != 0) {
            isSameStr = 1;
            break;
        }
    }
    free(n1); free(n2);
    free(arr1); free(arr2);
    return isSameStr;
}

// remove the first occurence of the name from the list
// return 1 if the name was found and removed, 0 otherwise
int rmFirst(TLIST **list, char *name) {
    TLIST *prev = NULL;
    for (TLIST *i = *list; i != NULL; i = i->next) {
        if (!compareNames(name, i->name)) {
            // remove the name from the list
            if (prev == NULL)
                *list = i->next;
            else
                prev->next = i->next;
            delItem(i);
            return 1;
        }
        prev = i;
    }
    return 0;
}

int readStudents(TLIST **registeredList, TLIST **arrivedList) {
    char *line = (char *)malloc(MAX_NAME_LENGTH);
    TLIST *registeredLast = NULL, *arrivedLast = NULL;
    int afterR = 0,
        status = 0;

    printf("Studenti:\n");
    while(scanf(" %[^\n]", line) != EOF) {
        if (line[0] != 'R' && line[0] != 'P') {
            status = 1;
            break;
        }
        if (line[0] == 'R') {
            // no registration after arrivals
            if (afterR){
                status = 1;
                break;
            }
            registeredLast = add2List(registeredList, registeredLast, line + 2);
        }
        if (line[0] == 'P') {
            afterR = 1;
            // remove the arrived student from the registered list
            if (!rmFirst(registeredList, line + 2))
                // arrivals without registration
                arrivedLast = add2List(arrivedList, arrivedLast, line + 2);
        }
    }
    free(line);
    return status;
}

void printList(TLIST *list) {
    for (TLIST *i = list; i != NULL; i = i->next)
        printf("* %s\n", i->name);
}

void printAnswer(TLIST *registeredList, TLIST *arrivedList, int status) {
    if (status == 0) {
        printf("\n\nNepritomni:\n");
        printList(registeredList);
        printf("Bez registrace:\n");
        printList(arrivedList);
    } else {
        printf("Nespravny vstup\n");
    }
}

int main () {
    TLIST *registeredList = NULL,
          *arrivedList = NULL;
    int status = readStudents(&registeredList, &arrivedList);
    printAnswer(registeredList, arrivedList, status);  
    delList(registeredList); 
    delList(arrivedList);
    return 0;
}