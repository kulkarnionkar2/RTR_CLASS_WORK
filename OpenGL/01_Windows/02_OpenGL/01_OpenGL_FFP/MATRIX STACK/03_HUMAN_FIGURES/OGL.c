// header files
#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>

// OpenGL header files
#include <gl/gl.h>
#include <gl/glu.h>

#include "OGL.h"

// OpenGL libraries
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

// macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// ------------------------------------------------------------------
// KEYS
//   1, 2, 3, 4      : select figure (red box)
//   0               : select none (joint keys then move ALL figures)
//   Arrow keys      : move selected figure
//   V / v           : turn selected figure around Y axis
//   P / p           : reset all figures to the pose from the picture
//
//   Hold joint key + press L (left) or R (right)
//      with SHIFT    = anticlockwise (+3 degrees)
//      without SHIFT = clockwise     (-3 degrees)
//   (looking at the figure from its right side, i.e. from +X axis)
//
//   S = shoulder   E = elbow   W = wrist
//   T = torso (hip)   K = knee   A = ankle
//
//   example : hold S, press L         -> left shoulder clockwise
//             hold S, SHIFT + press R -> right shoulder anticlockwise
// ------------------------------------------------------------------

// global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// global variable declarations
HWND ghwnd = NULL;
HDC ghdc = NULL;
HGLRC ghrc = NULL;
BOOL bFullScreen = FALSE;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;
FILE *gpFile = NULL;
BOOL bActiveWindow = FALSE;
BOOL bEscapeKeyIsPressed = FALSE;

GLUquadric *quadric = NULL; // needed for gluSphere()

// 4 figures -> every value is an array of 4 (index 0 to 3)
// all starting values are set in resetFigures()
GLfloat figureX[4] = { 0.0f, 0.0f, 0.0f, 0.0f }; // position of each figure
GLfloat figureY[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
int turn[4] = { 0, 0, 0, 0 };                     // rotation around Y axis

// joint angles (in degrees) for each figure
int shoulderLeft[4] = { 0, 0, 0, 0 };
int shoulderRight[4] = { 0, 0, 0, 0 };
int elbowLeft[4] = { 0, 0, 0, 0 };
int elbowRight[4] = { 0, 0, 0, 0 };
int wristLeft[4] = { 0, 0, 0, 0 };
int wristRight[4] = { 0, 0, 0, 0 };
int torsoLeft[4] = { 0, 0, 0, 0 };   // hip joint : where the thigh starts from torso
int torsoRight[4] = { 0, 0, 0, 0 };
int kneeLeft[4] = { 0, 0, 0, 0 };
int kneeRight[4] = { 0, 0, 0, 0 };
int ankleLeft[4] = { 0, 0, 0, 0 };
int ankleRight[4] = { 0, 0, 0, 0 };

// colors of each figure : { red, green, blue }
GLfloat shirtColor[4][3] =
{
    { 0.24f, 0.37f, 0.22f }, // green
    { 0.85f, 0.33f, 0.24f }, // red
    { 0.98f, 0.71f, 0.20f }, // yellow
    { 0.18f, 0.28f, 0.42f }  // blue
};
GLfloat pantsColor[4][3] =
{
    { 0.13f, 0.18f, 0.27f }, // navy
    { 0.15f, 0.22f, 0.36f }, // jeans
    { 0.93f, 0.88f, 0.75f }, // cream
    { 0.27f, 0.17f, 0.12f }  // brown
};

int selectedFigure = 0; // 0 = none, 1 to 4 = that figure

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // function declarations
    int initialize(void);
    void render(void);
    void update(void);
    void uninitialize(void);

    // variable declarations
    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_OSK");
    BOOL bDone = FALSE;

    // code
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
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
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

    // game loop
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
    // function declarations
    void resize(int, int);
    int initialize(void);
    void toggleFullScreen(void);
    void uninitialize(void);
    void changeAngle(int[], int);
    void changeJoint(BOOL);
    void resetFigures(void);

    // code
    switch (iMsg)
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

                // L or R : which joint is decided by the key held down with it
                case 'L':
                    changeJoint(TRUE);  // TRUE = left side
                break;

                case 'R':
                    changeJoint(FALSE); // FALSE = right side
                break;

                // arrow keys : move selected figure
                case VK_LEFT:
                    if (selectedFigure > 0)
                    {
                        figureX[selectedFigure - 1] = figureX[selectedFigure - 1] - 0.1f;
                    }
                break;

                case VK_RIGHT:
                    if (selectedFigure > 0)
                    {
                        figureX[selectedFigure - 1] = figureX[selectedFigure - 1] + 0.1f;
                    }
                break;

                case VK_UP:
                    if (selectedFigure > 0)
                    {
                        figureY[selectedFigure - 1] = figureY[selectedFigure - 1] + 0.1f;
                    }
                break;

                case VK_DOWN:
                    if (selectedFigure > 0)
                    {
                        figureY[selectedFigure - 1] = figureY[selectedFigure - 1] - 0.1f;
                    }
                break;

                default:
                break;
            }
        break;

        case WM_CHAR:
            switch (wParam)
            {
                case 'F':
                case 'f':
                    toggleFullScreen();
                    bFullScreen = !bFullScreen;
                break;

                // select figure
                case '0':
                    selectedFigure = 0;
                break;

                case '1':
                    selectedFigure = 1;
                break;

                case '2':
                    selectedFigure = 2;
                break;

                case '3':
                    selectedFigure = 3;
                break;

                case '4':
                    selectedFigure = 4;
                break;

                // turn figure around Y axis
                case 'V':
                    changeAngle(turn, 5);
                break;

                case 'v':
                    changeAngle(turn, -5);
                break;

                // back to the pose from the picture
                case 'P':
                case 'p':
                    resetFigures();
                break;

                default:
                break;
            }
        break;

        case WM_CLOSE:
            uninitialize();
        break;

        case WM_DESTROY:
            PostQuitMessage(0);
        break;

        default:
        break;
    }

    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

