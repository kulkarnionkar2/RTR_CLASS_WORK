// header file for windows API functions
#include <Windows.h>
#include <stdio.h>      // for fopen(), fprintf(), fclose()
#include <stdlib.h>     // for exit()

// OpenGL related header files
// gl = directory (small case), GL.h = file (capital). Forward slash vaparaycha
// karan to Windows, Linux ani Mac tinhi thikani chalto.
#include <gl/gl.h>
#include <gl/glu.h>     // GLU = OpenGL Utility

// atta banavleli local header file, "" vapartat jeva local madhey aste file
#include "OGL.h"

// link with OpenGL import library
// Hi line ek niyam bandhun dete : "opengl32.lib navachya import library shi
// mala link kar". Ha preprocessor ahe mhanun shevti semicolon karaycha nahi.
// Dusri paddhat mhanje build.bat madhey linker la opengl32.lib dene.
// Convention : user32.lib ani gdi32.lib linker command madhey, baakichya
// libraries on your wish.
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

// Rotation angles in degrees -- sir, 2026-09-12 @ 03:21:33 : "globally don angle declare
// karayla lagtil" -- ek triangle sathi, ek rectangle sathi. DELIBERATELY 0.0f (03:11:19).
// GLfloat, float nahi -- "OpenGL favours OpenGL types" (03:34:26).
// Sir, 2026-09-13 @ 02:17:58 - 02:18:25 : angleTriangle -> anglePyramid, angleRectangle -> angleCube.
GLfloat anglePyramid = 0.0f;
GLfloat angleCube = 0.0f;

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

    // code
    // WNDCLASSEX la jasa memset kela hota tasach ithe PIXELFORMATDESCRIPTOR la.
    // (Win32 madhey yala parallel jaanara ZeroMemory() pan ahe -- don parameter --
    //  pan memset() sagalikade portable ahe mhanun to.)
    memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));

    // initialization of PIXELFORMATDESCRIPTOR structure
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
    // Depth-related change 1 (sir, 2026-09-13 @ 02:19:24 - 02:20:35) : depth bits.
    // "Mazi depth 2^32 ahe" -- Z cha vapar depth mhanun karayla aadhi depth ENABLE pahije (02:17:22).
    pfd.cDepthBits = 32;

    // STEP 1 : Ask OS to give it's pixel format to match rendering requirements.
    //          This will require Device Context too.
    // BeginPaint() fakta WM_PAINT madhey vaparaycha asto. WM_PAINT chya baaher
    // DC pahije asel tar GetDC() is the right choice.
    ghdc = GetDC(ghwnd);
    if (ghdc == NULL)
    {
        return(-1);
    }

    // STEP 2 : Choose and select that OS given pixel format.
    // OS kade bharpur pixel format astat. Aapan pfd madhey bharlela specific
    // format dila ki tyala match honarya format cha index milto.
    iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
    // ATISHAY MAHATVACHA : ha index ONE BASED ahe, ZERO BASED nahiye.
    // Rather 0 return hone mhanjech ChoosePixelFormat() fail zala.
    if (iPixelFormatIndex == 0)
    {
        return(-2);
    }

    if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
    {
        return(-3);
    }

    // STEP 3 : Use bridging API to create rendering context according to above
    //          pixel format. WGL = Windows Graphics Library, which is the
    //          bridging API between OS / OS SDK and OpenGL.
    ghrc = wglCreateContext(ghdc);
    if (ghrc == NULL)
    {
        return(-4);
    }

    // STEP 4 : Make that rendering context as the current context for further
    //          rendering. Aatapparyant ghdc current hoti (retained mode). Aata
    //          to charge ghrc la dyaycha -- no more WM_PAINT.
    if (wglMakeCurrent(ghdc, ghrc) == FALSE)
    {
        return(-5);
    }

    // print OpenGL info
    // Sir, 2026-09-13 @ 01:35:05 - 01:36:45 : shevatcha bridging (WGL) call sampla, pahilya
    // OpenGL call (glClearColor) chya VARTI -- ithech OpenGL "suru" hoto.
    printGLInfo();

    // enable depth
    // Depth-related change 2 (sir, 2026-09-13 @ 02:20:35 - 02:32:05) : 5 functions, glClearColor
    // chya VARTI ani printGLInfo chya KHALI. Depth enable kela ki Z yeto ani Z mule ARTIFACTS
    // yetat ("apekshit nasnara disne", 02:22:08); pahila ani shevatcha call te kami kartat.
    glShadeModel(GL_SMOOTH);                            // rang detana (shading) SMOOTH de (02:22:44)
    glClearDepth(1.0f);                                 // depth buffer chya sagalya values 1.0 kar --
                                                        // pan karto to render() madhla glClear (02:23:44)
    glEnable(GL_DEPTH_TEST);                            // sagale 1 -- mag depth tharnar kashi? test enable kar (02:25:00)
    glDepthFunc(GL_LEQUAL);                             // KONTI test : Less than or EQUAL -- 1.0 chya
                                                        // pudhe je aahet tech pass (02:26:29 - 02:27:54)
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);  // perspective mule yenare artifacts (Tom & Jerry
                                                        // cha pipe) uttamatle uttam correct kar (02:29:28 - 02:31:46)

    // STEP 5 : Start rendering API -- ithun pudhe OpenGL cha code

    // choose screen clearing color as blue
    // He fakta color NIVADTE, screen blue KARAT nahi -- karnara glClear() ahe.
    // Range 0.0f te 1.0f ahe (RGB macro chi 0 te 255 nahi), mhanun float.
    // Chotha parameter alpha = 1.0f mhanje to nila rang aparadarshak (opaque).
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // BLACK -- "Black background pahije ha! blue var ghaan disel" (03:36:14)

    // warm-up resize call
    // Tradition ahe ki window disalya disalya ek resize la call jaava. Prtyek
    // resize nantar WM_PAINT la call jato ani aaplyala WM_PAINT nako ahe, pan
    // aaplya rendering la matra call jaayla pahije.
    resize(WIN_WIDTH, WIN_HEIGHT);

    return(0);
}

