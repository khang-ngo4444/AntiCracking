#ifndef LICENSE_VALIDATOR_H
#define LICENSE_VALIDATOR_H

#include <string>
using namespace std;

class LicenseValidator {
public:
    static bool Validate(const string& key);

    static bool ValidateLength(const string& key);

    static bool ValidateCharacters(const string& key);

    static bool ValidateChecksum(const string& key);

private:
    static const int EXPECTED_LENGTH = 17;
    static const int EXPECTED_CHECKSUM = 1109; 
};

#endif
