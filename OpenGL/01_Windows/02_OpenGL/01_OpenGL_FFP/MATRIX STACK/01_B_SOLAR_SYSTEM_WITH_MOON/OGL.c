#include <Windows.h>
#include <stdio.h>      // for fopen(), fprintf(), fclose()
#include <stdlib.h>     // for exit()


#include <gl/gl.h>
#include <gl/glu.h>     // GLU = OpenGL Utility
#include "OGL.h"

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib") // glu32.lib hi library sathi vaparli jate, jya madhey glu.h cha code ahe. 

// MACROS
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// global variable declarations
HWND ghwnd = NULL;             // g = global, toggleFullScreen() la hwnd disat nahi mhanun
HDC ghdc = NULL;               // graphic card baddal genuinely mahiti asnara specialist
HGLRC ghrc = NULL;             // H = Handle, GL = Graphic Library, RC = Rendering Context
BOOL bFullScreen = FALSE;      // by default aapli window normal ahe, full screen nahi
DWORD dwStyle;                 // window chi current style yaat gheu
WINDOWPLACEMENT wpPrev;        // full screen honyaadhichi placement yaat save karun thevu
FILE *gpFile = NULL;           // g = global, p = pointer, FILE ya type cha
BOOL bActiveWindow = FALSE;    // window active ahe ka nahi -- game loop sathi
BOOL bEscapeKeyIsPressed = FALSE;
int year = 0;
int day = 0;
int moon = 0;                  // Moon cha Earth bhovati revolution angle