void printGLInfo(void)
{
    // code
    // Sir, 2026-09-13 @ 01:28:09 - 01:38:53 : teen lini. glGetString() = "OpenGL, mala string de".
    // FFP madhey ya 3 goshti; PP la ajun 2 add hotil -- GLSL version ani extensions chi loop
    // (extensions GLEW init shivay enable hot nahit, 00:07:33). Output Log.txt madhey,
    // "Program started" ani "Program terminated" chya madhey (01:37:16).
    fprintf(gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));       // AMD / Intel / Nvidia
    fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));   // SAGALYAT MAHATVACHI -- driver chi identity (01:38:03)
    fprintf(gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
}

void resize(int width, int height)
{
    // code
    // In future while calculating perspective there is width / height, so that
    // height should not be zero to avoid infinity (undefined).
    if (height <= 0)
        height = 1;

    // Viewport mhanje jithun dole baghtat te -- binocular cha chaukon. Tyacha
    // left top window chya left top shi, width window chya width shi ani
    // height window chya height shi match karaychi.
    // width ani height he nusate integer nahiyet, mhanun GLsizei ne typecast --
    // OpenGL ne tharavlelya integer chya size la typecast kar.
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    //------------------------------- PERSPECTIVE PROJECTION -------------------------------
    // gluPerspective() current matrix la multiply karto, mhanun aadhi PROJECTION matrix
    // select karun ti identity karaychi. He rahil tar perspective MODELVIEW madhey jato
    // ani render() madhla glLoadIdentity() to pusun takto -- mag projection identity rahato
    // (default -1 te 1 cha box) ani triangle purna screen bharto.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // perspective projection jasa dista tasa dista, pan OpenGL madhey perspective projection tayar karaychi
    gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
    // FOVy = 45.0f hi default ahe, pan tumhi 30.0f, 60.0f, 90.0f pan vaparushakta. fild of viiew Y | ha dolyacha angle ahe UBHA
    // aspect ratio = width / height | near plane = 0.1f | far plane = 100.0f | seperatly typecast karaycha mhanun GLfloat vaparla. Near plane ani far plane hi dolyacha distance ahe, jya distance varun OpenGL dolya madhey baghata yet nahi. Near plane = 0.1f mhanjech 10cm distance varun baghata yet nahi. Far plane = 100.0f mhanjech 100m distance varun baghata yet nahi.
    // 0.1f hi standard value ahe | badalayla harkat nahi | dolyala chikatlela chaukon mhanje ha
    // 100.0f hi standard value ahe | badalayla harkat nahi | dolyala motha chaukon mhanje lambcha.
    // (Ithe glMatrixMode(GL_MODELVIEW) lagat NAHI -- render() swataha aadhi GL_MODELVIEW
    //  select karto ani mag glLoadIdentity() karto; sir ne resize() madhey he dictate kela navhta.)
}

