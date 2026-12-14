#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>

#include <gl/gl.h>
#include <gl/glu.h>

#include "OGL.h"

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

HWND ghwnd = NULL;
HDC ghdc = NULL;
HGLRC ghrc = NULL;
BOOL bFullScreen = FALSE;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;
FILE *gpFile = NULL;
BOOL bActiveWindow = FALSE;
BOOL bEscapeKeyIsPressed = FALSE;

GLUquadric *quadric = NULL;

BOOL bLight = FALSE;
GLfloat lightAmbient[] = {0.0f, 0.0f, 0.0f, 1.0f};  // white light
GLfloat lightDiffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};  // white light
GLfloat lightSpecular[] = {1.0f, 1.0f, 1.0f, 1.0f}; // white light
GLfloat lightPosition[] = {0.0f, 0.0f, 0.0f, 1.0f}; // light position last 1 shows it is positional light and not directional light

GLfloat light_Model_Ambient[] = {0.2f, 0.2f, 0.2f, 1.0f}; // ambient light model
GLfloat light_Model_Local_View[] = {0.0f}; // 0.0f means viewer is at infinity and 1.0f means viewer is local

GLfloat angle_for_x_rotation = 0.0f;
GLfloat angle_for_y_rotation = 0.0f;
GLfloat angle_for_z_rotation = 0.0f;
GLint key_pressed = 0;

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    int initialize(void);
    void render(void);
    void update(void);
    void uninitialize(void);

    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_OSK");
    BOOL bDone = FALSE;

    gpFile = fopen("Log.txt", "w");
    if (gpFile == NULL)
    {
        MessageBox(NULL, TEXT("Log File Can Not Be Created ... Exitting !!!"), TEXT("Error"), MB_OK);
        exit(0);
    }
    else
    {
        fprintf(gpFile, "Program Started Successfully ... [OSK]\n");
    }

    wndclass.cbSize = sizeof(WNDCLASSEX);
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

    int iscreenWidth = GetSystemMetrics(SM_CXSCREEN);
    int iscreenHeight = GetSystemMetrics(SM_CYSCREEN);

    hwnd = CreateWindowEx(WS_EX_APPWINDOW,
        szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW |
        WS_CLIPCHILDREN |
        WS_CLIPSIBLINGS |
        WS_VISIBLE,
        iscreenWidth / 2 - WIN_WIDTH / 2,
        iscreenHeight / 2 - WIN_HEIGHT / 2,
        WIN_WIDTH,
        WIN_HEIGHT,
        NULL,
        NULL,
        hInstance,
        NULL);

    ghwnd = hwnd;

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

    SetForegroundWindow(hwnd);

    SetFocus(hwnd);

    while (bDone == FALSE)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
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
            if (bActiveWindow == TRUE)
            {
                if (bEscapeKeyIsPressed == TRUE)
                {
                    bDone = TRUE;
                }

                render();

                update();
            }
        }
    }

    uninitialize();

    return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    void resize(int, int);
    int initialize(void);
    void toggleFullScreen(void);
    void uninitialize(void);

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
                
                case 'X':
                case 'x':
                    //reset the angle of rotation along x-axis to 0.0f
                    angle_for_x_rotation = 0.0f;
                    key_pressed = 1;
                break;
                
                case 'Y':
                case 'y':
                    //reset the angle of rotation along y-axis to 0.0f
                    angle_for_y_rotation = 0.0f;
                    key_pressed = 2;
                break;

                case 'Z':
                case 'z':
                    //reset the angle of rotation along z-axis to 0.0f
                    angle_for_z_rotation = 0.0f;
                    key_pressed = 3;
                break;

                default:
                break;
            }
        break;

        case WM_CLOSE:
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
    MONITORINFO mi;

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
                    dwStyle & ~WS_OVERLAPPEDWINDOW);

                SetWindowPos(ghwnd,
                    HWND_TOP,
                    mi.rcMonitor.left,
                    mi.rcMonitor.top,
                    mi.rcMonitor.right - mi.rcMonitor.left,
                    mi.rcMonitor.bottom - mi.rcMonitor.top,
                    SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        }

        ShowCursor(FALSE);
    }
    else
    {
        SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);

        SetWindowPlacement(ghwnd, &wpPrev);

        SetWindowPos(ghwnd,
            HWND_TOP,
            0,
            0,
            0,
            0,
            SWP_NOMOVE |
            SWP_NOSIZE |
            SWP_NOOWNERZORDER |
            SWP_NOZORDER |
            SWP_FRAMECHANGED);

        ShowCursor(TRUE);
    }
}

