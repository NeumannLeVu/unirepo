#ifndef __PROGTEST__
#include <cstdlib>
#include <cstdio>
#include <cctype>
#include <climits>
#include <cstdint>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <unistd.h>
#include <string>
#include <memory>
#include <vector>
#include <fstream>
#include <cassert>
#include <cstring>

#include <openssl/evp.h>
#include <openssl/rand.h>

using namespace std;

struct crypto_config
{
	const char * m_crypto_function;
	std::unique_ptr<uint8_t[]> m_key;
	std::unique_ptr<uint8_t[]> m_IV;
	size_t m_key_len;
	size_t m_IV_len;
};

#endif /* _PROGTEST_ */

#define header_size 18
#define buffer_size_in 1024
#define buffer_size_out 1056 // 1024+32

void printASCII(unsigned char *t, const int &size) {
	printf("BUFFER IS: ");
	for (int i = 0; i < size; ++i)
		printf(" %d", t[i]);
	printf("\n");
}

void printASCII(char *t, const int &size) {
	printf("HEADER IS: ");
	for (int i = 0; i < size; ++i)
		printf(" %d", t[i]);
	printf("\n");
}

bool process_data ( const std::string & in_filename, const std::string & out_filename, crypto_config & config, int cipherMode )
{
	// load file -> check if file is ok, cannot be loaded, wrong header, invalid config, expected valid key and IV	
	ifstream is(in_filename, ios::in | ios::binary);
	if (!is) return false;
	ofstream os(out_filename, ios::out | ios::binary);
	if (!os) return false;

	char header[header_size];
	unsigned char bufferIN[buffer_size_in], bufferOUT[buffer_size_in];

	// header
	if (!is.read(header, header_size)) return false;
	if (is.gcount() != header_size) return false;
	if (!os.write(header, header_size)) return false;
	// printASCII(header, header_size);

    // https://courses.fit.cvut.cz/BI-KAB/tutorials/05.html	
	const EVP_CIPHER * cipher;
	OpenSSL_add_all_ciphers();
	cipher = EVP_get_cipherbyname(config.m_crypto_function);
    if (!cipher) return false;

	// declare cipher struct
    EVP_CIPHER_CTX * ctx;
    ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) return false;

	// check key
	const size_t keyLen = EVP_CIPHER_key_length(cipher);
	if (config.m_key == nullptr || config.m_key_len < keyLen) {
		if (!cipherMode) {
			EVP_CIPHER_CTX_free(ctx); return false;
		}
		config.m_key_len = keyLen;
		config.m_key = make_unique<uint8_t[]>(keyLen);
		RAND_bytes((unsigned char*)config.m_key.get(), keyLen);
	}
	// check IV
	const size_t IVLen = EVP_CIPHER_iv_length(cipher);
	if (IVLen != 0 && !config.m_IV && !cipherMode) {
		EVP_CIPHER_CTX_free(ctx); return false;
	}
	if (IVLen != 0 && config.m_IV_len < IVLen) {
		if (!cipherMode) {
			EVP_CIPHER_CTX_free(ctx); return false;
		}
		config.m_IV_len = IVLen;
		config.m_IV = make_unique<uint8_t[]>(IVLen);
		RAND_bytes((unsigned char*)config.m_IV.get(), IVLen);
	}

	// initialize cipher
  	if (!EVP_CipherInit_ex(ctx, cipher, NULL, config.m_key.get(), config.m_IV.get(), cipherMode)) {
		EVP_CIPHER_CTX_free(ctx); return false;
	}

	int sizeOut = buffer_size_out;
	// encrypt/decrypt image
	while(1) {
		is.read((char*) bufferIN, buffer_size_in);
		if (!is.is_open()) {
			EVP_CIPHER_CTX_free(ctx); return false;
		}
    	if (!EVP_CipherUpdate(ctx, bufferOUT, &sizeOut,  bufferIN, is.gcount())) {
        	EVP_CIPHER_CTX_free(ctx); return false;
		}
		if (!os.write((const char*)bufferOUT, sizeOut)) {
        	EVP_CIPHER_CTX_free(ctx); return false;
		}
		if (is.eof()) break;
	}
    if (!EVP_CipherFinal_ex(ctx, bufferOUT, &sizeOut)) {
      	EVP_CIPHER_CTX_free(ctx); return false;
	}
	if (!os.write((const char*)bufferOUT, sizeOut)) {
		EVP_CIPHER_CTX_free(ctx); return false;
	}
	EVP_CIPHER_CTX_free(ctx);
	return true;
}

