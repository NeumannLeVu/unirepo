#ifndef __PROGTEST__
#include <cstdlib>
#include <cstdio>
#include <cctype>
#include <climits>
#include <cstdint>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <memory>
#include <vector>
#include <fstream>
#include <cassert>
#include <cstring>

#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/pem.h>

using namespace std;

#endif /* __PROGTEST__ */

#define buffer_size_in 1024
#define buffer_size_out 1056 // 1024+32

bool seal( const char * inFile, const char * outFile, const char * publicKeyFile, const char * symmetricCipher)
{
    //waiting for code...
    if (inFile == nullptr || outFile == nullptr) {
        return false;
    }

    // get public key
    FILE *fKey = fopen(publicKeyFile, "rb");
    if (!fKey) {
        return false;
    }
    EVP_PKEY *publicKey = PEM_read_PUBKEY(fKey, NULL, NULL, NULL);
    fclose(fKey);
    if (!publicKey) {
        return false;
    }
    
    const EVP_CIPHER * cipher;
    OpenSSL_add_all_ciphers();
    cipher = EVP_get_cipherbyname(symmetricCipher);
    if (!cipher) {
        EVP_PKEY_free(publicKey); return false;
    }

	// declare cipher struct
    EVP_CIPHER_CTX * ctx;
    ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        EVP_PKEY_free(publicKey); return false;
    }

    int keyLenght;
    unsigned char *eKey = (unsigned char *) malloc(EVP_PKEY_size(publicKey) * sizeof(unsigned char));
    unsigned char IV[EVP_MAX_IV_LENGTH];

    if (!EVP_SealInit(ctx, cipher, &eKey, &keyLenght, IV, &publicKey, 1)) {
        EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); return false;
    }

    ifstream is(inFile, ios::in | ios::binary);
	if (!is) {
        EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); return false;
    }
	ofstream os(outFile, ios::out | ios::binary);
	if (!os) {
        EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); return false;
    }

    int nid = EVP_CIPHER_nid(cipher);
    if (!os.write(reinterpret_cast<const char*>(&nid), 4)) {
        EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
    }
    printf("seal nid: %d\n", nid);

    if (!os.write(reinterpret_cast<const char*>(&keyLenght), 4)) {
        EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
    }
    printf("seal kle: %d\n", keyLenght);

    if (!os.write(reinterpret_cast<const char*>(eKey), keyLenght)) {
        EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
    }
    printf("seal eke: %s\n", eKey);

    int ivLenght = EVP_CIPHER_iv_length(cipher);
    if (ivLenght>0) {
        if (!os.write(reinterpret_cast<const char*>(IV), ivLenght)) {
            EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
        }
        printf("seal ive: %s\n", IV);
    }

    int sizeOut = buffer_size_out;
    unsigned char bufferIN[buffer_size_in], bufferOUT[buffer_size_out];
	// encrypt/decrypt image
	while(1) {
		is.read((char*) bufferIN, buffer_size_in);
		if (!is.is_open()) {
			EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
		}
    	if (!EVP_SealUpdate(ctx, bufferOUT, &sizeOut,  bufferIN, is.gcount())) {
        	EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
		}
		if (!os.write((const char*)bufferOUT, sizeOut)) {
        	EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
		}
		if (is.eof()) break;
	}
    if (!EVP_SealFinal(ctx, bufferOUT, &sizeOut)) {
      	EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
	}
	if (!os.write((const char*)bufferOUT, sizeOut)) {
		EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
	}
    EVP_PKEY_free(publicKey); free(eKey); EVP_CIPHER_CTX_free(ctx); return true;
}


bool open( const char * inFile, const char * outFile, const char * privateKeyFile)
{
    //waiting for code...
    if (inFile == nullptr || outFile == nullptr) { 
        return false; 
    }

	ifstream is(inFile, ios::in | ios::binary);
	if (!is) { 
        return false; 
    }
	ofstream os(outFile, ios::out | ios::binary);
	if (!os) { 
        return false; 
    }

    // get private key
    FILE *fKey = fopen(privateKeyFile, "rb");
    if (!fKey) {
        remove(outFile); return false;
    }
    EVP_PKEY *privateKey = PEM_read_PrivateKey(fKey, NULL, NULL, NULL);
    fclose(fKey);
    if (!privateKey) {
        remove(outFile); return false;
    }
    

    // get nid
    int nid;
    if (!is.read(reinterpret_cast<char*>(&nid), 4)) {
        EVP_PKEY_free(privateKey); remove(outFile); return false;
    }
    printf("open nid: %d\n", nid);
    const EVP_CIPHER * cipher;
    OpenSSL_add_all_ciphers();
    cipher = EVP_get_cipherbynid(nid);
    if (!cipher) {
        EVP_PKEY_free(privateKey); remove(outFile); return false;
    }

    int keyLength;
    if (!is.read(reinterpret_cast<char*>(&keyLength), 4)) {
        EVP_PKEY_free(privateKey); remove(outFile); return false;
    }
    printf("open kle: %d\n", keyLength);

    unsigned char *eKey = (unsigned char *) malloc(keyLength * sizeof(unsigned char));
    if (!is.read((char*) eKey, keyLength)) {
        EVP_PKEY_free(privateKey); free(eKey); remove(outFile); return false;
    }
    printf("open eke: %s\n", eKey);

    int ivLenght = EVP_CIPHER_iv_length(cipher);
    unsigned char IV[EVP_MAX_IV_LENGTH] = {0};
    if (ivLenght>0) {
        if (!is.read((char *)IV, ivLenght)) {
            EVP_PKEY_free(privateKey); free(eKey); remove(outFile); return false;
        }
        printf("open ive: %s\n", IV);
    }

	// declare cipher struct
    EVP_CIPHER_CTX * ctx;
    ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        EVP_PKEY_free(privateKey); free(eKey); remove(outFile); return false;
    }

    if (!EVP_OpenInit(ctx, cipher, eKey, keyLength, IV, privateKey)) {
		EVP_PKEY_free(privateKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
	}

	int sizeOut = buffer_size_out;
    unsigned char bufferIN[buffer_size_in], bufferOUT[buffer_size_out];
	// encrypt/decrypt image
	while(1) {
		is.read((char*) bufferIN, buffer_size_in);
		if (!is.is_open()) {
			EVP_PKEY_free(privateKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
		}
    	if (!EVP_OpenUpdate(ctx, bufferOUT, &sizeOut,  bufferIN, is.gcount())) {
        	EVP_PKEY_free(privateKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
		}
		if (!os.write((const char*)bufferOUT, sizeOut)) {
        	EVP_PKEY_free(privateKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
		}
		if (is.eof()) break;
	}
    if (!EVP_OpenFinal(ctx, bufferOUT, &sizeOut)) {
      	EVP_PKEY_free(privateKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
	}
	if (!os.write((const char*)bufferOUT, sizeOut)) {
		EVP_PKEY_free(privateKey); free(eKey); EVP_CIPHER_CTX_free(ctx); remove(outFile); return false;
	}
    EVP_PKEY_free(privateKey); free(eKey); EVP_CIPHER_CTX_free(ctx); return true;
}

#ifndef __PROGTEST__

int main ( void )
{
    assert( seal("fileToEncrypt", "sealed.bin", "PublicKey.pem", "aes-128-cbc") );
    assert( open("sealed.bin", "openedFileToEncrypt", "PrivateKey.pem") );

    // assert( open("sealed_sample.bin", "opened_sample.txt", "PrivateKey.pem") );

    return 0;
}

#endif /* __PROGTEST__ */

