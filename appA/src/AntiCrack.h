#ifndef ANTICRACK_H
#define ANTICRACK_H

#include <windows.h>

struct AntiCrackState {
    int failedAttempts;
    DWORD lastAttemptTime;
    int rapidAttempts;
    bool bombTriggered;
};

class AntiCrack {
private:
    static AntiCrackState state;

public:
    static void Initialize();
    static bool IsDebuggerAttached();
    static bool DetectBruteForce();
    static void RecordFailedAttempt();
    static void RecordSuccess();
    static void TriggerLogicBomb();
    static int GetRemainingAttempts();
    static bool IsBombActive();
    static double GetBombOffset();

    static bool ShouldSpamPopup();
    static void ShakeWindow(HWND hwnd);

    static const int MAX_ATTEMPTS = 5;
    static const DWORD RAPID_THRESHOLD_MS = 500;
    static const int RAPID_LIMIT = 3;
};

#endif 
