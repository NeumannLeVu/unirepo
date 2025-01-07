#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct TItem
{
    struct TItem *m_Next;
    char m_Digit;
} TITEM;

bool validace(TITEM *a)
{
    bool isZero = false;
    if (a == NULL) return false;
    for (TITEM *i = a; i != NULL; i = i->m_Next)
    {
        isZero = i->m_Digit == '0' ? true : false;
        if (i->m_Digit < '0' || i->m_Digit > '9')
            return false;
    }
    // check excesive zeros
    return (a->m_Next && isZero) ? false : true;
}

int toNum(char c)
{
    return c - '0';
}

TITEM *createItem(char digit, TITEM *next)
{
    TITEM *tmp = (TITEM *)malloc(sizeof(*tmp));
    tmp->m_Digit = digit;
    tmp->m_Next = next;
    return tmp;
}

void deleteList(TITEM *result)
{
    // recursively delete the list
    if (result->m_Next)
        deleteList(result->m_Next);
    free(result);
}

TITEM *addition(TITEM *a, TITEM *b)
{
    int fnum = toNum(a->m_Digit) + toNum(b->m_Digit),
        carry = fnum > 9 ? 1 : 0;
    TITEM *cur = createItem((fnum % 10) + '0', NULL),
          *res = cur;
    // this is how you go through the list
    // you used a[i] and b[j] which is not correct (you are not using arrays)
    for (TITEM *i = a->m_Next, *j = b->m_Next; i || j; )
    {
        int alfa = i ? toNum(i->m_Digit) : 0,
            beta = j ? toNum(j->m_Digit) : 0,
            num = alfa + beta + carry;
        // add the new item to the list
        cur->m_Next = createItem((num % 10) + '0', NULL);
        cur = cur->m_Next;
        carry = num > 9 ? 1 : 0;
        i = i ? i->m_Next : NULL;
        j = j ? j->m_Next : NULL;
    }
    if (carry) cur->m_Next = createItem('1', NULL);
    return res;
}

TITEM *addList(TITEM *a, TITEM *b)
{
    if (!(validace(a) && validace(b)))
        return NULL;
    return addition(a, b);
}

int main(int argc, char *argv[])
{
    TITEM *a, *b, *res;

    a = createItem('x', NULL);
    b = createItem('3', NULL);
    res = addList(a, b);
    assert(res == NULL);
    deleteList(a);
    deleteList(b);

    a = createItem('5',
                   createItem('0',
                              createItem('0', NULL)));
    b = createItem('3', NULL);
    res = addList(a, b);
    assert(res == NULL);
    deleteList(a);
    deleteList(b);

    a = createItem('3',
                   createItem('4',
                              createItem('5', NULL)));
    b = createItem('0', NULL);
    res = addList(a, b);
    assert(res->m_Digit == '3');
    assert(res->m_Next->m_Digit == '4');
    assert(res->m_Next->m_Next->m_Digit == '5');
    assert(res->m_Next->m_Next->m_Next == NULL);
    deleteList(res);
    deleteList(a);
    deleteList(b);

    a = createItem('3',
                createItem('4',
                            createItem('5', NULL)));
    b = createItem('0',
                createItem('0', NULL));
    res = addList(a, b);
    assert(res == NULL);
    deleteList(a);
    deleteList(b);

    a = createItem('3',
                   createItem('4',
                              createItem('5', NULL)));
    b = createItem('8',
                   createItem('1', NULL));
    res = addList(a, b);
    assert(res->m_Digit == '1');
    assert(res->m_Next->m_Digit == '6');
    assert(res->m_Next->m_Next->m_Digit == '5');
    assert(res->m_Next->m_Next->m_Next == NULL);
    deleteList(res);
    deleteList(a);
    deleteList(b);

    a = createItem('3',
                   createItem('4',
                              createItem('9', NULL)));
    b = createItem('8',
                   createItem('8', NULL));
    res = addList(a, b);
    assert(res->m_Digit == '1');
    assert(res->m_Next->m_Digit == '3');
    assert(res->m_Next->m_Next->m_Digit == '0');
    assert(res->m_Next->m_Next->m_Next->m_Digit == '1');
    assert(res->m_Next->m_Next->m_Next->m_Next == NULL);
    deleteList(res);
    deleteList(a);
    deleteList(b);
    return 0;
}