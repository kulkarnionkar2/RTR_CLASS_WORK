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

GLUquadric *quadric = NULL;      // GLU madhey sphere draw karayla hi pointer lagte

// light related variables <<-------------------------------------------------------------------------------------------------------------------------------------------
// Sir, 2026-12-12 : 3 moving lights on 1 steady sphere. Light 0 = red, light 1 = green,
// light 2 = blue -- "RGB 012" (01:27:43). Single white light chya jagi he 3 light.

BOOL bLight = FALSE;             // by default light is OFF

// Red light
GLfloat lightAmbient0[] = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat lightDiffuse0[] = {1.0f, 0.0f, 0.0f, 1.0f};    // red
GLfloat lightSpecular0[] = {1.0f, 0.0f, 0.0f, 1.0f};   // specular diffuse sarkhach -- tinhi light madhey (01:29:33)
// "pudhchi line atishay carefully" : tinhi 0 -- light centrally. Shevatcha 1 -> positional
// light, directional nahi (01:29:52 - 01:30:43)
GLfloat lightPosition0[] = {0.0f, 0.0f, 0.0f, 1.0f};

// Green light
GLfloat lightAmbient1[] = {0.0f, 0.0f, 0.0f, 1.0f};    // ambient kaalach
GLfloat lightDiffuse1[] = {0.0f, 1.0f, 0.0f, 1.0f};    // green
GLfloat lightSpecular1[] = {0.0f, 1.0f, 0.0f, 1.0f};
GLfloat lightPosition1[] = {0.0f, 0.0f, 0.0f, 1.0f};   // tinhi light chi position 0 -- tithun rotate suru (01:32:11)

// Blue light
GLfloat lightAmbient2[] = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat lightDiffuse2[] = {0.0f, 0.0f, 1.0f, 1.0f};    // blue
GLfloat lightSpecular2[] = {0.0f, 0.0f, 1.0f, 1.0f};   // specular is as equal as diffuse
GLfloat lightPosition2[] = {0.0f, 0.0f, 0.0f, 1.0f};

// material related variables
// White material
// so all three lights will be visible on it separately (01:34:27 - 01:34:42)
// Sphere ekach -- mhanun material pan ekach, materialAmbient0/1/2 nahi (01:34:42)
GLfloat materialAmbient[] = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat materialDiffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};    // white
GLfloat materialSpecular[] = {1.0f, 1.0f, 1.0f, 1.0f};
GLfloat materialShininess[] = {128.0f};                 // "maagchya veleli 128 mhatla tar ithehi 128" (01:36:09)

// angle of rotation of 3 lights -- ek X bhovati, ek Y bhovati, ek Z bhovati firnar (01:36:50 - 01:38:07)
GLfloat angleLight0 = 0.0f;      // light 0 cha
GLfloat angleLight1 = 0.0f;      // light 1 cha
GLfloat angleLight2 = 0.0f;      // light 2 cha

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

                case 'L':
                case 'l':
                    if (bLight == FALSE)
                    {
                        bLight = TRUE;
                        glEnable(GL_LIGHTING);
                    }
                    else
                    {
                        bLight = FALSE;
                        glDisable(GL_LIGHTING);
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

    // DEPTH CHANGE 1 of 3 (sir, 2026-10-10 @ 02:35:32) : pixel format
    // attribute madhey depth bits taakaychya.
    //
    // NOTE : 2026-10-10 la sir ne "24" mhatla, PAN tyach velela "he tumcha mi
    // pyramid madhey ghetlela aahe" asa pan mhatla (02:32:47) -- ani pyramid
    // madhey 32 aahe (2026-09-13 @ 02:19:24, "mazi depth 2^32 aahe").
    // Tree bharatlya consistency sathi 32 thevla. 24 havet tar badlaa.
    pfd.cDepthBits = 32;
    pfd.cAlphaBits = 8;                         // 8 choke battis = 32 bit pixel format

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

    // STEP 5 : Start rendering API -- ithun pudhe OpenGL cha code

    // choose screen clearing color as blue
    // He fakta color NIVADTE, screen blue KARAT nahi -- karnara glClear() ahe.
    // Range 0.0f te 1.0f ahe (RGB macro chi 0 te 255 nahi), mhanun float.
    // Chotha parameter alpha = 1.0f mhanje to nila rang aparadarshak (opaque).
    // DEPTH CHANGE 2 of 3 (sir, 2026-10-10 @ 02:35:52, punha 03:02:47) :
    // glClearColor chya AADHI he 5 function.
    glShadeModel(GL_SMOOTH);                            // shading SMOOTH de
    glClearDepth(1.0f);                                 // depth buffer chya sagalya
                                                        // values 1.0 kar
    glEnable(GL_DEPTH_TEST);                            // sagale 1 -- mag depth
                                                        // tharnar kashi? test enable kar
    glDepthFunc(GL_LEQUAL);                             // KONTI test : Less than or EQUAL
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);  // perspective mule yenare
                                                        // artifacts correct kar
                                                        //
    // (glHint che 2 argument sir ne 2026-10-10 la DICTATE kele nahit -- to
    //  phakta "GL hint ani smooth tya smooth sathi" mhanala (02:36:23). He
    //  argument 2026-09-13 chya pyramid madhun carry forward kelet.)

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // BLACK -- "Black background pahije ha! blue var ghaan disel" (03:36:14)

    // set properties of light 0
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse0);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular0);
    // GL_POSITION ithe NAHI -- position badalte (update hote), mhanun ti display / draw /
    // render madhey. Initialize ekdach call hota (01:41:10 - 01:41:37)
    glEnable(GL_LIGHT0);

    // set properties of light 1
    glLightfv(GL_LIGHT1, GL_AMBIENT, lightAmbient1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, lightDiffuse1);
    glLightfv(GL_LIGHT1, GL_SPECULAR, lightSpecular1);
    glEnable(GL_LIGHT1);

    // set properties of light 2
    glLightfv(GL_LIGHT2, GL_AMBIENT, lightAmbient2);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, lightDiffuse2);
    glLightfv(GL_LIGHT2, GL_SPECULAR, lightSpecular2);
    glEnable(GL_LIGHT2);

    // setting properties of material
    // GL_FRONT : sphere sthir ahe, back generally animation chya veleli (01:43:08)
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    glMaterialfv(GL_FRONT, GL_SHININESS, materialShininess);

    quadric = gluNewQuadric();   // gluNewQuadric() hi GLU madhey sphere draw karayla lagte. Hi pointer yaat save karun thevli
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);   // polygon fill mode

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
    
}

