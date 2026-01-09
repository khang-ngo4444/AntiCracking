#include <windows.h>
#include "ui/SimpleCalculatorUI.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow)
{
    
    return SimpleCalculatorUI::Run(hInstance, nCmdShow);
}