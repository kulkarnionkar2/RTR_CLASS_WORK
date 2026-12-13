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
BOOL bActiveWindow = FALSE;    // window active ahe ka nahi -- game loop sathi
BOOL bEscapeKeyIsPressed = FALSE;

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // function declarations
    // Ithe FAKTA CHAR pahijet. resize() ithe nako -- to WndProc madhey lagto.
    int initialize(void);
    void render(void);
    void update(void);
    void uninitialize(void);

    // variable declarations
    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_OSK");
    BOOL bDone = FALSE;         // game loop sathi -- ha LOCAL variable ahe

    // log file creation
    // WinMain madhey aalo ki lagech Log.txt tayar karaychi.
    // "w" -- small w. File aadhi asel tar open kar, nasel tar tayar kar, ani
    // writing sathi open kartoy mhanun tyatla aatla majkur rikama kar.
    gpFile = fopen("Log.txt", "w");
    if (gpFile == NULL)
    {
        // pahila parameter hwnd NAHI -- ajun window tayarach zaleli nahiye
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
    // Tisra class style aata aala : CS_OWNDC. Hi class style vaparun tayar
    // zaleli window swatahchi ashi DC tayar karu shakte ji FIXED ani
    // NON-PURGEABLE (non discardable) memory madhey asate. Pudhe rendering
    // sathi ashich DC lagnar ahe.
    // (Note : ithe SINGLE bar pahije. Double bar kela tar CS_HREDRAW = 0x2 ani
    //  CS_VREDRAW = 0x1 chi value 1 hote ani fakta V redraw hoto.)
    wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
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

    hwnd = CreateWindowEx(WS_EX_APPWINDOW,
        szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW |
        WS_CLIPCHILDREN |
        WS_CLIPSIBLINGS |
        WS_VISIBLE,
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

    // initialize()
    // Ithe hwnd accessible ahe mhanun ghwnd nahi, hwnd vaparaycha -- dis is
    // discipline. ghwnd tyanchya sathi jyanna hwnd accessible nahiye.
    int iResult = initialize();
    if (iResult != 0)
    {
        // Aadhi KUTHE fail zala, mag KON fail zala -- ashi savay changli.
        fprintf(gpFile, "OSK : WinMain() : initialize() Failed !!!\n");

        // DestroyWindow() mhanjech "OS la DIRECTLY sang mala WM_DESTROY pathav".
        // Close button, system menu cha Close ani Alt+F4 he tinhi INDIRECTLY
        // sangat hote; ha chotha prakar ahe.
        DestroyWindow(hwnd);
        hwnd = NULL;    // bhaanda swachchha
    }
    else
    {
        fprintf(gpFile, "OSK : WinMain() : initialize() Succeeded ... [OSK]\n");
    }

    ShowWindow(hwnd, iCmdShow);

    UpdateWindow(hwnd);

    // tumchi window foreground la aante -- z order madhey front la.
    // Kharatar yachi garaj nahi, WS_OVERLAPPEDWINDOW he already karta, pan
    // rendering functions madhey traditionally ha call asto, shist mhanun.
    SetForegroundWindow(hwnd);

    // tumchya window la keyboard / mouse cha focus deta, mhanjech caption bar
    // highlight karta. He WM_SETFOCUS tumchya WndProc la send karta.
    SetFocus(hwnd);

    // game loop
    // Retained mode window chya aat pudhe immediate mode rendering karnar
    // aahot, mhanun GetMessage() chalat nahi -- message nasel tar ti gapp
    // baste (dis is nothing but sleep) ani sagle rendering thambte.
    // PeekMessage() matra thambat nahi. Mhanun hi game loop.
    while (bDone == FALSE)
    {
        // PM_REMOVE -- PM = PeekMessage (Prime Minister nahi !). Message pool
        // madhun to message kaadhun taak.
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                // GetMessage() sarkha ithe apoaap loop sutat nahi, mhanun
                // bDone la TRUE karaycha -- parat var gelyavar while chi
                // condition khoti hoil ani loop sutel. Brilliant design.
                bDone = TRUE;
            }
            else
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            // Message nahi -- mhanje user kahich karat nahiye. Tari game pudhe
            // chalu rahili pahije (magcha bomb padato, viman udta), PAN window
            // active asel tarach -- user browser var gela tar CPU / GPU cycle
            // vaya ghalvaycha nahi.
            if (bActiveWindow == TRUE)
            {
                if (bEscapeKeyIsPressed == TRUE)
                {
                    bDone = TRUE;
                }

                // render
                render();

                // update
                update();
            }
        }
    }

    // uninitialize
    uninitialize();

    return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // function declarations
    void resize(int, int);
    int initialize(void);
    void toggleFullScreen(void);
    void uninitialize(void);

    // code
    switch(iMsg)
    {
        case WM_CREATE:
            memset(&wpPrev, 0, sizeof(WINDOWPLACEMENT));
            wpPrev.length = sizeof(WINDOWPLACEMENT);
        break;

        case WM_SETFOCUS:
            // ithe focus milto, mhanun window active zali
            bActiveWindow = TRUE;
        break;

        case WM_KILLFOCUS:
            bActiveWindow = FALSE;
        break;

        case WM_SIZE:
            // Ekach 32 bit lParam che 16-16 che don bhaag :
            // LOWORD(lParam) = width, HIWORD(lParam) = height.
            // OS donhi ekach lParam madhey bharun pathavte -- that's brilliance.
            resize(LOWORD(lParam), HIWORD(lParam));
        break;

        case WM_KEYDOWN:
            switch (wParam)
            {
                case VK_ESCAPE:
                    // He lihila nasta tar tumchi window band zalich nasti
                    bEscapeKeyIsPressed = TRUE;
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
                break;

                default:
                break;
            }
        break;

        case WM_CLOSE:
            // WM_DESTROY chya aadhi window close hote tevha WM_CREATE madhey
            // ji ji memory occupy keli ahe ti ti ithe free karaychi asate.
            uninitialize();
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
    if (bFullScreen == FALSE)
    {
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);

        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            memset(&mi, 0, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);

            if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(ghwnd, GWL_STYLE,
                    dwStyle & ~WS_OVERLAPPEDWINDOW);   // ~ = negate = kadhun taak

                SetWindowPos(ghwnd,
                    HWND_TOP,
                    mi.rcMonitor.left,                          // x
                    mi.rcMonitor.top,                           // y
                    mi.rcMonitor.right - mi.rcMonitor.left,     // width  = right - left
                    mi.rcMonitor.bottom - mi.rcMonitor.top,     // height = bottom - top
                    SWP_NOZORDER | SWP_FRAMECHANGED);           // FRAMECHANGED -> WM_NCCALCSIZE
            }
        }

        ShowCursor(FALSE);
    }
    else
    {
        SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);   // | = add

        SetWindowPlacement(ghwnd, &wpPrev);

        SetWindowPos(ghwnd,
            HWND_TOP,
            0,
            0,
            0,
            0,                    // coordinates can be ignored -- SetWindowPlacement
                                  // ne aaplach kaam kelay
            SWP_NOMOVE |          // placement ne kelela move halavu nakos
            SWP_NOSIZE |          // placement ne dilela size halavu nakos
            SWP_NOOWNERZORDER |   // owned windows (tooltip / dialog) chi z-order badalli tari mi badalu nako
            SWP_NOZORDER |        // swataachi z-order pan badalu nakos
            SWP_FRAMECHANGED);

        ShowCursor(TRUE);
    }
}

// ------------------------------------------------------------------------
// STUB FUNCTIONS
// "Stub" ha shabd computer madhey tevha vaparto jeva ek dhaancha tayar asto,
// jyat kahitari ghaalun kahitari meaningful banavaycha asto. He aata rikame
// ahet -- ithun pudhe FFP ani PP sampeparyant fakta hich functions bharat
// jaanar aahot. WinMain, WndProc ani toggleFullScreen la parat haat lavaycha
// nahi.
// ------------------------------------------------------------------------

int initialize(void)
{
    // code
    return(0);
}

void resize(int width, int height)
{
    // code
}

void render(void)
{
    // code
}

void update(void)
{
    // code
}

void uninitialize(void)
{
    // code
    // destroy window
    if (ghwnd)
    {
        DestroyWindow(ghwnd);
        ghwnd = NULL;       // bhaanda swachchha
    }

    // close the log file
    // changli savay : aadhi file ahe ka check karaycha, mag lihaycha, mag
    // close karaychi ani mag bhaanda swachchha karaycha (NULL)
    if (gpFile)
    {
        fprintf(gpFile, "Program Terminated Successfully ... [OSK]\n");
        fclose(gpFile);
        gpFile = NULL;
    }
}
