// header file for windows API functions
#include <Windows.h>

// atta banavleli local header file, "" vapartat jeva local madhey aste file
#include "window.h"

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

    // PostQuitMessage() cha parameter ithe msg.wParam mhanun parat yeto -- te
    // siddha karnyasathi ha message box. Pahila parameter NULL ahe, hwnd NAHI:
    // ithparyant window destroy zaleli aste, mhanun mela handle kahich dakhvat
    // nahi. NULL mhanje desktop ha parent.
    TCHAR str[255];
    wsprintf(str, TEXT("%d"), (int)msg.wParam);
    MessageBox(NULL, str, TEXT("WPARAM"), MB_OK);

    return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // code
    switch(iMsg)
    {
        case WM_CREATE:
            // window tayar zalyavarcha pahila message, ani fakt EKDACH yeto,
            // mhanun sagli initialisation ithech karaychi
            MessageBox(hwnd, TEXT("WM_CREATE is received"), TEXT("Message"), MB_OK);
        break;

        case WM_SETFOCUS:
            // MUDDAM message box NAHI -- message box swataha ek window ahe,
            // mhanun to focus che messages modto
        break;

        case WM_KILLFOCUS:
            // MUDDAM message box NAHI -- WM_SETFOCUS sarkhech karan
        break;

        case WM_SIZE:
            MessageBox(hwnd, TEXT("WM_SIZE is received"), TEXT("Message"), MB_OK);
        break;

        case WM_KEYDOWN:
            // non-alphabetic keys sathi WM_KEYDOWN
            switch(wParam)
            {
                case VK_ESCAPE:   // VK = virtual key code
                    MessageBox(hwnd, TEXT("WM_KEYDOWN : Escape key is pressed"), TEXT("Message"), MB_OK);
                break;

                default:
                break;
            }
        break;

        case WM_CHAR:
            // alphabetic keys sathi WM_CHAR -- pudhe F/L/T/A ne fullscreen /
            // light / texture / animation toggle karnar ahot
            switch(wParam)
            {
                case 'F':
                case 'f':         // fall-through, muddam
                    MessageBox(hwnd, TEXT("WM_CHAR : F key is pressed"), TEXT("Message"), MB_OK);
                break;

                default:
                break;
            }
        break;

        case WM_CLOSE:
            // WM_CLOSE aadhi yeto, WM_DESTROY nantar.
            // convention : WM_CREATE madhey initialise, WM_CLOSE madhey free
            MessageBox(hwnd, TEXT("WM_CLOSE is received"), TEXT("Message"), MB_OK);
        break;

        case WM_DESTROY:
            MessageBox(hwnd, TEXT("WM_DESTROY is received"), TEXT("Message"), MB_OK);
            PostQuitMessage(100);   // kaydyane he 0 asaayla pahije -- 100 fakt
                                    // he siddha karnyasathi ki ha parameter
                                    // msg.wParam madhun parat yeto
        break;

        default:
        break;
    }

    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}