BOOL isKeyDown(int key)
{
    // code
    // GetKeyState() sets its highest bit (0x8000) when the key is held down
    if (GetKeyState(key) & 0x8000)
    {
        return(TRUE);
    }
    return(FALSE);
}

void changeAngle(int angle[], int step)
{
    // code
    // change only the selected figure, or all figures if none is selected
    for (int i = 0; i < 4; i++)
    {
        if (selectedFigure == 0 || selectedFigure == i + 1)
        {
            angle[i] = (angle[i] + step) % 360;
        }
    }
}

void changeJoint(BOOL isLeft)
{
    // function declarations
    BOOL isKeyDown(int);
    void changeAngle(int[], int);

    // variable declarations
    int step;

    // code
    // SHIFT held = anticlockwise (+), otherwise clockwise (-)
    if (isKeyDown(VK_SHIFT) == TRUE)
    {
        step = 3;
    }
    else
    {
        step = -3;
    }

    // which joint key is held with L / R ?
    if (isKeyDown('S') == TRUE)
    {
        if (isLeft == TRUE)
            changeAngle(shoulderLeft, step);
        else
            changeAngle(shoulderRight, step);
    }
    else if (isKeyDown('E') == TRUE)
    {
        if (isLeft == TRUE)
            changeAngle(elbowLeft, step);
        else
            changeAngle(elbowRight, step);
    }
    else if (isKeyDown('W') == TRUE)
    {
        if (isLeft == TRUE)
            changeAngle(wristLeft, step);
        else
            changeAngle(wristRight, step);
    }
    else if (isKeyDown('T') == TRUE)
    {
        if (isLeft == TRUE)
            changeAngle(torsoLeft, step);
        else
            changeAngle(torsoRight, step);
    }
    else if (isKeyDown('K') == TRUE)
    {
        if (isLeft == TRUE)
            changeAngle(kneeLeft, step);
        else
            changeAngle(kneeRight, step);
    }
    else if (isKeyDown('A') == TRUE)
    {
        if (isLeft == TRUE)
            changeAngle(ankleLeft, step);
        else
            changeAngle(ankleRight, step);
    }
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
                SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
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
        SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);

        ShowCursor(TRUE);
    }
}

int initialize(void)
{
    // function declarations
    void resize(int, int);
    void printGLInfo(void);
    void resetFigures(void);

    // variable declarations
    PIXELFORMATDESCRIPTOR pfd;
    int iPixelFormatIndex;

    // code
    memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));

    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cRedBits = 8;
    pfd.cGreenBits = 8;
    pfd.cBlueBits = 8;
    pfd.cAlphaBits = 8;
    pfd.cDepthBits = 32; // 3D needs a depth buffer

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

    // depth : near objects hide far objects
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    // light : without it every face of a cube has same color and looks flat
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);                                        // default light, comes from camera
    glEnable(GL_COLOR_MATERIAL);                                // glColor3f() still gives the color
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);                                     // keep light correct after glScalef()

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    quadric = gluNewQuadric();

    resetFigures(); // starting pose of every figure

    resize(WIN_WIDTH, WIN_HEIGHT);

    return(0);
}

