#include "ui/SimpleCalculatorUI.h"
#include "src/LicenseChecker.h"
#include <commctrl.h>
#include <cmath>
#include <cstdio>

#pragma comment(lib, "comctl32.lib")

HWND SimpleCalculatorUI::hMainWnd = NULL;
HWND SimpleCalculatorUI::hNum1 = NULL;
HWND SimpleCalculatorUI::hNum2 = NULL;
HWND SimpleCalculatorUI::hResult = NULL;
HWND SimpleCalculatorUI::hLicenseKey = NULL;
HWND SimpleCalculatorUI::hBtnAdd = NULL;
HWND SimpleCalculatorUI::hBtnSub = NULL;
HWND SimpleCalculatorUI::hBtnMul = NULL;
HWND SimpleCalculatorUI::hBtnDiv = NULL;
HWND SimpleCalculatorUI::hBtnPow = NULL;
HWND SimpleCalculatorUI::hBtnActivate = NULL;
bool SimpleCalculatorUI::isPremium = false;
HFONT SimpleCalculatorUI::hFontNormal = NULL;
HFONT SimpleCalculatorUI::hFontTitle = NULL;
HFONT SimpleCalculatorUI::hFontResult = NULL;

int SimpleCalculatorUI::Run(HINSTANCE hInstance, int nCmdShow) {
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(240, 240, 245));
    wc.lpszClassName = "SimpleCalcClass";
    RegisterClassEx(&wc);

    hMainWnd = CreateWindowEx(WS_EX_APPWINDOW, "SimpleCalcClass",
        "Super Calculator v1.0 - VULNERABLE VERSION",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 550,
        NULL, NULL, hInstance, NULL);

    ShowWindow(hMainWnd, nCmdShow);
    UpdateWindow(hMainWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}

