#include "LicenseValidator.h"
#include "StringCrypto.h"

bool LicenseValidator::Validate(const string& key) {
    // All 3 levels must pass
    if (!ValidateLength(key)) return false;
    if (!ValidateCharacters(key)) return false;
    if (!ValidateChecksum(key)) return false;
    
    return true;
}

bool LicenseValidator::ValidateLength(const string& key) {
    return (key.length() == EXPECTED_LENGTH);
}

bool LicenseValidator::ValidateCharacters(const string& key) {
    if (key.length() != LICENSE_KEY_LENGTH) return false;
    
    for (int i = 0; i < LICENSE_KEY_LENGTH; i++) {
        char decrypted = ENCRYPTED_LICENSE_KEY[i] ^ XOR_KEY;
        if (key[i] != decrypted) {
            return false;
        }
    }
    
    return true;
}

bool LicenseValidator::ValidateChecksum(const string& key) {
    int sum = 0;
    for (char c : key) {
        sum += (unsigned char)c;
    }
    
    return (sum == EXPECTED_CHECKSUM);
}