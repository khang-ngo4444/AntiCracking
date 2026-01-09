#include "CalculatorUI.h"
#include "../src/AntiCrack.h"
#include "../src/LicenseValidator.h"
#include <commctrl.h>
#include <cmath>
#include <cstdio>

#pragma comment(lib, "comctl32.lib")

HWND CalculatorUI::hMainWnd = NULL;
HWND CalculatorUI::hNum1 = NULL;
HWND CalculatorUI::hNum2 = NULL;
HWND CalculatorUI::hResult = NULL;
HWND CalculatorUI::hStatus = NULL;
HWND CalculatorUI::hLicenseKey = NULL;
HWND CalculatorUI::hAttemptCount = NULL;
HWND CalculatorUI::hBtnAdd = NULL;
HWND CalculatorUI::hBtnSub = NULL;
HWND CalculatorUI::hBtnMul = NULL;
HWND CalculatorUI::hBtnDiv = NULL;
HWND CalculatorUI::hBtnPow = NULL;
HWND CalculatorUI::hBtnActivate = NULL;
bool CalculatorUI::isPremium = false;
HFONT CalculatorUI::hFontNormal = NULL;
HFONT CalculatorUI::hFontTitle = NULL;
HFONT CalculatorUI::hFontResult = NULL;

int CalculatorUI::Run(HINSTANCE hInstance, int nCmdShow) {
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(240, 240, 245));
    wc.lpszClassName = "CalculatorClass";
    RegisterClassEx(&wc);

    hMainWnd = CreateWindowEx(
        WS_EX_APPWINDOW,
        "CalculatorClass",
        "Super Calculator v2.0 - Premium Edition",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 620,
        NULL, NULL, hInstance, NULL
    );

    ShowWindow(hMainWnd, nCmdShow);
    UpdateWindow(hMainWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}

