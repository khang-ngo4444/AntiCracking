#include "StringCrypto.h"

string StringCrypto::Decrypt(const unsigned char* encrypted, int length, unsigned char key) {
    string result;
    result.reserve(length);
    
    for (int i = 0; i < length; i++) {
        result += (char)(encrypted[i] ^ key);
    }
    
    return result;
}

bool StringCrypto::VerifyEncryptedKey(const unsigned char* encrypted, int length, 
                                       unsigned char xorKey, const char* expected) {
    string decrypted = Decrypt(encrypted, length, xorKey);
    return (decrypted == expected);
}