void render(void)
{
    // DEPTH CHANGE 3 of 3 (sir, 2026-10-10 @ 02:36:23) : GL_COLOR_BUFFER_BIT
    // chya pudhe bar ani GL_DEPTH_BUFFER_BIT.
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // push 1 : light 0 pasun nighnar, firnar ani parat 0 la yenar -- mhanun identity
    // save karaychi (sir, 2026-12-12 @ 01:45:54 - 01:46:23)
    glPushMatrix();

    // Sir cha walk, 2026-09-06 @ 02:19:32 - 02:21:18 : translate nasel tar andhar (triangle
    // z = 0 la, mhanje near 0.1 chya hi alikade). -1 -> "angavar aalay", kapla jato;
    // -2 -> ajun kapla jato; -3 (kinva -3.5 / -4, tumchya aavdi pramane) -> purna disto.
    // Right-hand rule : screen chya aat = -z.
    glTranslatef(0.0f, 0.0f, -3.0f); // dolyapasun 3 unit aat dhakal
    // Sir (01:46:38 - 01:48:10) : translate chya jagi gluLookAt pan chalel, fakta ulta --
    // translate la -3 tar look at la +3 (model view duality) :
    // gluLookAt(0.0f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    // Optional -- "translate vapru naka asa kahi nahi, bindaas vapra".

    // push 2 : translate la pan parat yaycha ahe (01:48:10 - 01:48:33)
    glPushMatrix();

    // red light
    // Lihitana varun khali : aadhi rotate, mag position cha element, mag glLightfv.
    // Position aadhi badalli pahije, mag property set (01:49:46 - 01:50:19, 01:53:10)
    glRotatef(angleLight0, 1.0f, 0.0f, 0.0f);   // X-axis rotation
    // As it is doing X-axis rotation, X will not change. We can change Y or Z,
    // here we are deciding to change Y. 1 is Y. (01:59:01 - 01:59:29)
    lightPosition0[1] = angleLight0;
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition0);
    // Sir ne aadhi ithe push mhatla, mag "ithe push nahi, pop pahije" asa correct kela
    // (02:01:11 - 02:02:30) -- parat translate la yaycha
    glPopMatrix();

    glPushMatrix();
    // green light
    glRotatef(angleLight1, 0.0f, 1.0f, 0.0f);   // Y-axis rotation
    // As we are doing Y rotation. In Y rotation Y never changes, changes X or Z.
    // We can choose any of them. Here we are choosing Z. 2 is Z. (01:59:29 - 01:59:49)
    lightPosition1[2] = angleLight1;
    glLightfv(GL_LIGHT1, GL_POSITION, lightPosition1);
    glPopMatrix();

    glPushMatrix();
    // blue light
    glRotatef(angleLight2, 0.0f, 0.0f, 1.0f);   // Z-axis rotation
    // In Z rotation Z will not change, change will be X and Y. Out of these 2 we are
    // choosing X because Y is already used for red light, Z is already used for green
    // light. Only 1 is remaining : X. 0 is X. (01:59:49 - 02:00:17)
    lightPosition2[0] = angleLight2;
    glLightfv(GL_LIGHT2, GL_POSITION, lightPosition2);
    glPopMatrix();

    // SPHERE
    // color dila nahi tar OpenGL default color = white (1.0f, 1.0f, 1.0f) ahe.
    // jo ki asa lihitat : glColor3f(1.0f, 1.0f, 1.0f); -- ha default color ahe.
    // Sir : 30-30 kinva 50-50, maagchya veleli je hota te -- 50-50 (02:06:23 - 02:06:56)
    gluSphere(quadric, 0.2f, 50, 50);   // radius, slices, stacks

    // ha pop load identity chya push 1 cha. Baaki sagale push pop, push pop, push pop
    // match hotat ka check kara (02:06:56 - 02:07:29)
    glPopMatrix();

    SwapBuffers(ghdc);   // last line, always
}


void update(void)
{
    // code
    // Sir, 2026-12-12 @ 02:07:49 : tinhi angle ajun 0 ahet -- te update madhey halvayche.
    // Pratyek angle vadhvaycha, 360 paryant jaycha ani parat reset karaycha.

    // update angle light 0
    angleLight0 = angleLight0 + 0.02f;   // sir chi value 0.02f -- 0.01 / 0.03 "it's up to you" (02:08:28 - 02:08:57)
    if (angleLight0 >= 360.0f)
        angleLight0 = angleLight0 - 360.0f;   // direct 0 nahi -- 360 vaja kara, nahitar "hichki" yete. That's safe. (02:09:15 - 02:09:33)

    // angle light 1
    angleLight1 = angleLight1 + 0.02f;
    if (angleLight1 >= 360.0f)
        angleLight1 = angleLight1 - 360.0f;

    // angle light 2
    angleLight2 = angleLight2 + 0.02f;
    if (angleLight2 >= 360.0f)
        angleLight2 = angleLight2 - 360.0f;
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
