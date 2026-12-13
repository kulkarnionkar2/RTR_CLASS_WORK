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
    HDC hdc;                // handle to device context -- window ne represent
                            // kelelya graphic card cha "specialist"
    PAINTSTRUCT ps;         // MSDN sudhha yala ps mhanto, mhanun mi pan ps
    RECT rc;                // rect = rectangle, yala pan rc mhanne convention
    TCHAR str[] = TEXT("Hello World !!!");   // empty array bracket -- spot
                                             // initialisation, mhanun 255 nahi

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

                default:
                break;
            }
        break;

        case WM_PAINT:
            // aadhi ha kod WM_LBUTTONDOWN madhey hota (@1:01:04). Nantar
            // @1:35:57 tyala WM_PAINT kela : "left mouse click kelyavarach
            // honar asa nahiye, tar jevha jevha WM_PAINT yeil tevha".
            // GetClientRect vartich thevaychi -- @1:07:37 la tyani muddam
            // ya don line swap karayla sangitlya.
            GetClientRect(hwnd, &rc);

            // GetDC() cha ata BeginPaint() zala
            hdc = BeginPaint(hwnd, &ps);

            // je text काढणार tyacha background pan magcha brush sarkha kara,
            // mhanje to blend hoil
            SetBkColor(hdc, RGB(0, 0, 0));

            // matrix combination -- black varti green
            SetTextColor(hdc, RGB(0, 255, 0));

            // -1 mhanje "sagle characters dakhav" -- aakda dila asta tar
            // tevdheech characters aale asate
            DrawText(hdc, str, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

            // ReleaseDC() cha ata EndPaint() zala -- BeginPaint la
            // complimentary, techa parameter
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