int initialize(void)
{
    void resize(int, int);
    void printGLInfo(void);

    PIXELFORMATDESCRIPTOR pfd;
    int iPixelFormatIndex;

    memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));

    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW |
                  PFD_SUPPORT_OPENGL |
                  PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cRedBits = 8;
    pfd.cGreenBits = 8;
    pfd.cBlueBits = 8;

    pfd.cDepthBits = 32;
    pfd.cAlphaBits = 8;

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

    glShadeModel(GL_SMOOTH);
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

    glClearColor(0.25f, 0.25f, 0.25f, 1.0f); // dark gray background

    glEnable(GL_AUTO_NORMAL); // automatic normal generate kar, aaplya normals la fall back or preference deta
    glEnable(GL_NORMALIZE); // automatic normal normalization kar

    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, light_Model_Ambient);
    glLightModelfv(GL_LIGHT_MODEL_LOCAL_VIEWER, light_Model_Local_View);
    glEnable(GL_LIGHT0);

    // glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // glMaterialfv(GL_FRONT, GL_SHININESS, materialShininess);

    quadric = gluNewQuadric();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    resize(WIN_WIDTH, WIN_HEIGHT);

    return(0);
}

void printGLInfo(void)
{
    fprintf(gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));
    fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
    fprintf(gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
}

void resize(int width, int height)
{
    if (height <= 0)
        height = 1;

    glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // since this is not perspective and it is orthographic projection, we will use glOrtho instead of gluPerspective
    // gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
    // sphere ch distortion hou naye mhanun ortho projection use karaycha ahe
    // ortho cha artha fix geometry cha kelela asto
    // perspective kela asta tar barrel distortion hote left right upper and lower spheres

    // ortho projection 
    // mark kilguard che aakde aahet
    if (width <= height)
    {
        glOrtho(0.0f, 15.5f,
            0.0f * (GLfloat)height / (GLfloat)width, // bottom (although it will result in 0)
            15.5f * (GLfloat)height / (GLfloat)width, // top
            -10.0f, 10.0f);
    }
    else
    {
        glOrtho(0.0f * (GLfloat)width / (GLfloat)height, // left (although it will result in 0)
            15.5f * (GLfloat)width / (GLfloat)height, // right
            0.0f, 15.5f,
            -10.0f, 10.0f);
    }
}

void render(void)
{
    // function declarations
    void draw24Spheres(void);
    // code
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    //====>
    if (key_pressed == 1) // x axis rotation
    {
        glRotatef(angle_for_x_rotation, 1.0f, 0.0f, 0.0f); // rotate around x-axis
        lightPosition[1] = angle_for_x_rotation; // update light position along y-axis based on x-axis rotation
    }
    else if (key_pressed == 2) // y axis rotation
    {
        glRotatef(angle_for_y_rotation, 0.0f, 1.0f, 0.0f); // rotate around y-axis
        lightPosition[2] = angle_for_y_rotation; // update light position along z-axis based on y-axis rotation
    }
    else if (key_pressed == 3) // z axis rotation
    {
        glRotatef(angle_for_z_rotation, 0.0f, 0.0f, 1.0f); // rotate around z-axis
        lightPosition[0] = angle_for_z_rotation; // update light position along x-axis based on z-axis rotation
        // DIFFERENT FROM SIR -- changed 2026-12-14 : this line was lightPosition[2]. Sir dictated [0]
        // (2026-12-13 @ 01:28:14 - 01:28:34) : "Z rotation la Z badlat nahi; Y aadhich vaparla (red / X),
        // mhanun X urto -- X mhanje 0". [2] thevla tar Z adhi dabla ki light (0, 0, angle) var rahto ani
        // Z bhovati firat nahi.
    }
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    // before dwaqring spheree hence again loadidentity ----- needs 
    glLoadIdentity();
    // DRAW 24 SPHERES
    draw24Spheres();
    
    // glTranslatef(0.0f, 0.0f, -3.0f); no bneed
    // gluSphere(quadric, 0.2f, 50, 50);no bneed

    SwapBuffers(ghdc);
}

