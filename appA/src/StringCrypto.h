#ifndef STRING_CRYPTO_H
#define STRING_CRYPTO_H

#include <string>
using namespace std;

class StringCrypto {
public:
    static string Decrypt(const unsigned char* encrypted, int length, unsigned char key);

    static bool VerifyEncryptedKey(const unsigned char* encrypted, int length,
                                    unsigned char xorKey, const char* expected);
};

const unsigned char ENCRYPTED_LICENSE_KEY[] = {
    0x0A, 0x08, 0x1F, 0x17, 0x13, 0x0F, 0x17, 0x77, 
    0x19, 0x1B, 0x16, 0x19, 0x77, 0x68, 0x6A, 0x68,  
    0x6F                                              
};
const int LICENSE_KEY_LENGTH = 17;
const unsigned char XOR_KEY = 0x5A;

#endif 
