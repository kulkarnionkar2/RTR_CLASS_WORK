// HomeWork -- 2026-Aug-29. 02_Centering with GetSystemMetrics() swapped for
// SystemParametersInfo(). Only the four marked lines differ from 02_Centering.

// header file for windows API functions
#include <Windows.h>

// MACROS
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_OSK");

    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = CS_HREDRAW | CS_VREDRAW;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;
    wndclass.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

RegisterClassEx(&wndclass);

    //----------------- CENTERING -----------------
    RECT rcWorkArea;                                                // ADDED   -- SPI hands the value back through a pointer, so the RECT must exist first
    SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWorkArea, 0);       // ADDED   -- SPI_GETWORKAREA fills rcWorkArea = screen minus taskbar; returns BOOL, not the value

    int iscreenWidth = rcWorkArea.right - rcWorkArea.left;          // REPLACED -- was: int iscreenWidth = GetSystemMetrics(SM_CXSCREEN);
    int iscreenHeight = rcWorkArea.bottom - rcWorkArea.top;         // REPLACED -- was: int iscreenHeight = GetSystemMetrics(SM_CYSCREEN);

    hwnd = CreateWindow(szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW,
        iscreenWidth / 2  - WIN_WIDTH / 2,
        iscreenHeight / 2 - WIN_HEIGHT / 2,
        WIN_WIDTH,
        WIN_HEIGHT,
        NULL,
        NULL,
        hInstance,
        NULL);

    ShowWindow(hwnd, iCmdShow);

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
        case WM_DESTROY : PostQuitMessage(0);
        break;

        default:
        break;
    }

    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}
