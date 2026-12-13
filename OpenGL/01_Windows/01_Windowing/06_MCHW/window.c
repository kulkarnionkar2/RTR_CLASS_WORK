// header file for windows API functions
#include <Windows.h>

// atta banavleli local header file, "" vapartat jeva local madhey aste file
#include "window.h"

// MACROS
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// global variable declarations
int iPaintFlag = -1;    // i = integer (Hungarian). Muddam -1 ne initialise
                        // kela : semicolon thevla asta tar by default 0 zala
                        // asta, pan mala -1 pahije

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

    hwnd = CreateWindow(szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW,
        iscreenWidth / 2  - WIN_WIDTH / 2,  // x coordinate
        iscreenHeight / 2 - WIN_HEIGHT / 2, // y coordinate
        WIN_WIDTH,                          // width
        WIN_HEIGHT,                         // height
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
    // variable declarations
    HDC hdc;
    PAINTSTRUCT ps;
    RECT rc;
    TCHAR str[] = TEXT("Hello World !!!");

    // code
    switch(iMsg)
    {
        case WM_CREATE:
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
                break;

                // RGB ani CMY -- nava vi kahi nahi, RGB mahitich ahe ani
                // CMY he tyanche complementary rang ahet
                case 'R':
                case 'r':
                    iPaintFlag = 1;
                    // InvalidateRect ne aapan OS la FORCE kartoy WM_PAINT
                    // pathvayla : "OS, majhya window cha rectangle invalid
                    // consider kar". To valid ahe, pan aapan force kartoy.
                    // He PRATYEK case chya aat lihaycha ahe -- switch chya
                    // BAHER thevla tar kuthlyahi key la jail, that's bad
                    // practice, bad, bad, bad.
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'G':
                case 'g':
                    iPaintFlag = 2;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'B':
                case 'b':
                    iPaintFlag = 3;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'C':
                case 'c':
                    iPaintFlag = 4;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'M':
                case 'm':
                    iPaintFlag = 5;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'Y':
                case 'y':
                    iPaintFlag = 6;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                default:
                    iPaintFlag = -1;
                break;
            }
        break;

        case WM_PAINT:
            GetClientRect(hwnd, &rc);

            hdc = BeginPaint(hwnd, &ps);

            SetBkColor(hdc, RGB(0, 0, 0));

            // if - else if cha ladder. SetBkColor chya khali ani
            // DrawText chya varti.
            if (iPaintFlag == 1)
                SetTextColor(hdc, RGB(255, 0, 0));        // red
            else if (iPaintFlag == 2)
                SetTextColor(hdc, RGB(0, 255, 0));        // green
            else if (iPaintFlag == 3)
                SetTextColor(hdc, RGB(0, 0, 255));        // blue
            else if (iPaintFlag == 4)
                SetTextColor(hdc, RGB(0, 255, 255));      // cyan
            else if (iPaintFlag == 5)
                SetTextColor(hdc, RGB(255, 0, 255));      // magenta
            else if (iPaintFlag == 6)
                SetTextColor(hdc, RGB(255, 255, 0));      // yellow
            else
                SetTextColor(hdc, RGB(255, 255, 255));    // pandhra -- window
                                                          // pahilyanda yete
                                                          // tevha iPaintFlag
                                                          // -1 asto, mhanun
                                                          // ithech yeto

            DrawText(hdc, str, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

            EndPaint(hwnd, &ps);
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
