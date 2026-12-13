#define UNICODE
#define _UNICODE

#define WINVER        0x0A00
#define _WIN32_WINNT  0x0A00
#define NTDDI_VERSION 0x0A000000

#define DMENUID1      1001
#define DMENUITEM1    1002
#define DMENUITEM2    1003

#include <windows.h>
#include <commctrl.h>

#ifndef DPI_ENUMS_DECLARED
typedef enum PROCESS_DPI_AWARENESS
{
    PROCESS_DPI_UNAWARE = 0,
    PROCESS_SYSTEM_DPI_AWARE = 1,
    PROCESS_PER_MONITOR_DPI_AWARE = 2
} PROCESS_DPI_AWARENESS;
#endif


typedef BOOL (WINAPI * SETPROCESSDPIAWARE_T)(void);
typedef HRESULT (WINAPI * SETPROCESSDPIAWARENESS_T)(PROCESS_DPI_AWARENESS);

bool win32_SetProcessDpiAware(void) {
    HMODULE shcore = LoadLibraryA("Shcore.dll");
    SETPROCESSDPIAWARENESS_T SetProcessDpiAwareness = NULL;
    if (shcore) {
        SetProcessDpiAwareness = (SETPROCESSDPIAWARENESS_T) GetProcAddress(shcore, "SetProcessDpiAwareness");
    }
    HMODULE user32 = LoadLibraryA("User32.dll");
    SETPROCESSDPIAWARE_T SetProcessDPIAware = NULL;
    if (user32) {
        SetProcessDPIAware = (SETPROCESSDPIAWARE_T) GetProcAddress(user32, "SetProcessDPIAware");
    }

    bool ret = false;
    if (SetProcessDpiAwareness) {
        ret = SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE) == S_OK;
    } else if (SetProcessDPIAware) {
        ret = SetProcessDPIAware() != 0;
    }

    if (user32) {
        FreeLibrary(user32);
    }
    if (shcore) {
        FreeLibrary(shcore);
    }
    return ret;
}

#ifdef _WIN32
#include "UI.h"
#include <initializer_list>
#endif

const wchar_t g_szClassName[] = L"Auto-Clicker";

HWND hComBox1      = nullptr;
HWND hComBox2      = nullptr;
WNDPROC defWndProc = nullptr;

struct WindowItems {
    HWND hButton1;
    HWND hButton2;
    HWND hButton3;
    HWND hButton4;
    
    HWND hGrpBoxWb1 = nullptr;
    HWND hGrpBoxWb2 = nullptr;
    HWND hGrpBoxWb3 = nullptr;
};

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) 
{   
    //int wmId, wmEvent;
    //PAINTSTRUCT ps;
    //HDC hdc;

    switch(msg) {
        //case WM_PAINT:
        //    {
        //        hFont1 = CreateFont(48, 0, 0, 0, FW_DONTCARE, FALSE, TRUE, FALSE, DEFAULT_CHARSET, OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY, VARIABLE_PITCH,TEXT("Impact"));
        //    }
        case WM_COMMAND:
            if (HIWORD(wParam) == CBN_SELCHANGE && (HWND)lParam == hComBox1){
                // Add Functions later
            }

            if (HIWORD(wParam) == CBN_SELCHANGE && (HWND)lParam == hComBox2){
                // Add Functions later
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

    return CallWindowProc(defWndProc, hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    win32_SetProcessDpiAware();

    WNDCLASSEX wc;
    HWND Window;
    MSG Msg;

    wc.cbSize        = sizeof(WNDCLASSEX);
    wc.style         = 0;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInstance;
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = g_szClassName;
    wc.hIconSm       = LoadIcon(NULL, IDI_APPLICATION);

    if(!RegisterClassEx(&wc)) {
        MessageBox(NULL, L"Window Registration Failed!", L"Error!",
            MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }
    
    WindowItems* pItems = new WindowItems();

    Window = CreateWindowEx(WS_EX_CLIENTEDGE, g_szClassName, L"Auto-Clicker", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 680, 540, NULL, NULL, hInstance, pItems);

    pItems->hGrpBoxWb1 = CreateWindowEx(0, L"BUTTON", L"Cursor Position" ,  0x40000000l | 0x10000000l | 0x00000007l,              15, 210, 600, 80, Window, NULL, hInstance, NULL);
                         // CreateWindowEx(0, L"BUTTON", L"Current Location", 0x40000000l | 0x10000000l | 0x00000002l | 0x00020000l, 30, 230, 500, 40, Window, NULL, hInstance, NULL);
    // "C:/Windows/Fonts/arial.ttf"
    pItems->hGrpBoxWb2 = CreateWindowEx(0, L"BUTTON"  , L"Click Options" ,  0x40000000l | 0x10000000l | 0x00000007l,              15, 60,  280, 130, Window, NULL, hInstance, NULL);
                         CreateWindowEx(0, L"STATIC"  , L"Mouse Button:" ,  0x10000000l | 0x40000000l | 0x00000000l,              25, 100, 100, 20,  Window, NULL, hInstance, NULL);
                         CreateWindowEx(0, L"STATIC"  , L"Click Type:"   ,  0x10000000l | 0x40000000l | 0x00000000l,              25, 140, 100, 20,  Window, NULL, hInstance, NULL);
                         
                         hComBox1 = CreateWindowEx(0, WC_COMBOBOX, L""   ,  WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | CBS_HASSTRINGS, 125, 100, 80, 100,  Window, NULL, hInstance, NULL);
                         hComBox2 = CreateWindowEx(0, WC_COMBOBOX, L""   ,  WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | CBS_HASSTRINGS, 125, 140, 80, 100,  Window, NULL, hInstance, NULL);
                         
                         SendMessage(hComBox1, CB_ADDSTRING, 0, (LPARAM)L"Left");
                         SendMessage(hComBox1, CB_ADDSTRING, 0, (LPARAM)L"Right");
                         SendMessage(hComBox1, CB_SETCURSEL, 0, 0);
                         
                         SendMessage(hComBox2, CB_ADDSTRING, 0, (LPARAM)L"Single");
                         SendMessage(hComBox2, CB_ADDSTRING, 0, (LPARAM)L"Multi");
                         SendMessage(hComBox2, CB_SETCURSEL, 0, 0);
    
    pItems->hGrpBoxWb3 = CreateWindowEx(0, L"BUTTON"  , L"Click Repeat"  ,  0x40000000l | 0x10000000l | 0x00000007l,              335, 60, 280, 130, Window, NULL, hInstance, NULL);
    
    SetWindowLongPtrW(Window, GWLP_USERDATA, (LONG_PTR)pItems);

    if (Window == NULL) {
        MessageBox(NULL, L"Window Creation Failed!", L"Error!",
        MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    pItems->hButton1 = CreateWindowW(L"BUTTON", L"Start"          , WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 50 ,330,250,50,  Window, NULL, (HINSTANCE)GetWindowLongPtr(Window, GWLP_HINSTANCE), NULL);
    pItems->hButton2 = CreateWindowW(L"BUTTON", L"Stop"           , WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 350,330,250,50,  Window, NULL, (HINSTANCE)GetWindowLongPtr(Window, GWLP_HINSTANCE), NULL);
    pItems->hButton3 = CreateWindowW(L"BUTTON", L"HotKey Settings", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 50 ,400,250,50,  Window, NULL, (HINSTANCE)GetWindowLongPtr(Window, GWLP_HINSTANCE), NULL);
    pItems->hButton4 = CreateWindowW(L"BUTTON", L"Support >>"     , WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 350,400,250,50,  Window, NULL, (HINSTANCE)GetWindowLongPtr(Window, GWLP_HINSTANCE), NULL);
    


    ShowWindow(Window, nCmdShow);
    UpdateWindow(Window);

    while(GetMessage(&Msg, NULL, 0, 0) > 0) {
        TranslateMessage(&Msg);
        DispatchMessage(&Msg);
    }

    delete pItems;

    return Msg.wParam;
}