bool encrypt_data ( const std::string & in_filename, const std::string & out_filename, crypto_config & config )
{
	return process_data ( in_filename, out_filename, config, 1 );
}

bool decrypt_data ( const std::string & in_filename, const std::string & out_filename, crypto_config & config )
{
	return process_data ( in_filename, out_filename, config, 0 );
}


#ifndef __PROGTEST__

bool compare_files ( const char * name1, const char * name2 )
{
	return true;
}

int main ( void )
{
	crypto_config config {nullptr, nullptr, nullptr, 0, 0};

	// ECB mode
	config.m_crypto_function = "AES-128-ECB";
	config.m_key = std::make_unique<uint8_t[]>(16);
	memset(config.m_key.get(), 0, 16);
	config.m_key_len = 16;

	assert( encrypt_data  ("homer-simpson.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "homer-simpson_enc_ecb.TGA") );

	assert( decrypt_data  ("homer-simpson_enc_ecb.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "homer-simpson.TGA") );

	assert( encrypt_data  ("UCM8.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "UCM8_enc_ecb.TGA") );

	assert( decrypt_data  ("UCM8_enc_ecb.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "UCM8.TGA") );

	assert( encrypt_data  ("image_1.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "ref_1_enc_ecb.TGA") );

	assert( encrypt_data  ("image_2.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "ref_2_enc_ecb.TGA") );

	assert( decrypt_data ("image_3_enc_ecb.TGA", "out_file.TGA", config)  &&
		    compare_files("out_file.TGA", "ref_3_dec_ecb.TGA") );

	assert( decrypt_data ("image_4_enc_ecb.TGA", "out_file.TGA", config)  &&
		    compare_files("out_file.TGA", "ref_4_dec_ecb.TGA") );

	// CBC mode
	config.m_crypto_function = "AES-128-CBC";
	config.m_IV = std::make_unique<uint8_t[]>(16);
	config.m_IV_len = 16;
	memset(config.m_IV.get(), 0, 16);

	assert( encrypt_data  ("UCM8.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "UCM8_enc_cbc.TGA") );

	assert( decrypt_data  ("UCM8_enc_cbc.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "UCM8.TGA") );

	assert( encrypt_data  ("homer-simpson.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "homer-simpson_enc_cbc.TGA") );

	assert( decrypt_data  ("homer-simpson_enc_cbc.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "homer-simpson.TGA") );

	assert( encrypt_data  ("image_1.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "ref_5_enc_cbc.TGA") );

	assert( encrypt_data  ("image_2.TGA", "out_file.TGA", config) &&
			compare_files ("out_file.TGA", "ref_6_enc_cbc.TGA") );

	assert( decrypt_data ("image_7_enc_cbc.TGA", "out_file.TGA", config)  &&
		    compare_files("out_file.TGA", "ref_7_dec_cbc.TGA") );

	assert( decrypt_data ("image_8_enc_cbc.TGA", "out_file.TGA", config)  &&
		    compare_files("out_file.TGA", "ref_8_dec_cbc.TGA") );

	return 0;
}

#endif /* _PROGTEST_ */

// from dave
// bool compare_files(const char name1, const char name2) {
//   ifstream inputFile1( name1, ios::in | ios::binary );
//   ifstream inputFile2( name2, ios::in | ios::binary );

//   if (!inputFile1.good() || !inputFile2.good()) return false;

//   char byte1, byte2;
//   while (true) {
//       inputFile1.get(byte1);
//       inputFile2.get(byte2);
//       if (!inputFile1.good() && inputFile2.good()) return false;
//       if (inputFile1.good() && !inputFile2.good()) return false;
//       if (inputFile1.eof() || inputFile2.eof()) break;
//     if (byte1 != byte2) return false;
//   }

//   if (!inputFile1.eof() && inputFile2.eof()) return false;
//   if (inputFile1.eof() && !inputFile2.eof()) return false;
//   return true;
// }