#include "src/LicenseChecker.h"
#include <cstring>

const char* LicenseChecker::SECRET_KEY = "PREMIUM-CALC-2025";

bool LicenseChecker::Validate(const string& key) {
    return (key == SECRET_KEY);
}

const char* LicenseChecker::GetCorrectKey() {
    return SECRET_KEY;
}