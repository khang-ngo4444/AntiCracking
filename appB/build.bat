@echo off
echo ================================================
echo Building VULNERABLE Version (Modular)
echo ================================================
echo.

REM Clean previous build
if exist Calculator.exe del Calculator.exe
if exist bin rmdir /s /q bin
mkdir bin

echo [1/4] Compiling LicenseChecker (Vulnerable)...
g++ -c src/LicenseChecker.cpp -o bin/LicenseChecker.o -I. -std=c++11
if errorlevel 1 goto error

echo [2/4] Compiling SimpleCalculatorUI...
g++ -c ui/SimpleCalculatorUI.cpp -o bin/SimpleCalculatorUI.o -I. -std=c++11
if errorlevel 1 goto error

echo [3/4] Compiling main...
g++ -c main.cpp -o bin/main.o -I. -std=c++11
if errorlevel 1 goto error

echo [4/4] Linking all modules...
g++ bin/main.o bin/LicenseChecker.o bin/SimpleCalculatorUI.o ^
    -o Calculator.exe ^
    -mwindows ^
    -lcomctl32 ^
    -static-libgcc ^
    -static-libstdc++ ^
    -std=c++11
if errorlevel 1 goto error

echo.
echo ================================================
echo Build Complete!
echo ================================================
echo Output: Calculator.exe
echo.
echo VULNERABILITIES IN THIS VERSION:
echo   [X] Key stored as plaintext: "PREMIUM-CALC-2025"
echo   [X] No string obfuscation
echo   [X] Single-level license check
echo   [X] No debugger detection
echo   [X] No anti-crack measures
echo   [X] No brute-force protection
echo   [X] No logic bomb
echo   [X] isPremium flag easy to modify
echo.
echo CRACK METHODS:
echo   1. Strings/hex editor: Find "PREMIUM-CALC-2025"
echo   2. x64dbg: Breakpoint at LicenseChecker::Validate
echo   3. Patch: Change JZ to JMP after comparison
echo   4. Memory: Set isPremium = true in debugger
echo.
echo Use for DEMONSTRATION purposes only!
echo.
pause
exit /b 0

:error
echo.
echo ================================================
echo BUILD FAILED!
echo Check the error messages above.
echo ================================================
pause
exit /b 1