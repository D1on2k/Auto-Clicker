/*
#include "AutoClick.h"
#include <winuser.h>

float delay {};
bool lautoclick = true;
bool isRunning  = true;

// Windows Version
#if defined(WIN32) && !defined(UNIX)

void Click()
{
    if (RegisterHotKey(NULL, 1, MOD_ALT | MOD_NOREPEAT, VK_F8))
    {
        std::cout << "Hotkey 'ALT + F8' registered, using MOD_NOREPEAT flag\n";
    }

    MSG msg = {0};
    
    while (true)
    {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_HOTKEY)
            {
                isRunning = !isRunning;
                std::cout << "isRunning Bool Changed\n";
            }
        }

        if (isRunning)
        {
            Sleep(delay);
            mouse_event(MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
        }
        
        else
        {
            Sleep(100);
        }
    }

}

void HoldClick() {
    if (RegisterHotKey(NULL, 100, MOD_ALT | MOD_NOREPEAT, VK_F9)) {
        
        std::cout << "Hotkey 'ALT + F9' registered, using MOD_NOREPEAT flag\n";
    }

    MSG msg = {0};
    
    while (true) {
        
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            
            if (msg.message == WM_HOTKEY)
            {
                lautoclick = !lautoclick;
                std::cout << "lautoclick Bool Changed\n";
            }
        }

        if (lautoclick && (GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
            Sleep(delay);
            mouse_event(MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
        }

        else {
            Sleep(10);
        }

    }
}

int main()
{   
    int select;

    std::cout << "Hello and Welcome to my Auto-Clicker\n\nPlease enter which feature you want to use?\n\n1. Auto-Click.\n2. Hold Left Click Auto-Click.\n\n";
    std::cin >> select;

    if (select == 1) {
        std::cout << "\nHow fast you want your Auto-Clicker to run (ms): ";
        std::cin  >> delay;

        std::cout << "\nPress ESC to go back to main menu.";

        Click();
    }

    else {
        std::cout << "\nHow fast do you want your HLAC to run (ms): ";
        std::cin >> delay;
        HoldClick();
    }

    return 0;
}

// Linux Version
#elif defined(UNIX) && !defined(WIN32)


#endif
*/
