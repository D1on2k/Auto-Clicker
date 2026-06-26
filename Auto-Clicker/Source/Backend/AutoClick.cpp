#include "AutoClick.h"

float delay {};
bool isRunning = true;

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

int main()
{   
    std::cout << "Hello and Welcome to my Auto-Clicker\n\nPlease enter how fast you want your Auto-Clicker to run (ms): ";
    std::cin  >> delay;

    Click();

    return 0;
}

// Linux Version
#elif defined(UNIX) && !defined(WIN32)


#endif