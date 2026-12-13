// header file for windows API functions
#include <Windows.h>
#include <stdio.h>      // for fopen(), fprintf(), fclose()
#include <stdlib.h>     // for exit()

// atta banavleli local header file, "" vapartat jeva local madhey aste file
#include "window.h"

// MACROS
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// global variable declarations
HWND ghwnd = NULL;             // g = global, toggleFullScreen() la hwnd disat nahi mhanun
BOOL bFullScreen = FALSE;      // by default aapli window normal ahe, full screen nahi
DWORD dwStyle;                 // window chi current style yaat gheu
WINDOWPLACEMENT wpPrev;        // full screen honyaadhichi placement yaat save karun thevu
FILE *gpFile = NULL;           // g = global, p = pointer, FILE ya type cha

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_OSK");

    // log file creation
    // WinMain madhey aalo ki lagech Log.txt tayar karaychi. Log nasel tar na
    // error kalte na kay ghadla te -- "sagli mati houn basel".
    // "w" -- small w. File aadhi asel tar open kar, nasel tar tayar kar, ani
    // writing sathi open kartoy mhanun tyatla aatla majkur rikama kar.
    gpFile = fopen("Log.txt", "w");
    if (gpFile == NULL)
    {
        // pahila parameter hwnd NAHI, NULL ahe -- ajun window tayarach zaleli nahiye
        MessageBox(NULL, TEXT("Log File Can Not Be Created ... Exitting !!!"), TEXT("Error"), MB_OK);
        exit(0);    // 0, karan hi error itki mahatvachi nahiye ki exit(-1)
                    // mhanava lagel
    }
    else
    {
        // he screen var yenar nahi, terminal var yenar nahi -- file madhey jail
        fprintf(gpFile, "Program Started Successfully ... [OSK]\n");
    }

    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = CS_HREDRAW | CS_VREDRAW;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;
    wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));

    RegisterClassEx(&wndclass);

    //----------------- CENTERING -----------------
    int iscreenWidth = GetSystemMetrics(SM_CXSCREEN);
    int iscreenHeight = GetSystemMetrics(SM_CYSCREEN);

    // STEP 1 : make our window of EXTENDED style to hide (cover) the taskbar,
    //          and also set window styles accordingly.
    // CreateWindow -> CreateWindowEx : 11 parameters cha 12 zala, pahila navin
    hwnd = CreateWindowEx(WS_EX_APPWINDOW,   // <== NAVIN pahila parameter (extended style)
        szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW |
        WS_CLIPCHILDREN |                    // <== NAVIN : majhya child windows la pan clip kar
        WS_CLIPSIBLINGS |                    // <== NAVIN : majhya siblings la pan clip kar
        WS_VISIBLE,                          // <== NAVIN
        iscreenWidth / 2 - WIN_WIDTH / 2,     // x coordinate
        iscreenHeight / 2 - WIN_HEIGHT / 2,   // y coordinate
        WIN_WIDTH,                            // width
        WIN_HEIGHT,                           // height
        NULL,
        NULL,
        hInstance,
        NULL);

    // set global window handle
    ghwnd = hwnd;

    ShowWindow(hwnd, iCmdShow);

    UpdateWindow(hwnd);

    while(GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // close the log file
    // changli savay : aadhi to ahe ka check karaycha, mag lihaycha, mag close
    // karaycha ani mag bhaanda swachchha karaycha (NULL) -- malloc kelela free
    // karnyaadhi check kartat tasach.
    if (gpFile)
    {
        fprintf(gpFile, "Program Terminated Successfully ... [OSK]\n");
        fclose(gpFile);
        gpFile = NULL;
    }

    return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // function declarations
    void toggleFullScreen(void);

    // code
    switch(iMsg)
    {
        case WM_CREATE:
            // je pudhe vaparaycha ahe ani initialize karaycha ahe te ithe karaycha
            memset(&wpPrev, 0, sizeof(WINDOWPLACEMENT));
            wpPrev.length = sizeof(WINDOWPLACEMENT); // MSDN chi warning : length aadhi set kara
        break;

        case WM_SETFOCUS:
        break;

        case WM_KILLFOCUS:
        break;

        case WM_SIZE:
        break;

        case WM_KEYDOWN:
            switch(wParam)
            {
                case VK_ESCAPE:
                break;

                default:
                break;
            }
        break;

        case WM_CHAR:
            switch(wParam)
            {
                case 'F':
                case 'f':
                    if (bFullScreen == FALSE)
                    {
                        toggleFullScreen();
                        bFullScreen = TRUE;
                    }
                    else
                    {
                        toggleFullScreen();
                        bFullScreen = FALSE;
                    }
                    // OPTIMIZED code of 2 lines against this 10 lines :
                    //     toggleFullScreen();
                    //     bFullScreen = !bFullScreen;
                    // pan optimization chya navakhali shining karayla jau naka --
                    // 27 varshanni vachla tari vartcha block chokh kalel.
                break;

                default:
                break;
            }
        break;

        case WM_CLOSE:
        break;

        case WM_DESTROY : PostQuitMessage(0);
        break;

        default:
        break;
    }

    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void toggleFullScreen(void)
{
    // variable declarations
    MONITORINFO mi;

    // code
    // STEP 2 : check whether we are already in full screen or not, if not ...
    if (bFullScreen == FALSE)
    {
        // STEP 3 : get your current window style
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);

        // STEP 4 : check whether this style contains WS_OVERLAPPEDWINDOW
        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            // wpPrev sarkhach mi la pan memset ani ek member set
            memset(&mi, 0, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);

            // STEP 5 : get current window placement
            // STEP 6 : get current monitor information
            // STEP 7 : if both above are obtained ...
            if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                // STEP 8 : remove WS_OVERLAPPEDWINDOW style from the current style
                SetWindowLong(ghwnd, GWL_STYLE,
                    dwStyle & ~WS_OVERLAPPEDWINDOW);   // ~ = negate = kadhun taak

                // STEP 9 : set window position to the obtained current monitor info dimensions
                SetWindowPos(ghwnd,
                    HWND_TOP,
                    mi.rcMonitor.left,                          // x
                    mi.rcMonitor.top,                           // y
                    mi.rcMonitor.right - mi.rcMonitor.left,     // width  = right - left
                    mi.rcMonitor.bottom - mi.rcMonitor.top,     // height = bottom - top
                    SWP_NOZORDER | SWP_FRAMECHANGED);           // FRAMECHANGED -> WM_NCCALCSIZE
            }
        }

        // STEP 10 : usually in full screen cursor is hidden, so hide the cursor
        ShowCursor(FALSE);
    }
    else // STEP 11 : but if window is already full screen then ...
    {
        // STEP 12 : again add WS_OVERLAPPEDWINDOW into the style ( | = add )
        SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);

        // STEP 13 : set the window placement to the original which was before full screen
        SetWindowPlacement(ghwnd, &wpPrev);

        // STEP 14 : set the window position accordingly as before.
        // 0,0,0,0 -- coordinates can be ignored as SetWindowPlacement does its job
        SetWindowPos(ghwnd,
            HWND_TOP,
            0,
            0,
            0,
            0,
            SWP_NOMOVE |          // placement ne kelela move halavu nakos
            SWP_NOSIZE |          // placement ne dilela size halavu nakos
            SWP_NOOWNERZORDER |   // owned windows (tooltip / dialog) chi z-order badalli tari mi badalu nako
            SWP_NOZORDER |        // swataachi z-order pan badalu nakos
            SWP_FRAMECHANGED);

        // STEP 15 : start showing the cursor which was hidden
        ShowCursor(TRUE);
    }
}