void printGLInfo(void)
{
    // code
    fprintf(gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));
    fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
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

void resetFigures(void)
{
    // code
    // ANGLE RULES (all joints rotate around X axis)
    //   0          = limb hanging straight down
    //   negative   = limb goes forward (towards where the figure looks)
    //   positive   = limb goes backward
    //   knee : positive bends the shin back, like a real knee
    //
    // TURN : 0 = looks at camera, 90 = looks right, -90 = looks left
    //
    // HEIGHT : standing figure      -> y =  0.0  (feet on ground)
    //          sitting on ground    -> y = -1.4  (seat on ground)
    //          sitting on a bench   -> y = -0.75 (feet on ground)

    // ---------- FIGURE 1 : green, sitting on ground, hugging knees, looks right ----------
    figureX[0] = -4.5f;
    figureY[0] = -1.4f;
    turn[0] = 90;

    torsoLeft[0] = -145;    // thighs up in front
    torsoRight[0] = -140;
    kneeLeft[0] = 135;      // shins come back down to the ground
    kneeRight[0] = 130;
    ankleLeft[0] = 10;      // feet flat
    ankleRight[0] = 10;

    shoulderLeft[0] = -60;  // arms forward to the knees
    shoulderRight[0] = -55;
    elbowLeft[0] = 30;      // forearms wrap down around the shins
    elbowRight[0] = 28;
    wristLeft[0] = 0;
    wristRight[0] = 0;

    // ---------- FIGURE 2 : red, sitting on bench, one hand up talking, looks right ----------
    figureX[1] = -1.5f;
    figureY[1] = -0.75f;
    turn[1] = 60;

    torsoLeft[1] = -80;     // near leg stretched forward
    kneeLeft[1] = 35;
    ankleLeft[1] = 25;
    torsoRight[1] = -90;    // far leg : thigh flat on bench
    kneeRight[1] = 90;      // shin straight down
    ankleRight[1] = 0;

    shoulderLeft[1] = -100; // near arm up in front
    elbowLeft[1] = -40;     // forearm up -- talking
    wristLeft[1] = 0;
    shoulderRight[1] = 30;  // far arm back, resting on bench
    elbowRight[1] = 0;
    wristRight[1] = 0;

    // ---------- FIGURE 3 : yellow, standing ----------
    figureX[2] = 1.5f;
    figureY[2] = 0.0f;
    turn[2] = -20;

    torsoLeft[2] = 0;       // legs straight
    torsoRight[2] = 0;
    kneeLeft[2] = 0;
    kneeRight[2] = 0;
    ankleLeft[2] = 0;
    ankleRight[2] = 0;

    shoulderLeft[2] = 0;    // one arm hanging
    elbowLeft[2] = 0;
    wristLeft[2] = 0;
    shoulderRight[2] = 20;  // other arm : elbow back, hand to the hip
    elbowRight[2] = -70;
    wristRight[2] = 0;

    // ---------- FIGURE 4 : blue, sitting on ground, leaning on one arm, looks left ----------
    figureX[3] = 4.5f;
    figureY[3] = -1.4f;
    turn[3] = -90;

    torsoRight[3] = -145;   // near knee up
    kneeRight[3] = 135;
    ankleRight[3] = 10;
    torsoLeft[3] = -125;    // far knee lower
    kneeLeft[3] = 85;
    ankleLeft[3] = 40;

    shoulderRight[3] = -60; // near arm resting on the knee
    elbowRight[3] = -20;
    wristRight[3] = 0;
    shoulderLeft[3] = 35;   // far arm behind, hand on the ground
    elbowLeft[3] = 0;
    wristLeft[3] = 0;
}

void render(void)
{
    // function declarations
    void drawFigure(int);

    // code
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // clear color and depth buffer

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0.0f, 0.0f, -12.0f);   // move scene away from camera
    glRotatef(10.0f, 1.0f, 0.0f, 0.0f); // look slightly from above

    for (int i = 0; i < 4; i++)
    {
        drawFigure(i);
    }

    SwapBuffers(ghdc);
}