GLUquadric *quadric = NULL;      // GLU madhey sphere draw karayla hi pointer lagte

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // function declarations
    int initialize(void);       // rendering sathi je lagta te ithe initialize honar ahe
    void render(void);          // display() kiva draw() -- ek ani tich gosht
    void update(void);          // animation / pudhe jaane ithe honar ahe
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
    // CS_OWNDC : hi class style vaparun tayar zaleli window swatahchi ashi DC
    // tayar karu shakte ji FIXED ani NON-PURGEABLE (non discardable) memory
    // madhey asate. Pudhe rendering sathi ashich DC lagnar ahe.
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
    // 0 = success, non-zero = failure. -1 te -5 cha if - else if ladder.
    int iResult = initialize();
    if (iResult == -1)
    {
        fprintf(gpFile, "OSK : WinMain() : GetDC() Failed !!!\n");
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    else if (iResult == -2)
    {
        fprintf(gpFile, "OSK : WinMain() : ChoosePixelFormat() Failed !!!\n");
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    else if (iResult == -3)
    {
        fprintf(gpFile, "OSK : WinMain() : SetPixelFormat() Failed !!!\n");
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    else if (iResult == -4)
    {
        fprintf(gpFile, "OSK : WinMain() : wglCreateContext() Failed !!!\n");
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    else if (iResult == -5)
    {
        fprintf(gpFile, "OSK : WinMain() : wglMakeCurrent() Failed !!!\n");
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    else
    {
        fprintf(gpFile, "OSK : WinMain() : initialize() Succeeded ... [OSK]\n");
    }

    ShowWindow(hwnd, iCmdShow);

    UpdateWindow(hwnd);

    // tumchi window foreground la aante -- z order madhey front la
    SetForegroundWindow(hwnd);

    // tumchya window la keyboard / mouse cha focus deta, mhanjech caption bar
    // highlight karta. He WM_SETFOCUS tumchya WndProc la send karta.
    SetFocus(hwnd);

    // game loop
    // Retained mode window chya aat immediate mode rendering kartoy, mhanun
    // GetMessage() chalat nahi -- message nasel tar ti gapp baste (sleep) ani
    // rendering thambte. PeekMessage() thambat nahi, mhanun hi game loop.
    while (bDone == FALSE)
    {
        // PM_REMOVE -- PM = PeekMessage. Message pool madhun to kaadhun taak.
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                // GetMessage() sarkha ithe apoaap loop sutat nahi, mhanun bDone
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
            // chalu rahili pahije, PAN window active asel tarach (CPU / GPU
            // cycle vaya ghalvaycha nahi).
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
            bActiveWindow = TRUE;
        break;

        case WM_KILLFOCUS:
            bActiveWindow = FALSE;
        break;

        case WM_SIZE:
            // Ekach 32 bit lParam che 16-16 che don bhaag :
            // LOWORD(lParam) = width, HIWORD(lParam) = height
            resize(LOWORD(lParam), HIWORD(lParam));
        break;

        case WM_KEYDOWN:
            switch (wParam)
            {
                case VK_ESCAPE:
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

                case 'D':
                        day = (day + 6) % 360;   // 6 degrees per frame
                break;
                case 'd':
                        day = (day - 6) % 360;   // 6 degrees per frame
                break;
                case 'Y':
                        year = (year + 3) % 360;   // 3 degrees per frame
                        moon = (moon + 15) % 360;  // Moon Earth bhovati fast firto (12x year)
                break;
                case 'y':
                        year = (year - 3) % 360;   // 3 degrees per frame
                        moon = (moon - 15) % 360;  // Moon Earth bhovati fast firto (12x year)
                break;
                case 'M':
                        moon = (moon + 15) % 360;  // 15 degrees per key press
                break;
                case 'm':
                        moon = (moon - 15) % 360;  // 15 degrees per key press
                break;

                default:
                break;
            }
        break;

        case WM_CLOSE:
            // WM_DESTROY chya aadhi -- WM_CREATE madhey je occupy kelay te ithe free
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

int initialize(void)
{
    // function declarations
    void resize(int, int);
    void printGLInfo(void);     // sir, 2026-09-13 @ 01:34:13 : prototype ithe, resize chya khali

    // variable declarations
    PIXELFORMATDESCRIPTOR pfd;
    int iPixelFormatIndex;

    memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));

    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);  // n = short integer (i = int)
    pfd.nVersion = 1;                           // conventional : Microsoft ne 1 dyaycha sangitlay
    pfd.dwFlags = PFD_DRAW_TO_WINDOW |          // window var draw karaycha ahe (bitmap var nahi)
                  PFD_SUPPORT_OPENGL |          // asa pixel format de jo OpenGL support karel
                  PFD_DOUBLEBUFFER;             // double buffering -- faster ani more realistic
    pfd.iPixelType = PFD_TYPE_RGBA;             // Red, Green, Blue ani Alpha (transparency)
    pfd.cRedBits = 8;                           // c = count
    pfd.cGreenBits = 8;
    pfd.cBlueBits = 8;
    pfd.cAlphaBits = 8;                         // 8 choke battis = 32 bit pixel format
    pfd.cDepthBits = 32;

    ghdc = GetDC(ghwnd);
    if (ghdc == NULL)
    {
        return(-1);
    }

    iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
    if (iPixelFormatIndex == 0)
    {
        return(-2);
    }

    if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
    {
        return(-3);
    }

    ghrc = wglCreateContext(ghdc);
    if (ghrc == NULL)
    {
        return(-4);
    }

    if (wglMakeCurrent(ghdc, ghrc) == FALSE)
    {
        return(-5);
    }

    printGLInfo();

    glShadeModel(GL_SMOOTH);                            // rang detana (shading) SMOOTH de (02:22:44)
    glClearDepth(1.0f);                                 // depth buffer chya sagalya values 1.0 kar --
                                                        // pan karto to render() madhla glClear (02:23:44)
    glEnable(GL_DEPTH_TEST);                            // sagale 1 -- mag depth tharnar kashi? test enable kar (02:25:00)
    glDepthFunc(GL_LEQUAL);                             // KONTI test : Less than or EQUAL -- 1.0 chya
                                                        // pudhe je aahet tech pass (02:26:29 - 02:27:54)
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);  // perspective mule yenare artifacts (Tom & Jerry
                                                        // cha pipe) uttamatle uttam correct kar (02:29:28 - 02:31:46)

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // BLACK -- "Black background pahije ha! blue var ghaan disel" (03:36:14)

    quadric = gluNewQuadric();   // gluNewQuadric() hi GLU madhey sphere draw karayla lagte. Hi pointer yaat save karun thevli

    resize(WIN_WIDTH, WIN_HEIGHT);

    return(0);
}

void printGLInfo(void)
{
    fprintf(gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));       // AMD / Intel / Nvidia
    fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));   // SAGALYAT MAHATVACHI -- driver chi identity (01:38:03)
    fprintf(gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
}

