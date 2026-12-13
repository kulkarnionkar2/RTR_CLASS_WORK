// HomeWork -- given 2026-Aug-29 @ 00:05:43 - 00:07:48, restated @ 03:46:51
//
// Task: the two GetSystemMetrics() calls that gave screen width and height are
// replaced by SystemParametersInfo(). Everything else is 02_Centering untouched.
//
// विळी म्हणजे GetSystemMetrics आणि सुरी म्हणजे SystemParametersInfo --
// तोच टोमॅटो, दुसऱ्या हत्यारानं चिरलेला.

// header file for windows API functions
#include <Windows.h>

// MACROS
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// Forward declaration of our window procedure. The 4 parameters are fixed by
// Windows -- IT calls this function, so we do not get to choose the signature:
//   HWND   => which window the message is for
//   UINT   => the message id itself (WM_DESTROY, WM_PAINT, ...)
//   WPARAM => extra info, meaning depends on the message
//   LPARAM => extra info, meaning depends on the message
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// WinMain -- entry point. The OS passes all 4; we never call this ourselves:
//   hInstance     => handle to THIS running copy of the program
//   hPrevInstance => always NULL in Win32, legacy from 16-bit Windows
//   lpszCmdLine   => the command line, without the program name
//   iCmdShow      => how the OS suggests we show the window (minimised etc.)
int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    WNDCLASSEX wndclass;                    // the class we are about to register
    HWND hwnd = NULL;                       // handle to the window we create
    MSG msg;                                // one message pulled off the queue
    TCHAR szAppName[] = TEXT("RTR7_OSK");   // class name AND title, same string

    // ---- filling the class: 12 members, every one must be set ----
    wndclass.cbSize = sizeof(WNDCLASSEX);     // size of this struct, so Windows knows the version
    wndclass.style = CS_HREDRAW | CS_VREDRAW; // redraw on horizontal AND vertical resize
    wndclass.cbClsExtra = 0;                  // extra bytes after the class  -- we want none
    wndclass.cbWndExtra = 0;                  // extra bytes after the window -- we want none
    wndclass.lpfnWndProc = WndProc;           // OUR callback -- the line that hooks us in
    wndclass.hInstance = hInstance;           // which instance this class belongs to

    // GetStockObject(int i) -- 1 parameter, a predefined object id.
    // Returns HGDIOBJ, so it has to be cast to HBRUSH.
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);

    // LoadIcon(HINSTANCE, LPCTSTR) -- 2 parameters:
    //   NULL            => load from the system, not from our .exe
    //   IDI_APPLICATION => the default application icon
    wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);

    // LoadCursor(HINSTANCE, LPCTSTR) -- same 2 parameters, IDC_ARROW = standard arrow
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);

    wndclass.lpszClassName = szAppName;       // the name CreateWindow will look up
    wndclass.lpszMenuName = NULL;             // no menu
    wndclass.hIconSm = LoadIcon(NULL, IDI_APPLICATION); // small icon, for the title bar

    // RegisterClassEx(const WNDCLASSEX *) -- 1 parameter, the ADDRESS of the
    // filled struct. Windows copies it, so wndclass may go out of scope after.
    RegisterClassEx(&wndclass);

    //----------------- CENTERING -----------------
    // RECT is 4 LONGs -- left, top, right, bottom. SystemParametersInfo fills it.
    RECT rcWorkArea;

    // SystemParametersInfo(UINT uiAction, UINT uiParam, PVOID pvParam, UINT fWinIni)
    // 4 parameters, in order:
    //
    //   1. SPI_GETWORKAREA => WHICH system parameter we are asking for. This is
    //      the whole homework: the MSDN page is one long table of SPI_* values,
    //      and the action you pick decides what the other three mean.
    //
    //   2. 0               => uiParam. Meaning changes per action; unused for
    //                         SPI_GETWORKAREA, so 0.
    //
    //   3. &rcWorkArea     => pvParam, the OUT parameter. Declared PVOID, so the
    //                         compiler CANNOT check it. The SPI_* table says
    //                         SPI_GETWORKAREA wants a RECT*, and that table is
    //                         the only contract there is. Wrong type here is
    //                         memory corruption, silently.
    //
    //   4. 0               => fWinIni. Only meaningful for the SPI_SET* half of
    //                         this API, where it says whether to write the user
    //                         profile and broadcast WM_SETTINGCHANGE. We are
    //                         only reading, so 0.
    //
    // Returns BOOL: nonzero on success, 0 on failure (then GetLastError()).
    // Note the shape change -- GetSystemMetrics HANDED BACK the value and could
    // not report failure. This one returns a status and gives you the value
    // through a pointer. That is why a RECT has to exist before the call.
    SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWorkArea, 0);

    // A RECT is corners, not sizes -- so subtract to get width and height.
    // NOTE: this is the WORK AREA = screen MINUS the taskbar, where
    // SM_CXSCREEN / SM_CYSCREEN were the FULL screen. So this window sits a
    // little higher than the 02_Centering build does. Not a bug.
    int iscreenWidth = rcWorkArea.right - rcWorkArea.left;   // was GetSystemMetrics(SM_CXSCREEN)
    int iscreenHeight = rcWorkArea.bottom - rcWorkArea.top;  // was GetSystemMetrics(SM_CYSCREEN)

    // CreateWindow(...) -- 11 parameters, in this order:
    //    1 lpClassName  => the class name we registered above
    //    2 lpWindowName => the title bar text
    //    3 dwStyle      => WS_OVERLAPPEDWINDOW = title bar + border + min/max/close
    //    4 x            => left edge: centre of the area, minus half our width
    //    5 y            => top edge:  centre of the area, minus half our height
    //    6 nWidth       => our width  (macro, 800)
    //    7 nHeight      => our height (macro, 600)
    //    8 hWndParent   => NULL, this is a top-level window
    //    9 hMenu        => NULL, no menu
    //   10 hInstance    => which instance owns it
    //   11 lpParam      => NULL, extra data forwarded to WM_CREATE; unused here
    hwnd = CreateWindow(szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW,
        iscreenWidth / 2  - WIN_WIDTH / 2,  // <==== changed to ==== CW_USEDEFAULT, // x coordinate
        iscreenHeight / 2 - WIN_HEIGHT / 2, // <==== changed to ==== CW_USEDEFAULT, // y coordinate
        WIN_WIDTH,                          // <==== changed to ====  CW_USEDEFAULT, // width
        WIN_HEIGHT,                         // <==== changed to ====  CW_USEDEFAULT, // height
        NULL,
        NULL,
        hInstance,
        NULL);

    // ShowWindow(HWND, int) -- 2 parameters: which window, and how to show it.
    // iCmdShow is passed straight through, honouring what the OS asked for.
    ShowWindow(hwnd, iCmdShow);

    // UpdateWindow(HWND) -- 1 parameter. Sends WM_PAINT immediately instead of
    // waiting for it to come round through the queue.
    UpdateWindow(hwnd);

    // GetMessage(LPMSG, HWND, UINT, UINT) -- 4 parameters:
    //   &msg => where to put the message
    //   NULL => messages for ANY window of this thread, not one specific window
    //   0, 0 => filter min and max. 0,0 means no filter, give us everything.
    // Returns 0 only when it pulls WM_QUIT -- that is what ends this loop.
    while(GetMessage(&msg, NULL, 0, 0))
    {
        // TranslateMessage(const MSG *) -- 1 parameter. Turns key-down/key-up
        // pairs into WM_CHAR. Without this there is no typed text.
        TranslateMessage(&msg);

        // DispatchMessage(const MSG *) -- 1 parameter. Hands the message to the
        // WndProc of the window it belongs to. THIS is what calls us back.
        DispatchMessage(&msg);
    }

    return((int)msg.wParam);    // WM_QUIT carries the exit code in wParam
}

// The callback. We never call this ourselves -- DispatchMessage does.
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    switch(iMsg)
    {
        // WM_DESTROY arrives after the window is already off the screen.
        // PostQuitMessage(int) -- 1 parameter, the exit code, which is what
        // lands in msg.wParam and comes back out of WinMain.
        case WM_DESTROY : PostQuitMessage(0);
        break;

        default:
        break;
    }

    // DefWindowProc(HWND, UINT, WPARAM, LPARAM) -- the same 4 parameters we were
    // handed, passed straight on. Windows does the default work for every
    // message we did not handle, which is nearly all of them.
    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}