void drawCube(void)
{
    // code
    // cube of size 1, center at (0, 0, 0)
    // glScalef() before calling this turns it into any block we want
    // glNormal3f() tells the light which way each face is looking
    glBegin(GL_QUADS);
        // front face
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-0.5f, 0.5f, 0.5f);
        glVertex3f(-0.5f, -0.5f, 0.5f);
        glVertex3f(0.5f, -0.5f, 0.5f);
        glVertex3f(0.5f, 0.5f, 0.5f);

        // back face
        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f(0.5f, 0.5f, -0.5f);
        glVertex3f(0.5f, -0.5f, -0.5f);
        glVertex3f(-0.5f, -0.5f, -0.5f);
        glVertex3f(-0.5f, 0.5f, -0.5f);

        // right face
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(0.5f, 0.5f, 0.5f);
        glVertex3f(0.5f, -0.5f, 0.5f);
        glVertex3f(0.5f, -0.5f, -0.5f);
        glVertex3f(0.5f, 0.5f, -0.5f);

        // left face
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(-0.5f, 0.5f, -0.5f);
        glVertex3f(-0.5f, -0.5f, -0.5f);
        glVertex3f(-0.5f, -0.5f, 0.5f);
        glVertex3f(-0.5f, 0.5f, 0.5f);

        // top face
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-0.5f, 0.5f, -0.5f);
        glVertex3f(-0.5f, 0.5f, 0.5f);
        glVertex3f(0.5f, 0.5f, 0.5f);
        glVertex3f(0.5f, 0.5f, -0.5f);

        // bottom face
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-0.5f, -0.5f, 0.5f);
        glVertex3f(-0.5f, -0.5f, -0.5f);
        glVertex3f(0.5f, -0.5f, -0.5f);
        glVertex3f(0.5f, -0.5f, 0.5f);
    glEnd();
}

void drawArm(int i, BOOL isLeft)
{
    // function declarations
    void drawCube(void);

    // variable declarations
    GLfloat shoulder;
    GLfloat elbow;
    GLfloat wrist;
    GLfloat shoulderX;

    // code
    // pick angles of left or right arm
    if (isLeft == TRUE)
    {
        shoulder = (GLfloat)shoulderLeft[i];
        elbow = (GLfloat)elbowLeft[i];
        wrist = (GLfloat)wristLeft[i];
        shoulderX = -0.42f;
    }
    else
    {
        shoulder = (GLfloat)shoulderRight[i];
        elbow = (GLfloat)elbowRight[i];
        wrist = (GLfloat)wristRight[i];
        shoulderX = 0.42f;
    }

    glPushMatrix(); // save torso position

    // ---------- SHOULDER joint ----------
    glTranslatef(shoulderX, 0.96f, 0.0f);
    glRotatef(shoulder, 1.0f, 0.0f, 0.0f);

    // block : shoulder to elbow (length 0.55)
    glColor3f(shirtColor[i][0], shirtColor[i][1], shirtColor[i][2]);
    glPushMatrix();
    glTranslatef(0.0f, -0.275f, 0.0f); // half length down, so block hangs from the joint
    glScalef(0.16f, 0.55f, 0.16f);
    drawCube();
    glPopMatrix();

    // ---------- ELBOW joint ----------
    glTranslatef(0.0f, -0.55f, 0.0f);
    glRotatef(elbow, 1.0f, 0.0f, 0.0f);

    // block : elbow to wrist (length 0.5)
    glColor3f(0.97f, 0.74f, 0.52f); // skin color
    glPushMatrix();
    glTranslatef(0.0f, -0.25f, 0.0f);
    glScalef(0.14f, 0.5f, 0.14f);
    drawCube();
    glPopMatrix();

    // ---------- WRIST joint ----------
    glTranslatef(0.0f, -0.5f, 0.0f);
    glRotatef(wrist, 1.0f, 0.0f, 0.0f);

    // block : wrist to finger tips (length 0.18)
    glPushMatrix();
    glTranslatef(0.0f, -0.09f, 0.0f);
    glScalef(0.12f, 0.18f, 0.08f);
    drawCube();
    glPopMatrix();

    glPopMatrix(); // back to torso position
}

