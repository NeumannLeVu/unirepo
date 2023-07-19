#ifndef __PROGTEST__
#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include <openssl/evp.h>
#include <openssl/rand.h>

#endif /* __PROGTEST__ */

#define TEXT_LENGHT 5

void newText(unsigned char *text) {
    for (int i = 0; i < TEXT_LENGHT; ++i) {if (++text[i] != 0) {break;}}
}

int hashCheck(int bits, unsigned char *hashText) {
    int byteShift = bits, notZero;
    unsigned char hashBlock;
    for (int i = 0; i < (int) sizeof(hashText) && byteShift > 0; ++i) {
        hashBlock = hashText[i];
        for (int j = 0; j < byteShift && j < 8; ++j) {
            notZero = hashBlock >> (7-j);
            if (notZero) {return 0;}
        }
        byteShift -= 8;
    }
    return 1;
}

int findHashEx (int bits, char **message, char **hash, const char *hashFunction) {
    // stolen from course pages: https://courses.fit.cvut.cz/BI-KAB/tutorials/05.html
    EVP_MD_CTX * ctx;
    const EVP_MD * type;
    unsigned char hashText[EVP_MAX_MD_SIZE], text[TEXT_LENGHT] = {0};
    unsigned int hashLength;

    OpenSSL_add_all_digests();

    if (bits < 0) {return 0;}
    type = EVP_get_digestbyname(hashFunction);
    if (!type) {return 0;}

    RAND_bytes(text, TEXT_LENGHT);
    ctx = EVP_MD_CTX_new();
    if (ctx == NULL) {return 0;}
    while (1) {
        if (!EVP_DigestInit_ex(ctx, type, NULL)) {EVP_MD_CTX_free(ctx); return 0;}
        if (!EVP_DigestUpdate(ctx, text, TEXT_LENGHT)) {EVP_MD_CTX_free(ctx); return 0;}
        if (!EVP_DigestFinal_ex(ctx, hashText, &hashLength)) {EVP_MD_CTX_free(ctx); return 0;}
        if (bits > (int) hashLength * 8) {EVP_MD_CTX_free(ctx); return 0;}
        if (hashCheck(bits, hashText)) {EVP_MD_CTX_free(ctx); break;}
        newText(text);
    }
//    setMessageAndHash(message, text, hash, hashText, hashLength);

    *message = (char*) malloc((TEXT_LENGHT*2+1)*sizeof(char));
    unsigned int i = 0;
    for (; i < TEXT_LENGHT; ++i) { sprintf(&((*message)[2*i]), "%02x", text[i]); }
    (*message)[2*i] = '\0';

    printf("message: %s\n", *message);

    i = 0;
    *hash = (char*) malloc((hashLength*2+1)*sizeof(char));
    for (; i < hashLength; ++i) { sprintf(&((*hash)[2*i]), "%02x", hashText[i]); }
    (*hash)[2*i] = '\0';

    printf("hash: %s\n", *hash);

    return 1;
}

int findHash (int bits, char **message, char **hash) {
    return findHashEx(bits, message, hash, "sha512");
}

#ifndef __PROGTEST__

int checkHash(int bits, char * hexString) {
    // DIY
    return 1;
}

int main (void) {
    char * message, * hash;
    // assert(findHash(0, &message, &hash) == 1);
    // assert(message && hash && checkHash(0, hash));
    // free(message);
    // free(hash);
    // assert(findHash(1, &message, &hash) == 1);
    // assert(message && hash && checkHash(1, hash));
    // free(message);
    // free(hash);
    // assert(findHash(2, &message, &hash) == 1);
    // assert(message && hash && checkHash(2, hash));
    // free(message);
    // free(hash);
    // assert(findHash(3, &message, &hash) == 1);
    assert(findHash(20, &message, &hash) == 1);
    // assert(message && hash && checkHash(3, hash));
    free(message);
    free(hash);
    assert(findHash(-1, &message, &hash) == 0);
    return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */

