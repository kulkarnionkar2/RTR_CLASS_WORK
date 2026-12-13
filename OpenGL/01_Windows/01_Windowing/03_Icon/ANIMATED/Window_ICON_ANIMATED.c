// header file for windows API functions
#include <Windows.h>

// atta banavleli local header file, "" vapartat jeva local madhey aste file
#include "window_ICON_ANIMATED.h"

// MACROS
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// for animated icon
HICON icons[12];
int frame = 0;

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_OSK");

    // Load all animated icon frames from resources
    icons[0] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_01));
    icons[1] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_02));
    icons[2] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_03));
    icons[3] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_04));
    icons[4] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_05));
    icons[5] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_06));
    icons[6] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_07));
    icons[7] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_08));
    icons[8] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_09));
    icons[9] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_10));
    icons[10] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_11));
    icons[11] = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MACROBOT_12));

    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = CS_HREDRAW | CS_VREDRAW;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);

    // Previous static icon code:
    // wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));

    // Animated icon - first frame
    wndclass.hIcon = icons[0];

    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;

    // Previous static small icon code:
    // wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));

    // Animated icon - first frame
    wndclass.hIconSm = icons[0];

    RegisterClassEx(&wndclass);

    //----------------- CENTERING -----------------
    int iscreenWidth = GetSystemMetrics(SM_CXSCREEN);
    int iscreenHeight = GetSystemMetrics(SM_CYSCREEN);

    hwnd = CreateWindow(szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW,
        iscreenWidth / 2 - WIN_WIDTH / 2,
        iscreenHeight / 2 - WIN_HEIGHT / 2,
        WIN_WIDTH,
        WIN_HEIGHT,
        NULL,
        NULL,
        hInstance,
        NULL);

    ShowWindow(hwnd, iCmdShow);

    // Start animated icon timer
    SetTimer(hwnd, 1, 100, NULL);

    UpdateWindow(hwnd);

    while(GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    switch(iMsg)
    {
        case WM_TIMER:

            frame++;

            if(frame >= 12)
            {
                frame = 0;
            }

            SendMessage(hwnd,
                WM_SETICON,
                ICON_SMALL,
                (LPARAM)icons[frame]);

            SendMessage(hwnd,
                WM_SETICON,
                ICON_BIG,
                (LPARAM)icons[frame]);

            break;

        case WM_DESTROY:

            KillTimer(hwnd, 1);

            PostQuitMessage(0);
            break;

        default:
            break;
    }

    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}