void SimpleCalculatorUI::CreateFonts() {
    hFontNormal = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");
    hFontTitle = CreateFont(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");
    hFontResult = CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");
}

void SimpleCalculatorUI::CreateControls(HWND hwnd) {
    CreateFonts();

    HWND hTitle = CreateWindow("STATIC", "Super Calculator v1.0",
        WS_VISIBLE | WS_CHILD | SS_CENTER, 0, 20, 500, 40, hwnd, NULL, NULL, NULL);
    SendMessage(hTitle, WM_SETFONT, (WPARAM)hFontTitle, TRUE);

    HWND hWarning = CreateWindow("STATIC", "[VULNERABLE VERSION - FOR DEMO ONLY]",
        WS_VISIBLE | WS_CHILD | SS_CENTER, 0, 60, 500, 20, hwnd, NULL, NULL, NULL);

    CreateWindow("STATIC", "License Key:", WS_VISIBLE | WS_CHILD,
        50, 100, 120, 25, hwnd, NULL, NULL, NULL);

    hLicenseKey = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        170, 100, 200, 25, hwnd, NULL, NULL, NULL);
    SendMessage(hLicenseKey, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    hBtnActivate = CreateWindow("BUTTON", "Activate",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        380, 98, 80, 30, hwnd, (HMENU)ID_BTN_ACTIVATE, NULL, NULL);
    SendMessage(hBtnActivate, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    CreateWindow("STATIC", "Hint: Key is visible in binary with 'strings' command",
        WS_VISIBLE | WS_CHILD | SS_CENTER, 0, 135, 500, 20, hwnd, NULL, NULL, NULL);

    CreateWindow("STATIC", "----------------------------------------",
        WS_VISIBLE | WS_CHILD | SS_CENTER, 0, 160, 500, 20, hwnd, NULL, NULL, NULL);

    CreateWindow("STATIC", "Number 1:", WS_VISIBLE | WS_CHILD,
        50, 200, 100, 25, hwnd, NULL, NULL, NULL);
    hNum1 = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "0",
        WS_VISIBLE | WS_CHILD | WS_BORDER, 160, 200, 280, 30, hwnd, NULL, NULL, NULL);
    SendMessage(hNum1, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    CreateWindow("STATIC", "Number 2:", WS_VISIBLE | WS_CHILD,
        50, 250, 100, 25, hwnd, NULL, NULL, NULL);
    hNum2 = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "0",
        WS_VISIBLE | WS_CHILD | WS_BORDER, 160, 250, 280, 30, hwnd, NULL, NULL, NULL);
    SendMessage(hNum2, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    int btnY = 300;
    hBtnAdd = CreateWindow("BUTTON", "Add (+)", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        50, btnY, 90, 40, hwnd, (HMENU)ID_BTN_ADD, NULL, NULL);
    hBtnSub = CreateWindow("BUTTON", "Sub (-)", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        150, btnY, 90, 40, hwnd, (HMENU)ID_BTN_SUB, NULL, NULL);
    hBtnMul = CreateWindow("BUTTON", "Mul (*)", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        250, btnY, 90, 40, hwnd, (HMENU)ID_BTN_MUL, NULL, NULL);
    hBtnDiv = CreateWindow("BUTTON", "Div (/)", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        350, btnY, 90, 40, hwnd, (HMENU)ID_BTN_DIV, NULL, NULL);
    hBtnPow = CreateWindow("BUTTON", "Power (^)", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        150, btnY + 60, 190, 40, hwnd, (HMENU)ID_BTN_POW, NULL, NULL);

    CreateWindow("STATIC", "Result:", WS_VISIBLE | WS_CHILD,
        50, 420, 100, 25, hwnd, NULL, NULL, NULL);
    hResult = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_READONLY | ES_CENTER,
        160, 420, 280, 40, hwnd, NULL, NULL, NULL);
    SendMessage(hResult, WM_SETFONT, (WPARAM)hFontResult, TRUE);

    CreateWindow("STATIC", "2025 Super Calculator | No Protection Applied",
        WS_VISIBLE | WS_CHILD | SS_CENTER, 0, 480, 500, 20, hwnd, NULL, NULL, NULL);
}

void SimpleCalculatorUI::Calculate(int operation) {
    char buffer[256];
    GetWindowText(hNum1, buffer, 256);
    double num1 = atof(buffer);
    GetWindowText(hNum2, buffer, 256);
    double num2 = atof(buffer);

    double result = 0;
    bool locked = false;

    switch (operation) {
    case ID_BTN_ADD: result = num1 + num2; break;
    case ID_BTN_SUB: result = num1 - num2; break;
    case ID_BTN_MUL:
        if (isPremium) {
            result = num1 * num2;
        } else {
            locked = true;
            SetWindowText(hResult, "LOCKED");
            MessageBox(hMainWnd, "Multiplication is PREMIUM only!", "Locked", MB_ICONWARNING);
        }
        break;
    case ID_BTN_DIV:
        if (isPremium) {
            if (num2 != 0) result = num1 / num2;
            else { SetWindowText(hResult, "ERROR"); MessageBox(hMainWnd, "Divide by zero!", "Error", MB_ICONERROR); return; }
        } else {
            locked = true;
            SetWindowText(hResult, "LOCKED");
            MessageBox(hMainWnd, "Division is PREMIUM only!", "Locked", MB_ICONWARNING);
        }
        break;
    case ID_BTN_POW:
        if (isPremium) {
            result = pow(num1, num2);
        } else {
            locked = true;
            SetWindowText(hResult, "LOCKED");
            MessageBox(hMainWnd, "Power is PREMIUM only!", "Locked", MB_ICONWARNING);
        }
        break;
    }

    if (!locked) {
        sprintf(buffer, "%.4f", result);
        SetWindowText(hResult, buffer);
    }
}

void SimpleCalculatorUI::HandleActivation() {
    char buffer[256];
    GetWindowText(hLicenseKey, buffer, 256);
    string key(buffer);

    if (key.empty()) {
        MessageBox(hMainWnd, "Please enter a key!", "Error", MB_ICONERROR);
        return;
    }

    if (LicenseChecker::Validate(key)) {
        isPremium = true;
        MessageBox(hMainWnd, "License Activated Successfully!", "Success", MB_ICONINFORMATION);
        EnableWindow(hBtnActivate, FALSE);
    } else {
        MessageBox(hMainWnd, "Invalid License Key!\n\nHint: Try hex editor or debugger!", "Failed", MB_ICONWARNING);
    }
}

LRESULT CALLBACK SimpleCalculatorUI::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: CreateControls(hwnd); break;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_BTN_ADD: case ID_BTN_SUB: case ID_BTN_MUL: case ID_BTN_DIV: case ID_BTN_POW:
            Calculate(LOWORD(wParam)); break;
        case ID_BTN_ACTIVATE: HandleActivation(); break;
        }
        break;
    case WM_CLOSE: DestroyWindow(hwnd); break;
    case WM_DESTROY: PostQuitMessage(0); break;
    default: return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}