void drawLeg(int i, BOOL isLeft)
{
    // function declarations
    void drawCube(void);

    // variable declarations
    GLfloat torso;
    GLfloat knee;
    GLfloat ankle;
    GLfloat hipX;

    // code
    // pick angles of left or right leg
    if (isLeft == TRUE)
    {
        torso = (GLfloat)torsoLeft[i];
        knee = (GLfloat)kneeLeft[i];
        ankle = (GLfloat)ankleLeft[i];
        hipX = -0.16f;
    }
    else
    {
        torso = (GLfloat)torsoRight[i];
        knee = (GLfloat)kneeRight[i];
        ankle = (GLfloat)ankleRight[i];
        hipX = 0.16f;
    }

    glPushMatrix(); // save torso position

    // ---------- TORSO (hip) joint ----------
    glTranslatef(hipX, 0.0f, 0.0f);
    glRotatef(torso, 1.0f, 0.0f, 0.0f);

    // block : torso to knee (length 0.75)
    glColor3f(pantsColor[i][0], pantsColor[i][1], pantsColor[i][2]);
    glPushMatrix();
    glTranslatef(0.0f, -0.375f, 0.0f);
    glScalef(0.24f, 0.75f, 0.24f);
    drawCube();
    glPopMatrix();

    // ---------- KNEE joint ----------
    glTranslatef(0.0f, -0.75f, 0.0f);
    glRotatef(knee, 1.0f, 0.0f, 0.0f);

    // block : knee to ankle (length 0.7)
    glPushMatrix();
    glTranslatef(0.0f, -0.35f, 0.0f);
    glScalef(0.20f, 0.7f, 0.20f);
    drawCube();
    glPopMatrix();

    // ---------- ANKLE joint ----------
    glTranslatef(0.0f, -0.7f, 0.0f);
    glRotatef(ankle, 1.0f, 0.0f, 0.0f);

    // block : foot, ankle to toe (pointing forward, +Z)
    glColor3f(0.15f, 0.15f, 0.17f); // dark grey color
    glPushMatrix();
    glTranslatef(0.0f, -0.05f, 0.08f);
    glScalef(0.22f, 0.1f, 0.36f);
    drawCube();
    glPopMatrix();

    glPopMatrix(); // back to torso position
}

void drawFigure(int i)
{
    // function declarations
    void drawCube(void);
    void drawArm(int, BOOL);
    void drawLeg(int, BOOL);

    // code
    glPushMatrix(); // save scene position

    // origin of the figure = bottom of torso (where legs start)
    glTranslatef(figureX[i], figureY[i], 0.0f);

    // red box around selected figure
    // drawn before turning, so the box always faces the camera
    if (selectedFigure == i + 1)
    {
        glDisable(GL_LIGHTING); // light is for surfaces, a line should stay pure red
        glLineWidth(2.0f);
        glColor3f(1.0f, 0.0f, 0.0f); // red color
        glBegin(GL_LINE_LOOP);
            glVertex3f(-1.0f, 1.9f, 0.0f);
            glVertex3f(-1.0f, -1.75f, 0.0f);
            glVertex3f(1.0f, -1.75f, 0.0f);
            glVertex3f(1.0f, 1.9f, 0.0f);
        glEnd();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    }

    glRotatef((GLfloat)turn[i], 0.0f, 1.0f, 0.0f); // turn whole figure around Y axis

    // ---------- HEAD : sphere ----------
    glColor3f(0.97f, 0.74f, 0.52f); // skin color
    glPushMatrix();
    glTranslatef(0.0f, 1.36f, 0.0f);
    gluSphere(quadric, 0.3f, 24, 24); // radius, slices, stacks
    glPopMatrix();

    // ---------- TORSO : block ----------
    glColor3f(shirtColor[i][0], shirtColor[i][1], shirtColor[i][2]);
    glPushMatrix();
    glTranslatef(0.0f, 0.53f, 0.0f); // torso goes from y = 0.0 to y = 1.06
    glScalef(0.68f, 1.06f, 0.32f);
    drawCube();
    glPopMatrix();

    // ---------- ARMS and LEGS ----------
    drawArm(i, TRUE);
    drawArm(i, FALSE);
    drawLeg(i, TRUE);
    drawLeg(i, FALSE);

    glPopMatrix(); // back to scene position
}

void update(void)
{
    // code
}

void uninitialize(void)
{
    // function declarations
    void toggleFullScreen(void);

    // code
    if (bFullScreen == TRUE)
    {
        toggleFullScreen();
        bFullScreen = FALSE;
    }

    if (quadric)
    {
        gluDeleteQuadric(quadric);
        quadric = NULL;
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