void draw24Spheres(void)
{
    // variable declaratiobns
    GLfloat materialAmbient[4];
    GLfloat materialDiffuse[4];
    GLfloat materialSpecular[4];
    GLfloat materialShininess;
    // code
    // FIRST SPHERE ON FIRST COLUMN & FIRST ROW || EMERALD
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.0215f;
    materialAmbient[1] = 0.1745f;
    materialAmbient[2] = 0.0215f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.07568f;
    materialDiffuse[1] = 0.61424f;
    materialDiffuse[2] = 0.07568f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.633f;
    materialSpecular[1] = 0.727811f;
    materialSpecular[2] = 0.633f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.6 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);
    // DRAW EMERALD SPHERE
    glLoadIdentity();
    glTranslatef(1.5f, 14.0f, 0.0f); // he aakde ale ahet -->
    gluSphere(quadric, 1.0f, 30, 30); // 1.0f is radius, 30 is slices, 30 is stacks
    
    // SECOND SPHERE ON FIRST COLUMN & SECOND ROW || JADE
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.135f;
    materialAmbient[1] = 0.2225f;
    materialAmbient[2] = 0.1575f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.54f;
    materialDiffuse[1] = 0.89f;
    materialDiffuse[2] = 0.63f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.316228f;
    materialSpecular[1] = 0.316228f;
    materialSpecular[2] = 0.316228f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.1 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);
    // DRAW JADE SPHERE
    glLoadIdentity();
    glTranslatef(1.5f, 11.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // THIRD SPHERE ON FIRST COLUMN & THIRD ROW || OBSIDIAN
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.05375f;
    materialAmbient[1] = 0.05f;
    materialAmbient[2] = 0.06625f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.18275f;
    materialDiffuse[1] = 0.17f;
    materialDiffuse[2] = 0.22525f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.332741f;
    materialSpecular[1] = 0.328634f;
    materialSpecular[2] = 0.346435f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.3 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);
    // DRAW OBSIDIAN SPHERE
    glLoadIdentity();
    glTranslatef(1.5f, 9.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // FOURTH SPHERE ON FIRST COLUMN & FOURTH ROW || PEARL
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.25f;
    materialAmbient[1] = 0.20725f;
    materialAmbient[2] = 0.20725f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 1.0f;
    materialDiffuse[1] = 0.829f;
    materialDiffuse[2] = 0.829f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.296648f;
    materialSpecular[1] = 0.296648f;
    materialSpecular[2] = 0.296648f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.088 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);
    // DRAW PEARL SPHERE
    glLoadIdentity();
    glTranslatef(1.5f, 6.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // FIFTH SPHERE ON FIRST COLUMN & FIFTH ROW || RUBY
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.1745f;
    materialAmbient[1] = 0.01175f;
    materialAmbient[2] = 0.01175f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.61424f;
    materialDiffuse[1] = 0.04136f;
    materialDiffuse[2] = 0.04136f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.727811f;
    materialSpecular[1] = 0.626959f;
    materialSpecular[2] = 0.626959f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.6 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);
    // DRAW RUBY SPHERE
    glLoadIdentity();
    glTranslatef(1.5f, 4.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // SIXTH SPHERE ON FIRST COLUMN & SIXTH ROW || TURQUOISE
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.1f;
    materialAmbient[1] = 0.18725f;
    materialAmbient[2] = 0.1745f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.396f;
    materialDiffuse[1] = 0.74151f;
    materialDiffuse[2] = 0.69102f;   // NOTE : group leaders' file (24Spheres.cpp.txt) madhey 0.74151 ahe. Sir ne hi value
                                     // dictate keli nahi; "Mark Kilgard-chya values" (02:04:18) -- Kilgard chi standard 0.69102
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.297254f;
    materialSpecular[1] = 0.30829f;
    materialSpecular[2] = 0.306678f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.1 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);
    // DRAW TURQUOISE SPHERE
    glLoadIdentity();
    glTranslatef(1.5f, 1.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // ===================== SECOND COLUMN || METALS =====================

    // FIRST SPHERE ON SECOND COLUMN & FIRST ROW || BRASS
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.329412f;
    materialAmbient[1] = 0.223529f;
    materialAmbient[2] = 0.027451f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.780392f;
    materialDiffuse[1] = 0.568627f;
    materialDiffuse[2] = 0.113725f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.992157f;
    materialSpecular[1] = 0.941176f;
    materialSpecular[2] = 0.807843f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.21794872 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW BRASS SPHERE
    glLoadIdentity();
    glTranslatef(7.5f, 14.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // SECOND SPHERE ON SECOND COLUMN & SECOND ROW || BRONZE
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.2125f;
    materialAmbient[1] = 0.1275f;
    materialAmbient[2] = 0.054f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.714f;
    materialDiffuse[1] = 0.4284f;
    materialDiffuse[2] = 0.18144f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.393548f;
    materialSpecular[1] = 0.271906f;
    materialSpecular[2] = 0.166721f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.2 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW BRONZE SPHERE
    glLoadIdentity();
    glTranslatef(7.5f, 11.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // THIRD SPHERE ON SECOND COLUMN & THIRD ROW || CHROME
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.25f;
    materialAmbient[1] = 0.25f;
    materialAmbient[2] = 0.25f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.4f;
    materialDiffuse[1] = 0.4f;
    materialDiffuse[2] = 0.4f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.774597f;
    materialSpecular[1] = 0.774597f;
    materialSpecular[2] = 0.774597f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.6 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW CHROME SPHERE
    glLoadIdentity();
    glTranslatef(7.5f, 9.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // FOURTH SPHERE ON SECOND COLUMN & FOURTH ROW || COPPER
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.19125f;
    materialAmbient[1] = 0.0735f;
    materialAmbient[2] = 0.0225f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.7038f;
    materialDiffuse[1] = 0.27048f;
    materialDiffuse[2] = 0.0828f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.256777f;
    materialSpecular[1] = 0.137622f;
    materialSpecular[2] = 0.086014f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.1 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW COPPER SPHERE
    glLoadIdentity();
    glTranslatef(7.5f, 6.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // FIFTH SPHERE ON SECOND COLUMN & FIFTH ROW || GOLD
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.24725f;
    materialAmbient[1] = 0.1995f;
    materialAmbient[2] = 0.0745f;    // NOTE : group leaders' file (24Spheres.cpp.txt) madhey 0.1995 ahe. Sir ne hi value
                                     // dictate keli nahi; "Mark Kilgard-chya values" (02:04:18) -- Kilgard chi standard 0.0745
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.75164f;
    materialDiffuse[1] = 0.60648f;
    materialDiffuse[2] = 0.22648f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.628281f;
    materialSpecular[1] = 0.555802f;
    materialSpecular[2] = 0.366065f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.4 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW GOLD SPHERE
    glLoadIdentity();
    glTranslatef(7.5f, 4.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // SIXTH SPHERE ON SECOND COLUMN & SIXTH ROW || SILVER
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.19225f;
    materialAmbient[1] = 0.19225f;
    materialAmbient[2] = 0.19225f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.50754f;
    materialDiffuse[1] = 0.50754f;
    materialDiffuse[2] = 0.50754f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.508273f;
    materialSpecular[1] = 0.508273f;
    materialSpecular[2] = 0.508273f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.4 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW SILVER SPHERE
    glLoadIdentity();
    glTranslatef(7.5f, 1.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // ===================== THIRD COLUMN || PLASTIC =====================

    // FIRST SPHERE ON THIRD COLUMN & FIRST ROW || BLACK PLASTIC
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.0f;
    materialAmbient[2] = 0.0f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.01f;
    materialDiffuse[1] = 0.01f;
    materialDiffuse[2] = 0.01f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.50f;
    materialSpecular[1] = 0.50f;
    materialSpecular[2] = 0.50f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW BLACK PLASTIC SPHERE
    glLoadIdentity();
    glTranslatef(13.5f, 14.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // SECOND SPHERE ON THIRD COLUMN & SECOND ROW || CYAN PLASTIC
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.1f;
    materialAmbient[2] = 0.06f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.0f;
    materialDiffuse[1] = 0.50980392f;
    materialDiffuse[2] = 0.50980392f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.50196078f;
    materialSpecular[1] = 0.50196078f;
    materialSpecular[2] = 0.50196078f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW CYAN PLASTIC SPHERE
    glLoadIdentity();
    glTranslatef(13.5f, 11.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // THIRD SPHERE ON THIRD COLUMN & THIRD ROW || GREEN PLASTIC
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.0f;
    materialAmbient[2] = 0.0f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.1f;
    materialDiffuse[1] = 0.35f;
    materialDiffuse[2] = 0.1f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.45f;
    materialSpecular[1] = 0.55f;
    materialSpecular[2] = 0.45f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW GREEN PLASTIC SPHERE
    glLoadIdentity();
    glTranslatef(13.5f, 9.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // FOURTH SPHERE ON THIRD COLUMN & FOURTH ROW || RED PLASTIC
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.0f;
    materialAmbient[2] = 0.0f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.5f;
    materialDiffuse[1] = 0.0f;
    materialDiffuse[2] = 0.0f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.7f;
    materialSpecular[1] = 0.6f;
    materialSpecular[2] = 0.6f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW RED PLASTIC SPHERE
    glLoadIdentity();
    glTranslatef(13.5f, 6.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // FIFTH SPHERE ON THIRD COLUMN & FIFTH ROW || WHITE PLASTIC
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.0f;
    materialAmbient[2] = 0.0f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.55f;
    materialDiffuse[1] = 0.55f;
    materialDiffuse[2] = 0.55f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.70f;
    materialSpecular[1] = 0.70f;
    materialSpecular[2] = 0.70f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW WHITE PLASTIC SPHERE
    glLoadIdentity();
    glTranslatef(13.5f, 4.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // SIXTH SPHERE ON THIRD COLUMN & SIXTH ROW || YELLOW PLASTIC
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.0f;
    materialAmbient[2] = 0.0f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.5f;
    materialDiffuse[1] = 0.5f;
    materialDiffuse[2] = 0.0f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.60f;
    materialSpecular[1] = 0.60f;
    materialSpecular[2] = 0.50f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW YELLOW PLASTIC SPHERE
    glLoadIdentity();
    glTranslatef(13.5f, 1.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // ===================== FOURTH COLUMN || RUBBER =====================

    // FIRST SPHERE ON FOURTH COLUMN & FIRST ROW || BLACK RUBBER
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.02f;
    materialAmbient[1] = 0.02f;
    materialAmbient[2] = 0.02f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.01f;
    materialDiffuse[1] = 0.01f;
    materialDiffuse[2] = 0.01f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.4f;
    materialSpecular[1] = 0.4f;
    materialSpecular[2] = 0.4f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW BLACK RUBBER SPHERE
    glLoadIdentity();
    glTranslatef(19.5f, 14.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // SECOND SPHERE ON FOURTH COLUMN & SECOND ROW || CYAN RUBBER
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.05f;
    materialAmbient[2] = 0.05f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.4f;
    materialDiffuse[1] = 0.5f;
    materialDiffuse[2] = 0.5f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.04f;
    materialSpecular[1] = 0.7f;
    materialSpecular[2] = 0.7f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW CYAN RUBBER SPHERE
    glLoadIdentity();
    glTranslatef(19.5f, 11.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // THIRD SPHERE ON FOURTH COLUMN & THIRD ROW || GREEN RUBBER
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.05f;
    materialAmbient[2] = 0.0f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.4f;
    materialDiffuse[1] = 0.5f;
    materialDiffuse[2] = 0.4f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.04f;
    materialSpecular[1] = 0.7f;
    materialSpecular[2] = 0.04f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW GREEN RUBBER SPHERE
    glLoadIdentity();
    glTranslatef(19.5f, 9.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // FOURTH SPHERE ON FOURTH COLUMN & FOURTH ROW || RED RUBBER
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.05f;
    materialAmbient[1] = 0.0f;
    materialAmbient[2] = 0.0f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.5f;
    materialDiffuse[1] = 0.4f;
    materialDiffuse[2] = 0.4f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.7f;
    materialSpecular[1] = 0.04f;
    materialSpecular[2] = 0.04f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW RED RUBBER SPHERE
    glLoadIdentity();
    glTranslatef(19.5f, 6.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // FIFTH SPHERE ON FOURTH COLUMN & FIFTH ROW || WHITE RUBBER
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.05f;
    materialAmbient[1] = 0.05f;
    materialAmbient[2] = 0.05f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.5f;
    materialDiffuse[1] = 0.5f;
    materialDiffuse[2] = 0.5f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.7f;
    materialSpecular[1] = 0.7f;
    materialSpecular[2] = 0.7f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW WHITE RUBBER SPHERE
    glLoadIdentity();
    glTranslatef(19.5f, 4.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // SIXTH SPHERE ON FOURTH COLUMN & SIXTH ROW || YELLOW RUBBER
    // AMBIENT MATERIAL
    materialAmbient[0] = 0.05f;
    materialAmbient[1] = 0.05f;
    materialAmbient[2] = 0.0f;
    materialAmbient[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);
    // DIFFUSE MATERIAL
    materialDiffuse[0] = 0.5f;
    materialDiffuse[1] = 0.5f;
    materialDiffuse[2] = 0.4f;
    materialDiffuse[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);
    // SPECULAR MATERIAL
    materialSpecular[0] = 0.7f;
    materialSpecular[1] = 0.7f;
    materialSpecular[2] = 0.04f;
    materialSpecular[3] = 1.0f;
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
    // SHININESS MATERIAL
    materialShininess = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShininess);

    // DRAW YELLOW RUBBER SPHERE
    glLoadIdentity();
    glTranslatef(19.5f, 1.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);
}

void update(void)
{
    // code
    if (key_pressed == 1)
    {
        angle_for_x_rotation = angle_for_x_rotation + 1.0f;
    }
    else if (key_pressed == 2)
    {
        angle_for_y_rotation = angle_for_y_rotation + 1.0f;
    }
    else if (key_pressed == 3)
    {
        angle_for_z_rotation = angle_for_z_rotation + 1.0f;
    }
    
    
}

void uninitialize(void)
{
    void toggleFullScreen(void);

    if (bFullScreen == TRUE)
    {
        toggleFullScreen();
        bFullScreen = FALSE;
    }

    if (wglGetCurrentContext() == ghrc)
    {
        wglMakeCurrent(NULL, NULL);
    }

    if (ghrc)
    {
        wglDeleteContext(ghrc);
        ghrc = NULL;
    }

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

    if (ghwnd)
    {
        DestroyWindow(ghwnd);
        ghwnd = NULL;
    }

    if (gpFile)
    {
        fprintf(gpFile, "Program Terminated Successfully ... [OSK]\n");
        fclose(gpFile);
        gpFile = NULL;
    }
}
