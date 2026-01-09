#ifndef CALCULATOR_UI_H
#define CALCULATOR_UI_H

#include <windows.h>

class CalculatorUI {
private:
    static HWND hMainWnd;
    static HWND hNum1, hNum2, hResult;
    static HWND hStatus, hLicenseKey, hAttemptCount;
    static HWND hBtnAdd, hBtnSub, hBtnMul, hBtnDiv, hBtnPow;
    static HWND hBtnActivate;

    static bool isPremium;

    static HFONT hFontNormal;
    static HFONT hFontTitle;
    static HFONT hFontResult;

    enum ControlIDs {
        ID_BTN_ADD = 1,
        ID_BTN_SUB = 2,
        ID_BTN_MUL = 3,
        ID_BTN_DIV = 4,
        ID_BTN_POW = 5,
        ID_BTN_ACTIVATE = 1000
    };
    
public:
    static int Run(HINSTANCE hInstance, int nCmdShow);

    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    
private:
    static void CreateControls(HWND hwnd);

    static void CreateFonts();

    static void Calculate(int operation);

    static void HandleActivation();

    static void UpdateStatus(const char* message);
 
    static void UpdateAttemptCounter(int remaining);
};

#endif 