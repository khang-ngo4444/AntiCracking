#ifndef LICENSE_CHECKER_H
#define LICENSE_CHECKER_H

#include <string>
using namespace std;
class LicenseChecker {
public:
    static bool Validate(const string& key);

    static const char* GetCorrectKey();
    
private:
    static const char* SECRET_KEY;
};

#endif 