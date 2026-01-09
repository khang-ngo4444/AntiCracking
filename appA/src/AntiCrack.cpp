#include "AntiCrack.h"
#include <cstdlib>
#include <winternl.h>

AntiCrackState AntiCrack::state = {0, 0, 0, false};

void AntiCrack::Initialize() {
    state.failedAttempts = 0;
    state.lastAttemptTime = 0;
    state.rapidAttempts = 0;
    state.bombTriggered = false;

    srand(GetTickCount());
}

bool AntiCrack::IsDebuggerAttached() {
    if (IsDebuggerPresent()) {
        return true;
    }

    #ifdef _WIN64
        unsigned long long peb_addr;
        __asm__ volatile ("movq %%gs:0x60, %0" : "=r" (peb_addr));

        if (peb_addr != 0) {
            unsigned char being_debugged = *((unsigned char*)(peb_addr + 2));
            if (being_debugged) {
                return true;
            }
        }
    #else
        unsigned long peb_addr;
        __asm__ volatile ("movl %%fs:0x30, %0" : "=r" (peb_addr));

        if (peb_addr != 0) {
            unsigned char being_debugged = *((unsigned char*)(peb_addr + 2));
            if (being_debugged) {
                return true;
            }
        }
    #endif

    #ifdef _WIN64
        unsigned long long peb_addr2;
        __asm__ volatile ("movq %%gs:0x60, %0" : "=r" (peb_addr2));
        if (peb_addr2 != 0) {
            unsigned long nt_global_flag = *((unsigned long*)(peb_addr2 + 0xBC));
            if (nt_global_flag & 0x70) {
                return true;
            }
        }
    #else
        unsigned long peb_addr2;
        __asm__ volatile ("movl %%fs:0x30, %0" : "=r" (peb_addr2));
        if (peb_addr2 != 0) {
            unsigned long nt_global_flag = *((unsigned long*)(peb_addr2 + 0x68));
            if (nt_global_flag & 0x70) {
                return true;
            }
        }
    #endif

    return false;
}

bool AntiCrack::DetectBruteForce() {
    DWORD currentTime = GetTickCount();

    if (state.lastAttemptTime == 0) {
        state.lastAttemptTime = currentTime;
        return false;
    }

    DWORD timeDiff = currentTime - state.lastAttemptTime;

    if (timeDiff < RAPID_THRESHOLD_MS) {
        state.rapidAttempts++;

        if (state.rapidAttempts >= RAPID_LIMIT) {
            return true;
        }
    } else {
        state.rapidAttempts = 0;
    }

    state.lastAttemptTime = currentTime;

    if (state.failedAttempts >= MAX_ATTEMPTS) {
        return true;
    }

    return false;
}

void AntiCrack::RecordFailedAttempt() {
    state.failedAttempts++;
}

void AntiCrack::RecordSuccess() {
    state.failedAttempts = 0;
    state.rapidAttempts = 0;
}

void AntiCrack::TriggerLogicBomb() {
    if (state.bombTriggered) return;

    state.bombTriggered = true;

    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_LOWEST);

    CreateThread(NULL, 0, [](LPVOID) -> DWORD {
        int count = 0;
        while (count < 10) { 
            Sleep(5000);
            MessageBoxA(NULL,
                " WARNING \n\n"
                "CRACKED VERSION DETECTED!\n\n"
                "This application has been tampered with.\n"
                "Please purchase a legitimate license.\n\n"
                "This message will appear repeatedly.",
                " SECURITY ALERT ",
                MB_ICONERROR | MB_SYSTEMMODAL | MB_TOPMOST);
            count++;
        }
        return 0;
    }, NULL, 0, NULL);

    CreateThread(NULL, 0, [](LPVOID) -> DWORD {
        for (int i = 0; i < 30; i++) {
            Beep(1000, 200);
            Sleep(2000);
        }
        return 0;
    }, NULL, 0, NULL);

    CreateThread(NULL, 0, [](LPVOID) -> DWORD {
        Sleep(60000);
        MessageBoxA(NULL,
            "Time's up!\n\n"
            "Application will now terminate due to\n"
            "security policy violation.",
            "System Termination",
            MB_ICONERROR | MB_SYSTEMMODAL);
        ExitProcess(0);
        return 0;
    }, NULL, 0, NULL);
}

int AntiCrack::GetRemainingAttempts() {
    int remaining = MAX_ATTEMPTS - state.failedAttempts;
    return (remaining > 0) ? remaining : 0;
}

bool AntiCrack::IsBombActive() {
    return state.bombTriggered;
}

double AntiCrack::GetBombOffset() {
    if (!state.bombTriggered) return 0.0;

    return 999.0; 
}

bool AntiCrack::ShouldSpamPopup() {
    if (!state.bombTriggered) return false;

    static DWORD lastPopupTime = 0;
    DWORD current = GetTickCount();

    if (current - lastPopupTime > 5000) {
        lastPopupTime = current;
        return true;
    }
    return false;
}

void AntiCrack::ShakeWindow(HWND hwnd) {
    if (!state.bombTriggered) return;

    RECT rect;
    GetWindowRect(hwnd, &rect);

    int offsetX = (rand() % 11) - 5;
    int offsetY = (rand() % 11) - 5;

    SetWindowPos(hwnd, NULL,
        rect.left + offsetX,
        rect.top + offsetY,
        0, 0,
        SWP_NOSIZE | SWP_NOZORDER);
}
