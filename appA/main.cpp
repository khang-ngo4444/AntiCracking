#include <windows.h>
#include "ui/CalculatorUI.h"
#include "src/AntiCrack.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   LPSTR lpCmdLine, int nCmdShow)
{
    if (AntiCrack::IsDebuggerAttached()) {
        ExitProcess(1);
    }
    
    AntiCrack::Initialize();
    
    return CalculatorUI::Run(hInstance, nCmdShow);
}