void resize(int width, int height)
{
    // code
    if (height <= 0)
        height = 1;
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

void render(void)
{
    // code
    // color ani depth donhi buffers clear kar -- depth glClearDepth() chya 1.0f ne
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(0.0f, 0.0f, 5.0f,   // eye / camera position
              0.0f, 0.0f, 0.0f,   // center / look at point
              0.0f, 1.0f, 0.0f);  // up vector

    glPushMatrix();   // push the current matrix stack
    // ha ka kela ?? -->
    // lookat chya matric la push kela mhnje llookat chya matrix la parat yaychay
    // pudhe translate ani rotate kelya nantar hi matrix parat restore karaychi ahe

    // ---------------------- SUN ----------------------
    //butification call - rotate - 90d
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);   // rotate about x-axis
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);   // polygon fill mode
    glColor3f(1.0f, 1.0f, 0.0f);   // yellow color
    gluSphere(quadric, 0.75f, 30, 30);   // radius, slices, stacks
                                         // ------, slices = vertical glu specification official lib nusar nusar
                                         // jo sphere kela ahe to slices ani stacks ne banla aahe
                                         // stack mhanje aadvya chaktya
    glPopMatrix();    // pop the current matrix stack

    // ---------------------- EARTH ----------------------
    glPushMatrix();   // push the current matrix stack
    // adhi rotate karaycha, mag translate karaycha, mhanje ch ti revolve karte
    glRotatef((GLfloat)year, 0.0f, 1.0f, 0.0f);   // rotate about y-axis
    glTranslatef(1.5f, 0.0f, 0.0f);               // translate along x-axis

    // Earth chya CENTER cha matrix push -- Moon la ithunach suru karaycha aahe,
    // Earth chya swatahabhovati firnyacha (day) Moon var parinaam nako
    glPushMatrix();
    // he butificaiton sathi ahe
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);   // rotate about x-axis
    glRotatef((GLfloat)day, 0.0f, 0.0f, 1.0f);    // rotate about sphere's own z-axis (aapla y)
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);   // polygon line mode
    glColor3f(0.4f, 0.9f, 1.0f);   // light blue color
    gluSphere(quadric, 0.25f, 20, 20);  // radius, slices, stacks
    glPopMatrix();    // parat Earth chya center la

    // ---------------------- MOON ----------------------
    // Earth sarkhach : adhi rotate, mag translate -- pan aata Earth bhovati
    glRotatef((GLfloat)moon, 0.0f, 1.0f, 0.0f);   // Earth bhovati revolve (y-axis)
    glTranslatef(0.5f, 0.0f, 0.0f);               // Earth pasun antar (orbit radius)
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);           // butification -- pole ubha
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);    // Moon bhariv
    glColor3f(0.8f, 0.8f, 0.8f);                  // grey color
    gluSphere(quadric, 0.08f, 15, 15);            // Earth peksha chhota
    glPopMatrix();    // parat lookAt la


    SwapBuffers(ghdc);   // last line, always
}

void update(void)
{
    // code
    // animation lagli tar ithe -- game loop pratyek frame la call karto
}

void uninitialize(void)
{
    // function declarations
    void toggleFullScreen(void);

    // code
    // if exiting in full screen, first restore and then proceed
    if (bFullScreen == TRUE)
    {
        toggleFullScreen();
        bFullScreen = FALSE;
    }

    // Jya kramane tayar kela tyachya ULTYA kramane destroy karat jaaycha.
    // (construction order  <->  destruction order)

    // first check the current context and if it is, then unmake it
    if (wglGetCurrentContext() == ghrc)
    {
        // donhi parameter NULL dene mhanjech unmake karne
        wglMakeCurrent(NULL, NULL);
    }

    // now destroy the rendering context
    if (ghrc)
    {
        wglDeleteContext(ghrc);
        ghrc = NULL;       // bhaanda swachchha
    }

    // release the device context
    if (ghdc)
    {
        ReleaseDC(ghwnd, ghdc);
        ghdc = NULL;
    }

    if (quadric)
    {
        gluDeleteQuadric(quadric);
        quadric = NULL;
    }

    // destroy window
    if (ghwnd)
    {
        DestroyWindow(ghwnd);
        ghwnd = NULL;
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
