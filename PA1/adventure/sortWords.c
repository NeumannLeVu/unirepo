#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// prevzato ze stackoverflow: https://stackoverflow.com/questions/44982737/sort-word-in-alphabet-order-in-c

typedef struct {
    char words[100];
} TWord;

void sort_words(TWord words[], int count)
{
    TWord x;
    for (int i = 0; i<count; i++)
    {
        for (int j = i + 1; j<count; j++)
        {
            if (strcmp((words)[i].words, (words)[j].words) < 0)
            {
                x = words[j];
                words[j] = words[i];
                words[i] = x;
            }
        }

    }
}

#ifndef RunTests
int main()
{
    TWord words[] = { "cherry", "orange", "apple", "oyester", "orang"};
    sort_words(words,5);
    for (int i = 0; i < 4; i++)
        printf("%s ", words[i].words);
    printf ("\n");
    return 0;
}
#endif