void CalculatorUI::CreateFonts() {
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

void CalculatorUI::CreateControls(HWND hwnd) {
    CreateFonts();

    HWND hTitle = CreateWindow("STATIC", "Super Calculator",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        0, 20, 500, 40, hwnd, NULL, NULL, NULL);
    SendMessage(hTitle, WM_SETFONT, (WPARAM)hFontTitle, TRUE);

    hStatus = CreateWindow("STATIC", "STATUS: FREE VERSION (Trial Mode)",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        50, 70, 400, 25, hwnd, NULL, NULL, NULL);
    SendMessage(hStatus, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    CreateWindow("STATIC", "License Key:",
        WS_VISIBLE | WS_CHILD,
        50, 110, 120, 25, hwnd, NULL, NULL, NULL);

    hLicenseKey = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        170, 110, 200, 25, hwnd, NULL, NULL, NULL);
    SendMessage(hLicenseKey, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    hBtnActivate = CreateWindow("BUTTON", "Activate",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        380, 108, 80, 30, hwnd, (HMENU)ID_BTN_ACTIVATE, NULL, NULL);
    SendMessage(hBtnActivate, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    hAttemptCount = CreateWindow("STATIC", "Attempts remaining: 5",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        50, 145, 400, 20, hwnd, NULL, NULL, NULL);

    CreateWindow("STATIC", "----------------------------------------",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        0, 170, 500, 20, hwnd, NULL, NULL, NULL);

    CreateWindow("STATIC", "Number 1:",
        WS_VISIBLE | WS_CHILD,
        50, 210, 100, 25, hwnd, NULL, NULL, NULL);

    hNum1 = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "0",
        WS_VISIBLE | WS_CHILD | WS_BORDER,
        160, 210, 280, 30, hwnd, NULL, NULL, NULL);
    SendMessage(hNum1, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    CreateWindow("STATIC", "Number 2:",
        WS_VISIBLE | WS_CHILD,
        50, 260, 100, 25, hwnd, NULL, NULL, NULL);

    hNum2 = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "0",
        WS_VISIBLE | WS_CHILD | WS_BORDER,
        160, 260, 280, 30, hwnd, NULL, NULL, NULL);
    SendMessage(hNum2, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    int btnY = 310;
    hBtnAdd = CreateWindow("BUTTON", "Add (+)",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        50, btnY, 90, 40, hwnd, (HMENU)ID_BTN_ADD, NULL, NULL);
    SendMessage(hBtnAdd, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    hBtnSub = CreateWindow("BUTTON", "Sub (-)",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        150, btnY, 90, 40, hwnd, (HMENU)ID_BTN_SUB, NULL, NULL);
    SendMessage(hBtnSub, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    hBtnMul = CreateWindow("BUTTON", "Mul (*)",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        250, btnY, 90, 40, hwnd, (HMENU)ID_BTN_MUL, NULL, NULL);
    SendMessage(hBtnMul, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    hBtnDiv = CreateWindow("BUTTON", "Div (/)",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        350, btnY, 90, 40, hwnd, (HMENU)ID_BTN_DIV, NULL, NULL);
    SendMessage(hBtnDiv, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    hBtnPow = CreateWindow("BUTTON", "Power (^)",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        150, btnY + 60, 190, 40, hwnd, (HMENU)ID_BTN_POW, NULL, NULL);
    SendMessage(hBtnPow, WM_SETFONT, (WPARAM)hFontNormal, TRUE);

    CreateWindow("STATIC", "Result:",
        WS_VISIBLE | WS_CHILD,
        50, 430, 100, 25, hwnd, NULL, NULL, NULL);

    hResult = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_READONLY | ES_CENTER,
        160, 430, 280, 40, hwnd, NULL, NULL, NULL);
    SendMessage(hResult, WM_SETFONT, (WPARAM)hFontResult, TRUE);

    CreateWindow("STATIC", "2025 Super Calculator | Malware Security Project",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        0, 540, 500, 20, hwnd, NULL, NULL, NULL);
}

void CalculatorUI::Calculate(int operation) {
    char buffer[256];
    GetWindowText(hNum1, buffer, 256);
    double num1 = atof(buffer);

    GetWindowText(hNum2, buffer, 256);
    double num2 = atof(buffer);

    double result = 0;
    bool locked = false;

    if (AntiCrack::IsBombActive()) {
        result = AntiCrack::GetBombOffset(); 
        Sleep(rand() % 3000);
        sprintf(buffer, "%.0f", result);
        SetWindowText(hResult, buffer);
        return;
    }

    switch (operation) {
    case ID_BTN_ADD:
        result = num1 + num2;
        break;

    case ID_BTN_SUB:
        result = num1 - num2;
        break;

    case ID_BTN_MUL:
        if (isPremium) {
            result = num1 * num2;
        } else {
            locked = true;
            SetWindowText(hResult, "LOCKED");
            MessageBox(hMainWnd,
                "Multiplication is a PREMIUM feature!\n\nPlease purchase a license key.",
                "Feature Locked", MB_ICONWARNING | MB_OK);
        }
        break;

    case ID_BTN_DIV:
        if (isPremium) {
            if (num2 != 0) {
                result = num1 / num2;
            } else {
                SetWindowText(hResult, "ERROR");
                MessageBox(hMainWnd, "Cannot divide by zero!", "Error", MB_ICONERROR);
                return;
            }
        } else {
            locked = true;
            SetWindowText(hResult, "LOCKED");
            MessageBox(hMainWnd,
                "Division is a PREMIUM feature!\n\nPlease purchase a license key.",
                "Feature Locked", MB_ICONWARNING | MB_OK);
        }
        break;

    case ID_BTN_POW:
        if (isPremium) {
            result = pow(num1, num2);
        } else {
            locked = true;
            SetWindowText(hResult, "LOCKED");
            MessageBox(hMainWnd,
                "Power function is a PREMIUM feature!\n\nPlease purchase a license key.",
                "Feature Locked", MB_ICONWARNING | MB_OK);
        }
        break;
    }

    if (!locked) {
        sprintf(buffer, "%.4f", result);
        SetWindowText(hResult, buffer);
    }
}

void CalculatorUI::HandleActivation() {
    char buffer[256];
    GetWindowText(hLicenseKey, buffer, 256);
    string key(buffer);

    if (key.empty()) {
        MessageBox(hMainWnd, "Please enter a license key!", "Error", MB_ICONERROR);
        return;
    }

    if (AntiCrack::DetectBruteForce()) {
        MessageBox(hMainWnd,
            "⚠️ TOO MANY RAPID ATTEMPTS DETECTED! ⚠️\n\n"
            "Automated attack tool detected!\n"
            "Your activity has been logged.\n\n"
            "🚨 SECURITY MEASURES ACTIVATED 🚨",
            "🚨 SECURITY ALERT 🚨", MB_ICONERROR | MB_SYSTEMMODAL);

        AntiCrack::TriggerLogicBomb();
        EnableWindow(hBtnActivate, FALSE);
        UpdateStatus("🚨 BOMB TRIGGERED - BRUTE-FORCE DETECTED 🚨");
        return;
    }

    if (LicenseValidator::Validate(key)) {
        isPremium = true;
        AntiCrack::RecordSuccess();
        UpdateStatus("STATUS: PREMIUM ACTIVATED");
        MessageBox(hMainWnd,
            "License Activated Successfully!\n\n"
            "All features unlocked. Thank you!",
            "Success", MB_ICONINFORMATION);
        EnableWindow(hBtnActivate, FALSE);
        SetWindowText(hAttemptCount, "Activation Successful!");
    } else {
        AntiCrack::RecordFailedAttempt();
        int remaining = AntiCrack::GetRemainingAttempts();
        UpdateAttemptCounter(remaining);

        if (remaining > 0) {
            sprintf(buffer,
                "❌ Invalid License Key!\n\n"
                "Please check and try again.\n\n"
                "Attempts remaining: %d",
                remaining);
            MessageBox(hMainWnd, buffer, "Activation Failed", MB_ICONWARNING);
        } else {
            AntiCrack::TriggerLogicBomb();

            MessageBox(hMainWnd,
                "MAXIMUM ATTEMPTS EXCEEDED!\n\n"
                "You have exceeded the maximum number\n"
                "of activation attempts.\n\n"
                "SECURITY MEASURES ACTIVATED\n\n"
                "Application behavior will be unstable.\n"
                "Please contact support for assistance.",
                " SECURITY ALERT ",
                MB_ICONERROR | MB_SYSTEMMODAL);

            EnableWindow(hBtnActivate, FALSE);
            UpdateStatus(" BOMB TRIGGERED - MAX ATTEMPTS ");
        }
    }
}

void CalculatorUI::UpdateStatus(const char* message) {
    SetWindowText(hStatus, message);
}

void CalculatorUI::UpdateAttemptCounter(int remaining) {
    char buffer[64];
    sprintf(buffer, "Attempts remaining: %d", remaining);
    SetWindowText(hAttemptCount, buffer);
}

LRESULT CALLBACK CalculatorUI::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static bool flashRed = false;

    switch (msg) {
    case WM_CREATE:
        CreateControls(hwnd);
        SetTimer(hwnd, 1, 500, NULL);
        break;

    case WM_TIMER:
        if (AntiCrack::IsBombActive()) {
            AntiCrack::ShakeWindow(hwnd);

            flashRed = !flashRed;
            if (flashRed) {
                UpdateStatus(" BOMB ACTIVE");
            } else {
                UpdateStatus("SYSTEM UNSTABLE");
            }
        }
        break;

    case WM_MOUSEMOVE:
        if (AntiCrack::IsBombActive()) {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hwnd, &pt);

            RECT btnRect;
            GetWindowRect(hBtnActivate, &btnRect);
            ScreenToClient(hwnd, (LPPOINT)&btnRect.left);
            ScreenToClient(hwnd, (LPPOINT)&btnRect.right);

            if (pt.x > btnRect.left - 50 && pt.x < btnRect.right + 50 &&
                pt.y > btnRect.top - 50 && pt.y < btnRect.bottom + 50) {
                int newX = 50 + (rand() % 350);
                int newY = 100 + (rand() % 400);
                SetWindowPos(hBtnActivate, NULL, newX, newY, 0, 0,
                    SWP_NOSIZE | SWP_NOZORDER);
            }
        }
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_BTN_ADD:
        case ID_BTN_SUB:
        case ID_BTN_MUL:
        case ID_BTN_DIV:
        case ID_BTN_POW:
            Calculate(LOWORD(wParam));
            break;

        case ID_BTN_ACTIVATE:
            HandleActivation();
            break;
        }
        break;

    case WM_CLOSE:
        DestroyWindow(hwnd);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}