void render(void)
{
    // code
    // Sir, 2026-09-13 @ 02:32:21 - 02:33:42 : color buffer clear color ne, depth buffer
    // glClearDepth() ne dilelya 1.0f ne -- donhi ithe, ekach call madhey.
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // PYRAMID
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(-1.5f, 0.0f, -6.0f);
    // spin = y, tasach (02:38:11)
    glRotatef(anglePyramid, 0.0f, 1.0f, 0.0f);

    // 4 triangles -> GL_TRIANGLES tasach (02:38:36). Bottom kadhach nahi -- spin madhey
    // to disatach nahi (02:50:27). 12 glColor3f + 12 glVertex3f (02:51:07).
    // Apex sagalikade RED. Rang chi CONTINUITY sathi : front RGB, right RBG, back RGB,
    // left RBG -- maagchya face cha right bottom = ya face cha left bottom, tyacha rang
    // continue vhayla pahije, nahitar discontinuity disate (02:43:10 - 02:46:13).
    // Z : front la +1, back la -1 (01:52:25); apex la Z nahich (02:41:04).
    glBegin(GL_TRIANGLES);
    // front face
    glColor3f(1.0f, 0.0f, 0.0f);      // RED
    glVertex3f( 0.0f,  1.0f,  0.0f);  // apex
    glColor3f(0.0f, 1.0f, 0.0f);      // GREEN
    glVertex3f(-1.0f, -1.0f,  1.0f);  // left bottom
    glColor3f(0.0f, 0.0f, 1.0f);      // BLUE
    glVertex3f( 1.0f, -1.0f,  1.0f);  // right bottom
    // right face  (cube firavaycha nahi -- right la CHALAT jaaycha, 01:52:57)
    glColor3f(1.0f, 0.0f, 0.0f);      // RED
    glVertex3f( 0.0f,  1.0f,  0.0f);  // apex
    glColor3f(0.0f, 0.0f, 1.0f);      // BLUE  -- front chya right bottom cha rang continue
    glVertex3f( 1.0f, -1.0f,  1.0f);  // left bottom  = front cha right bottom
    glColor3f(0.0f, 1.0f, 0.0f);      // GREEN
    glVertex3f( 1.0f, -1.0f, -1.0f);  // right bottom -- maage, Z -1 (02:42:22)
    // back face
    glColor3f(1.0f, 0.0f, 0.0f);      // RED
    glVertex3f( 0.0f,  1.0f,  0.0f);  // apex
    glColor3f(0.0f, 1.0f, 0.0f);      // GREEN -- right chya right bottom cha rang continue
    glVertex3f( 1.0f, -1.0f, -1.0f);  // left bottom  = right cha right bottom (02:45:00)
    glColor3f(0.0f, 0.0f, 1.0f);      // BLUE
    glVertex3f(-1.0f, -1.0f, -1.0f);  // right bottom
    // left face
    glColor3f(1.0f, 0.0f, 0.0f);      // RED
    glVertex3f( 0.0f,  1.0f,  0.0f);  // apex
    glColor3f(0.0f, 0.0f, 1.0f);      // BLUE  -- back chya right bottom cha rang continue
    glVertex3f(-1.0f, -1.0f, -1.0f);  // left bottom  = back cha right bottom
    glColor3f(0.0f, 1.0f, 0.0f);      // GREEN -- ani ha front chya left bottom shi milto
    glVertex3f(-1.0f, -1.0f,  1.0f);  // right bottom = front cha left bottom
    glEnd();

    // CUBE
    glMatrixMode(GL_MODELVIEW);   // optional -- CTM aadhich hatat (02:52:59)
    glLoadIdentity();             // MUST
    glTranslatef(1.5f, 0.0f, -6.0f);
    // Cube pyramid peksha kinchit motha disto -> sagalya baajunni 0.75 kar : "1 rupayache
    // 12 aane" (02:55:28 - 02:57:03). Translate chya NANTAR, rotate chya AADHI --
    // "matrix multiplication is non-commutative and hence transformation must be done
    // in order" : translate, scale, rotate (03:05:32 - 03:08:29).
    glScalef(0.75f, 0.75f, 0.75f);
    // triaxial rotation -- tinhi axis la 1.0f, cube "asa asa asa" firto (02:53:38 - 02:54:56)
    glRotatef(angleCube, 1.0f, 1.0f, 1.0f);

    // 6 surfaces, per surface EKACH rang -> 6 glColor3f, 24 glVertex3f (02:48:21 - 02:52:09).
    // Sir ne rang muddam badlale : Front R, Right G, Back B, Left C, Top M, Bottom Y (02:49:08).
    // Coordinates cha sadha logic (02:01:06) : right side sagale x+, left x-, top y+,
    // bottom y-, front z+, back z-. Pratyek face anti-clockwise : RT, LT, LB, RB (01:47:24).
    glBegin(GL_QUADS);
    // front face -- RED
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f( 1.0f,  1.0f,  1.0f);  // right top
    glVertex3f(-1.0f,  1.0f,  1.0f);  // left top
    glVertex3f(-1.0f, -1.0f,  1.0f);  // left bottom
    glVertex3f( 1.0f, -1.0f,  1.0f);  // right bottom
    // right face -- GREEN  (right la chalat jaa, x sagale +1, 01:53:29 - 01:55:43)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f( 1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f,  1.0f,  1.0f);
    glVertex3f( 1.0f, -1.0f,  1.0f);
    glVertex3f( 1.0f, -1.0f, -1.0f);
    // back face -- BLUE  (maage jaa, z sagale -1, 01:55:43 - 01:57:31)
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    // left face -- CYAN  (left la jaa, x sagale -1, 01:57:31 - 01:59:25)
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex3f(-1.0f,  1.0f,  1.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f,  1.0f);
    // top face -- MAGENTA  ("Spider-Man sarkhe varti basla ahat", y sagale +1, 01:59:25)
    glColor3f(1.0f, 0.0f, 1.0f);
    glVertex3f( 1.0f,  1.0f, -1.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);
    glVertex3f(-1.0f,  1.0f,  1.0f);
    glVertex3f( 1.0f,  1.0f,  1.0f);
    // bottom face -- YELLOW  ("Spider-Man sarkhe khalun chikatla ahat", y sagale -1)
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3f( 1.0f, -1.0f,  1.0f);
    glVertex3f(-1.0f, -1.0f,  1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f( 1.0f, -1.0f, -1.0f);
    glEnd();

    SwapBuffers(ghdc);   // last line, always
}

void update(void)
{
    // code
    // Sir @ 03:22:49 : aatapariyant ek block hota, aata don -- ek triangle cha, ek rectangle cha.
    // Game loop render() barobar yala pratyek frame la call karto (03:32:13).
    // Sir @ 02:55:12 : jithe jithe angleTriangle tithe anglePyramid, angleRectangle tithe angleCube. Bas.
    anglePyramid = anglePyramid + 1.0f;
    if (anglePyramid >= 360.0f)
        anglePyramid = anglePyramid - 360.0f;

    angleCube = angleCube + 1.0f;
    if (angleCube >= 360.0f)
        angleCube = angleCube - 360.0f;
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
