@echo off
echo ================================================
echo Building Super Calculator (Protected Version)
echo ================================================
echo.

REM Clean previous build
if exist Calculator.exe del Calculator.exe
if exist bin rmdir /s /q bin
mkdir bin

echo [1/6] Compiling StringCrypto...
g++ -c src/StringCrypto.cpp -o bin/StringCrypto.o -Isrc -std=c++11
if errorlevel 1 goto error

echo [2/6] Compiling AntiCrack...
g++ -c src/AntiCrack.cpp -o bin/AntiCrack.o -Isrc -std=c++11
if errorlevel 1 goto error

echo [3/6] Compiling LicenseValidator...
g++ -c src/LicenseValidator.cpp -o bin/LicenseValidator.o -Isrc -std=c++11
if errorlevel 1 goto error

echo [4/6] Compiling CalculatorUI...
g++ -c ui/CalculatorUI.cpp -o bin/CalculatorUI.o -Isrc -std=c++11
if errorlevel 1 goto error

echo [5/6] Compiling main...
g++ -c main.cpp -o bin/main.o -Isrc -std=c++11
if errorlevel 1 goto error

echo [6/6] Linking...
g++ bin/main.o bin/AntiCrack.o bin/LicenseValidator.o bin/StringCrypto.o bin/CalculatorUI.o ^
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
echo Test with license key: PREMIUM-CALC-2025
echo.
pause
exit /b 0

:error
echo.
echo ================================================
echo BUILD FAILED!
echo ================================================
pause
exit /b 1