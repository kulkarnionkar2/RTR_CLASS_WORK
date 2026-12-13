/*
    ---------------------------------------------------------------------------------------
    THREE CONCEPTS THE TEACHER TOOK BEFORE STARTING THIS PROGRAM LINE BY LINE
    ---------------------------------------------------------------------------------------

    1) INSTANCE  (hInstance / hPrevInstance)
       Multitasking is of two types :
         a) Cooperative multitasking  - before 27 July 1993 (Win16). It was NOT true
            multitasking, it was "adjusted" multitasking, one process cooperating with
            the other. There hPrevInstance had a meaning.
         b) Preemptive / True multitasking - from 27 July 1993 (Win32) onwards.
       True multitasking is again of two types :
         - Process based multitasking (multiprocessing) : many processes doing one job,
           like three men doing the aarati.
         - Thread based multitasking (multithreading) : one process multitasking within
           itself through its own "organs", like one man doing the aarati with his right
           hand, left hand and mouth.
       We need NEITHER multithreading NOR multiprocessing in this program. Multithreading
       is needed in Vulkan. After 27 July 1993 hPrevInstance is always NULL, it is kept
       only for LEGACY PURPOSE, so that the continuity from Win16 is understood.

    2) HANDLES ARE LIKE AN RDBMS  (Relational Database Management System)
       It is not an RDBMS, it is LIKE an RDBMS.
       Just like you enter your employee number in the master register at the company gate,
       then in your department register, then in your section register - the same number is
       common everywhere and that number is your identity - the OS also keeps a MASTER TABLE.
       The moment your window is created, its entry is made in that master table and the
       number used for that entry is your HWND (Handle To Window).
       In the row of that HWND there are columns : size, x, y, width, height, HBRUSH, HICON...
       If you want the details of the brush, you go to the HBRUSH table; if you want the
       details of the icon, you go to the HICON table; from there maybe to the HIMAGE table.
       "GET THE KEY OF YOUR REQUIRED FIELD FROM THIS DATABASE AND THEN GO TO THE RESPECTIVE
        DATABASE TO GET THE ANOTHER INFORMATION."
       Some people call it a TREASURE HUNT - room 55 tells you to go to room 23, room 23
       tells you to go to room 103, and so on till you reach the treasure.
       Every "H" word (HWND, HINSTANCE, HBRUSH, HICON, HCURSOR, HMENU) is internally HANDLE,
       which is internally void *, but for understanding it is an UNSIGNED INTEGER - because
       memory locations (the "windows" of memory) are never negative and never fractional.
       In this one program we are already using five-six such handles.

    3) ANSI AND UNICODE
       When everything was American English only, it was ANSI (American National Standards
       Institute), 2 raised to 8 = 256 characters, 8 wires per character -> char.
       When all the languages of the world were added, UNICODE came, 2 raised to 16 = 65,536
       characters, 16 wires per character -> WCHAR, where W stands for WIDE (the character
       became broad/wide). See the "Character Map" application in Windows to see Unicode.
       Therefore every one of the 3,50,000+ Win32 APIs is written TWICE in the Windows
       library - CreateWindowA (ANSI) and CreateWindowW (Unicode). We never write the A or
       the W because windows.h has a macro : #ifdef UNICODE take the W function, #else take
       the A function. Today everything is Unicode i.e. the W version.
    ---------------------------------------------------------------------------------------
*/

// header files
// A header file contains ONLY the PROTOTYPES i.e. the DECLARATIONS of the functions.
// The code of the functions is NOT in the header file, the code is in the LIBRARIES.
// (In many colleges it is wrongly taught that header files contain the code of functions.)
// windows.h has the declarations of all the 3,50,000+ Win32 APIs, macros and typedefs -
// directly or indirectly, because inside windows.h many more header files are included,
// like winuser.h, winerror.h, wingdi.h etc. (11 of the 12 APIs used here are in winuser.h.)
// What stdio.h is for CUI (Console User Interface) programming, windows.h is for GUI
// programming. If you do not include it, you get "undefined... undefined..." errors.
#include <Windows.h>

// global function declarations
// The five conditions / rules of a CALLBACK function :
//   1. This function must not be called by you. This is called by the OS.
//   2. That is why this function must be visible to the OS and hence declared GLOBALLY.
//      Globally means in the FAR SEGMENT, and hence its calling convention is
//      __far __pascal (right to left) i.e. the standard calling convention.
//   3. You can not decide the NUMBER of parameters. It is decided by the OS / loader / runtime.
//   4. You can not decide the TYPE of the parameters. They are also decided by the OS /
//      runtime / loader.
//   5. You can not decide the TYPE of the return value. It is also OS decided (LRESULT).
// What YOU can decide : (a) its NAME and (b) its CODE - and writing the code is expected
// from you if you want to do event driven programming. Rather your callback function must
// never be empty, at least one message must be handled in it - WM_DESTROY - because
// "jaatasya hi dhruvo mrutyuhu" (whatever is born must die).
// Difference between the entry point function and the callback function : both are called
// by the OS, but the ENTRY POINT FUNCTION IS CALLED ONLY ONCE, while the CALLBACK CAN BE
// CALLED BY THE OS REPETITIVELY (click again and again, press a key again and again, move
// the mouse again and again - the callback is called again and again).
// LRESULT        - the return value, internally a typedef of LONG.
// CALLBACK       - the calling convention, internally __stdcall i.e. __far __pascal.
// WndProc        - the name, this you can change (VijayProc, AjayProc...).
// HWND           - 1st parameter, for WHICH window the message is - its handle.
// UINT           - 2nd parameter, WHICH message it is. All messages are WM_ macros and all
//                  macros are unsigned integers, hence UINT.
// WPARAM         - 3rd parameter, the WORD parameter of that message. WPARAM is internally
//                  WORD, WORD is internally UINT, UINT is internally unsigned int.
// LPARAM         - 4th parameter, the LONG parameter. LPARAM is internally LONG, and LONG
//                  is internally the small long of C.
// This line ends with a SEMICOLON, so this is a DECLARATION (a prototype).
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// entry point function
// Any function has four usual parts :
//   1. the FIRST LINE  - return value, calling convention (if any), name and parameter list.
//      The first line of a function DEFINITION is called the function DECLARATOR. A
//      DECLARATION ends with a semicolon, a DECLARATOR does not - see, there is no
//      semicolon after the closing round bracket of WinMain.
//   2. the DELIMITERS  - the opening and the closing curly braces.
//   3. the CODE        - also called the DEFINITION or the IMPLEMENTATION (one and the same).
//   4. the RETURN VALUE.
// The name of our entry point function is WinMain, only so that it LOOKS like GUI to you -
// internally it is plain main :
//   WinMain -> __WinMainCRTStartup -> __CRTStartup -> main
// CRT here means C RUN TIME (please do not read it as Cathode Ray Tube). All this can be
// seen in the file crt0.c of the Platform SDK where Visual Studio is installed.
// An entry point function must NEVER be called by us - the OS calls it, and only ONCE.
// int          - the return value.
// (WINAPI)     - the calling convention of WinMain is WINAPI, which is internally
//                __stdcall, which is internally __far __pascal - the same as CALLBACK.
// hInstance    - the OS, while calling WinMain, sends a very important unsigned integer
//                through this first parameter, which says "this is your instance number".
//                Because in the language of the SDK such a number is called a handle, and
//                this is the handle of the instance, it is named HINSTANCE. HINSTANCE is
//                internally HANDLE, which is internally void *, but for understanding it is
//                an unsigned int. This parameter is very important even today.
// hPrevInstance- was important earlier, in cooperative multitasking. Now it is ALWAYS NULL.
//                Kept only for LEGACY PURPOSE - so that you know what was there before
//                27 July 1993 and what is there after 27 July 1993.
// lpszCmdLine  - this is exactly the "char *argv[]", the 2nd parameter of the CUI main.
//                L = long i.e. far, P = pointer, STR = string which is itself char * -
//                so LPSTR is far char ** , which is char *argv[] (an array is a pointer).
//                It is used for command line arguments.
// iCmdShow     - how the window is to be shown. The OS decides it and normally the OS shows
//                the window NORMAL i.e. of default size at the default position, which is
//                internally SW_NORMAL. (You can also decide it yourself.)
int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // variable declarations
    WNDCLASSEX wndclass;    // the structure whose 12 members we are going to fill to make our own custom class
    HWND hwnd = NULL;       // handle of the window that CreateWindow() will give us
    MSG msg;                // the structure which GetMessage() will fill for us

    // TCHAR = Type CHARacter. To convert an ANSI string into a WIDE character i.e. Unicode
    // string, two steps are to be used :
    //   Step 1 : do not use char, use TCHAR - internally it converts your ANSI character
    //            into a wide character i.e. into Unicode.
    //   Step 2 : pass your ANSI string through the TEXT macro (it looks like a function but
    //            it is a MACRO) given to you by the Win32 SDK.
    // sz = zero terminated string, App = application, Name = name - a meaningful name.
    // The empty square bracket pair is allowed because this is inline / spot initialization
    // of a string, and an empty array bracket pair itself is a pointer.
    TCHAR szAppName[] = TEXT("RTR7_OSK");

    // code

    // While creating any window, the Windows OS / SDK asks you two questions :
    // "Do you want to create YOUR OWN window or do you want a STOCK window?"
    // Stock windows are the ready made ones - dialog box, message box, button, text box,
    // radio button, list box. We say : we do not want any of these, we want OUR OWN window -
    // with a border, a caption (title) bar, a system menu, close / minimize / maximize
    // buttons and a client area in the middle.
    // Then the OS / SDK says : if you want your own window then do not use my stock CLASSES,
    // you will have to write your own CUSTOM CLASS. Here the word CLASS is NOT the C++ class
    // (see the extension of our file - Window.c, not Window.cpp). Here class means "varg" i.e.
    // GROUP, exactly like when we say "I am in the fifth class, I am in the sixth class".
    // And to write your own custom class, fill the 12 members of the structure WNDCLASSEX.
    // Earlier, in Win16 and even for some time in Win32, there was only WNDCLASS with 10
    // members. WNDCLASSEX came much later, around Windows 98. EX means EXTENDED, i.e. two
    // members were added - cbSize and hIconSm - and the total became 12. That is why cbSize
    // has deliberately been taken FIRST and hIconSm LAST here, so that you realise that the
    // first and the last are the newly added ones and the middle 10 are from the beginning.
    // A structure is a VALUE type, it is not a pointer, so no malloc is needed - we can
    // initialize it directly with the dot operator.
    // Convention (not compulsory) : take the cb members first, then the pointers, then the
    // function pointer, then the handles.
    // And fill all the 12 of the 12 members. MSDN will tell you which are compulsory
    // (lpfnWndProc, lpszClassName) and which are optional, but do not be over smart -
    // "you take your full salary, so do your programming fully also". If you give all 12,
    // the compiler is happy, it does not have to go and search what the default is.

    // cb = Count of Bytes (Hungarian notation). It tells the OS the byte size of the
    // structure that is going to be declared. sizeof is an operator, a macro, a function
    // and is used like a keyword; its return value is size_t (the "type of size"), and
    // size_t is NOT int - so it can not be printed with %d.
    // Convention : inside sizeof() write the TYPE, not the variable (writing sizeof(wndclass)
    // is not wrong, but writing the type is the better habit).
    wndclass.cbSize = sizeof(WNDCLASSEX);

    // Note that the 's' of style is small - this is not Hungarian, it is plain, because what
    // is being assigned to it are MACROS, which are unsigned integer macros.
    // CS = CLASS STYLE (again, class means group, not the C++ class). It says : "I am going
    // to become a window of such a class whose style is HREDRAW and VREDRAW", i.e. this
    // window will be redrawn horizontally as well as vertically (when you stretch it with
    // the mouse sideways, or downwards, or from its right-bottom corner).
    // Later, when the bridging API and OpenGL come, a THIRD style will be OR-ed here.
    wndclass.style = CS_HREDRAW | CS_VREDRAW;

    // cb = Count of Bytes, Cls = Class. "Do you want to give some EXTRA information about
    // the class?" You say : nothing, you give whatever is default.
    // Understand this once and for all - when something is system related and you give 0 or
    // NULL, it does NOT mean "nothing". It means "I do not know" or "I do not want to give -
    // you give whatever default you want to give".
    wndclass.cbClsExtra = 0;

    // cb = Count of Bytes, Wnd = Window. "Do you want to give some extra information about
    // the WINDOW that is going to be created from this class?" You say : I do not know / I
    // do not want to give, you give the default - 0.
    wndclass.cbWndExtra = 0;

    // lp = Long Pointer i.e. FAR pointer (far *), fn = FuNction, WndProc = the identifier of
    // that function. So LPFNWNDPROC means "far pointer to WndProc".
    // The OS says : stick the pointer of YOUR callback function here. And you write the NAME
    // of the function, because THE NAME OF THE FUNCTION ITSELF IS THE FUNCTION POINTER.
    // Convention : keep the name of your callback function the same as the name in this
    // member, so that the two look related. "wndclass.lpfnWndProc = VijayProc" does not look
    // good; "wndclass.lpfnWndProc = WndProc" looks related. That is the benefit of convention.
    wndclass.lpfnWndProc = WndProc;

    // The first of the handles. h = handle. Notice that the name of this MEMBER and the name
    // of the FIRST PARAMETER of WinMain are analogous / similar - they are not the same, one
    // is a member and one is a variable.
    wndclass.hInstance = hInstance;

    // h = Handle, br = BRush. Background here means the CLIENT AREA of the window. The class
    // is asking : "With which colour shall I paint the client area of your window? Give me
    // its handle."
    // This is the FIRST Win32 API used in this program - GetStockObject(). Its name itself
    // says it : GET the OBJECT which is in the STOCK. Then it asks which object you want, and
    // you tell it through its parameter - WHITE_BRUSH (a macro). Say BLACK_BRUSH and the
    // window becomes black. Remember, brushes of all colours are NOT available in stock -
    // there is no PURPLE_BRUSH or MAGENTA_BRUSH - only 4-5 of them plus a NULL_BRUSH which
    // has no colour at all. See MSDN.
    // GetStockObject() can give you a brush, a font, a pen and an EMF (metafile), so its
    // actual return value is HGDIOBJ - H = handle, GDI = Graphics Device Interface, OBJ =
    // object. Since we want neither a pen nor a font but a BRUSH, we typecast its return
    // value into HBRUSH.
    // From the second program onwards this much detail will not be given - you must get into
    // the habit of reading MSDN (Microsoft Developer Network - never use a short form without
    // knowing its long form) yourself. On CreateWindow alone one can speak for 10 days,
    // 3 to 4 hours daily. "I will tell you what I have put in my rava laddu, what else can be
    // put in a rava laddu you must go and see yourself."
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);

    // An icon is of two kinds : (a) the default one - "I do not have my own icon, you use
    // whatever you have", and (b) your own custom icon (which we will learn next week - keep
    // a 48 x 48 pixel .ico file of your choice ready till then).
    // This is the SECOND Win32 API - LoadIcon(). Its return value is HICON and its two
    // parameters are (HINSTANCE, LPCTSTR).
    // 1st parameter : when you want the OS's DEFAULT icon, this must be NULL even though you
    // do have hInstance with you. hInstance is to be given here only when you give your own
    // icon. So NULL is you telling the OS : "I do not have an icon of my own, you give yours."
    // 2nd parameter : the macro given by the OS - IDI_APPLICATION. ID = IDentifier, the third
    // letter I = Icon, so ID for Icon; APPLICATION = the icon which you use by default for
    // applications. Its type is LPCTSTR = Long Pointer to Constantly null Terminated STRing
    // (LP = long pointer, CT = constantly null terminated, STR = string), and internally
    // IDI_APPLICATION is a string.
    // This is the icon you see at the left-top of your window (also called the system icon);
    // open Notepad and you will see there a diary shaped icon instead, given by the developer
    // who developed Notepad - exactly the way you will give yours next week.
    wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);

    // Next the class asks : "How will the cursor of your window be?" - its handle is HCURSOR.
    // This is the THIRD Win32 API - LoadCursor(). Prototype :
    //     HCURSOR LoadCursor(HINSTANCE, LPCTSTR)
    // Again, if you had your own cursor the first parameter would have been hInstance; since
    // you do not have your own, it is NULL - "OS, give me your default cursor whose name is
    // arrow". Hence IDC_ARROW : ID = IDentifier, C = Cursor, ARROW = the arrow shaped cursor.
    // It is a macro and it is internally a string.
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);

    // lp = Long Pointer (long i.e. far), sz = Zero terminated string, ClassName = the name of
    // the class. Here you must give the TCHAR string declared above - szAppName. Note again
    // the analogy of the names : the member is lpszClassName and the variable is szAppName.
    // This member is COMPULSORY, it must be given.
    wndclass.lpszClassName = szAppName;

    // lp = Long Pointer, sz = Zero terminated string, MenuName = the name of the menu. Here
    // you say : my program does not have a menu, so NULL. (If you ever learn SDK and create a
    // menu, the name of the menu comes here.) We will not need a menu anywhere in the whole
    // of the coming one and a half years.
    // Understand this capital NULL - it is the SDK's NULL. It is internally #define 0 - it is
    // a MACRO, not a typedef. (In Android and JavaScript it is small null; in Mac, iOS and
    // Linux it is capital NULL like here.)
    wndclass.lpszMenuName = NULL;

    // sm = SMall. This member came late (it was not there in Windows 3.1).
    // When you give your own icon, that icon of one program is used by the Windows OS / SDK
    // at THREE places : (1) in the Explorer, (2) at the left-top of your window i.e. the
    // system icon, and (3) in the task bar. Out of these, hIcon is used at two places and
    // hIconSm at one place - and the place of hIconSm keeps changing according to the version
    // of the OS (sometimes it is the left-top system icon, sometimes the task bar icon).
    // Here we want the same icon everywhere, so whatever was given to hIcon is given to
    // hIconSm also. Whenever you feel like it, give two different icons here and observe
    // where hIcon appears and where hIconSm appears.
    wndclass.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

    // register above class
    // The first step was : "fill the WNDCLASSEX structure and give it to me".
    // This is the SECOND step - the OS says : "now REGISTER this structure with me, because
    // your merely filling it does not mean I have got it. If you want to give it to me, you
    // must register it." And for that you use the next Win32 API - RegisterClassEx().
    // Earlier, when there were only 10 members, this was RegisterClass(); when the members
    // became 12 and WNDCLASS became WNDCLASSEX, this too became RegisterClassEx().
    // Its parameter is the ADDRESS of the class you filled above, hence &wndclass.
    // We have not caught its return value, but it HAS one - ATOM. This ATOM is not the atom
    // of your physics; here ATOM means SUCH A STRING WHICH IS IMMUTABLE - just as an atom can
    // not be divided further, this string can not be divided further. That is why they did
    // not call it LPCTSTR or LPSTR, they gave it the name ATOM - but internally it is a
    // string. You do not create this string, the OS creates it; it is unique and it is made
    // of characters, numbers and special characters, and it goes and sits in the OS's master
    // table under some column, saying "this is the atom of this class".
    RegisterClassEx(&wndclass);

    // create window
    // Your class is registered. Now the OS says : "you wanted a CUSTOM window i.e. a window
    // the way the customer wants it - alright, you registered it, now create the window."
    // There is a CreateWindowEx() version also, with 12 parameters - the one extra parameter
    // is of EXTENDED STYLES. It is used when you want, for example, a rounded window (a window
    // is by default always rectangular; a round radio button is also internally rectangular,
    // only shown as round). We do not need extended styles at all - all our "raada" is not in
    // the decoration of the window, it is inside, in the CLIENT AREA, and it is going to be
    // full screen. So CreateWindow() with 11 parameters is enough for us.
    // Its return value is HWND - and every H word is internally HANDLE, HANDLE is internally
    // void *, which is an unsigned integer.
    hwnd = CreateWindow(szAppName,          // 1st parameter : the name of the CUSTOM CLASS whose window
                                            // you want to create - the one you initialized and registered
                                            // above. (If you write "dialog" here, a dialog window is
                                            // created - but that is a stock window, not a custom window.)
                                            // Its type is LPCTSTR.
        TEXT("RTR7_OSK"),                   // 2nd parameter : what name you want in the CAPTION BAR of your
                                            // window. Its type is also LPCTSTR. In double quotes it would be
                                            // ANSI, and now you are in Unicode - so it is passed through the
                                            // TEXT macro.
        WS_OVERLAPPEDWINDOW,                // 3rd parameter : the STYLE of the window. WS stands for WINDOW
                                            // STYLE (just as CS stands for Class Style). Its type is DWORD -
                                            // Double WORD; a WORD is 16 bit, so a DWORD is 32 bit.
                                            // WS_OVERLAPPEDWINDOW is itself a COMBINATION OF SIX WINDOW
                                            // STYLES (all of them macros, internally unsigned integers, whose
                                            // hexadecimal values you can see in MSDN) :
                                            //   WS_CAPTION     - create a window which has a caption bar
                                            //   WS_OVERLAPPED  - create a window which, the moment it is
                                            //                    created, is on the top of whatever is on the
                                            //                    desktop i.e. it overlaps everybody
                                            //   WS_SYSMENU     - create a window which has a system menu, i.e.
                                            //                    the menu at the left-top on which you click
                                            //                    and get Close etc.
                                            //   WS_THICKFRAME  - create a window which has a thick frame i.e.
                                            //                    a thick border
                                            //   WS_MINIMIZEBOX - create a window which has a minimize box
                                            //   WS_MAXIMIZEBOX - create a window which has a maximize box
        CW_USEDEFAULT,                      // 4th parameter : at which X COORDINATE of the desktop shall I show
                                            // the window? CW stands for CREATE WINDOW (as CS = Class Style and
                                            // WS = Window Style). CW_USEDEFAULT = "I do not know, you keep the
                                            // x wherever you want to keep it."
        CW_USEDEFAULT,                      // 5th parameter : at which Y COORDINATE shall I show the window?
                                            // Again - I do not know, you decide.
        CW_USEDEFAULT,                      // 6th parameter : how much WIDTH will the window have? I do not
                                            // know, you give the width you want to give.
                                            // (Later, when we do the bridging API, we will give our own here -
                                            // #define WIN_WIDTH 800 and we will pass WIN_WIDTH.)
        CW_USEDEFAULT,                      // 7th parameter : how much HEIGHT will the window have? I do not
                                            // know, you give the height you want to give.
                                            // (Later : #define WIN_HEIGHT 600 and we will pass WIN_HEIGHT.)
                                            // These four parameters are all int - x, y, width and height.
        NULL,                               // 8th parameter : the PARENT WINDOW HANDLE, type HWND. Every
                                            // process has a parent process. When you do not see the parent, the
                                            // process is not an orphan - the OS itself, or its agent called the
                                            // SHELL, takes its guardianship. So NULL here does NOT mean "it has
                                            // no father"; it means you are telling the OS : "I do not know my
                                            // parent process, so YOU are my parent - use the default desktop
                                            // window as my parent window."
                                            // You may also write the macro HWND_DESKTOP here, since your window
                                            // is shown on the desktop and the desktop window automatically
                                            // becomes the parent of your window. But do not foolishly conclude
                                            // that HWND_DESKTOP is internally NULL - the MEANING of both is the
                                            // same, the VALUE of both is not the same.
        NULL,                               // 9th parameter : the MENU HANDLE, type HMENU. When there is a menu
                                            // in your program, two things have to be given - the name of the
                                            // menu (above, in lpszMenuName of the class) and the handle of the
                                            // created menu (here). Our program will have no menu, so NULL.
        hInstance,                          // 10th parameter : the INSTANCE HANDLE. This one we DO have and it
                                            // MUST be given. The FIRST PARAMETER OF WinMain BECOMES THE TENTH
                                            // PARAMETER OF CreateWindow.
        NULL);                              // 11th parameter : the CREATION PARAMETER - if you want to give
                                            // something extra about this window. Its type is LPVOID = Long
                                            // Pointer to VOID i.e. far void *, and since it is a void * you can
                                            // give anything through it.
                                            // Its use : IF YOU WANT SOMETHING FROM WinMain TO BE USED IN
                                            // WndProc, THEN GIVE IT HERE. Do not immediately say "we can just
                                            // make a global variable" - global variables are not to be created
                                            // like "khiraapat"; only what is absolutely essential should be made
                                            // global.
    // VERY IMPORTANT : this window is NOT visible. This window is created in MEMORY.

    // show window
    // To make the window that has been created in memory visible, you have to give a separate
    // call to a separate Win32 API - ShowWindow().
    // 1st parameter : the handle of the window in memory - the hwnd that CreateWindow() gave.
    // 2nd parameter : HOW is it to be shown? You say "show it exactly the way the OS wants to
    // show it", and hence you pass the FOURTH PARAMETER OF WinMain as the SECOND PARAMETER OF
    // ShowWindow - iCmdShow (i = integer, cmd = command, show = to show).
    // You can change it : SW_MAXIMIZE (your window will be maximized - maximized, not full
    // screen; there is a difference between maximized and full screen), SW_MINIMIZE, SW_HIDE,
    // SW_NORMAL / SW_SHOWNORMAL. This SW stands for SHOW WINDOW, just as CW stands for
    // CREATE WINDOW.
    // The return value of ShowWindow is BOOL - the SDK's capital BOOL, not the C++ small bool.
    // Capital BOOL has capital TRUE and capital FALSE, which are internally #define 1 and
    // #define 0. Open ShowWindow in MSDN and see its return value yourself, without looking
    // at my face.
    ShowWindow(hwnd, iCmdShow);

    // update window to paint its background
    // The moment the window becomes visible, its background i.e. its CLIENT AREA must get
    // painted, and hence UpdateWindow() is called. It paints the background with the brush
    // you gave in the class - which for us is the WHITE_BRUSH (make it black there and it
    // will come black here).
    // In some programs on GitHub or in some books you will not see this call, and even then
    // the window gets painted nicely - but then the OS has to take that trouble. Why give the
    // OS the trouble when giving the call is possible? Are you going to play marbles with the
    // time you save by not writing UpdateWindow? Give the full call.
    // Its parameter : whose client area is to be updated - hwnd.
    UpdateWindow(hwnd);

    // Message Loop
    // The structure is done, the class is done, it is registered, the window is created in
    // memory, the window is shown, its background / client area is painted and the window has
    // become visible. Such a window will vanish in a flash - and it must, because that window
    // has no work. What IS the work of that window? To take the interactions done by the END
    // USER - because GUI IS ABOUT INTERACTIVITY : mouse actions, keyboard actions, joystick,
    // gamepad, voice, pen and touch actions. For that the window must stay in front
    // continuously and must be ready and eager to take those actions. So there is an INFINITE
    // LOOP related to messages, and hence it is called the MESSAGE LOOP.
    // THIS MESSAGE LOOP WORKS EXACTLY LIKE THE HEART, and hence it is also called the MESSAGE
    // PUMP :
    //     GetMessage()      = collect the deoxygenated blood from the whole body
    //     TranslateMessage()= send it to the lungs to be oxygenated
    //     DispatchMessage() = pump the oxygenated blood back to the whole body i.e. to WndProc
    // GetMessage() parameters :
    //   &msg  - msg was declared empty at the top of WinMain and has not been used anywhere in
    //           between; all its members are empty/garbage right now. You are sending its
    //           ADDRESS, so this is an OUT parameter - it goes empty and comes back FILLED.
    //           The MSG structure has mainly six members : hwnd (of which window the message
    //           is), message (which message it actually is), wParam (its word parameter),
    //           lParam (its long parameter), time (a DWORD - when this message came) and pt
    //           (a POINT with x and y - if this is a mouse message, its coordinates).
    //   NULL  - this is the HWND parameter. NULL here means ALL : the messages of YOUR window
    //           AND of YOUR CHILDREN's windows. If you write your own hwnd here, only your
    //           window's messages will come, not your children's. You may say "but my program
    //           will have no children, so I may as well write hwnd" - but THAT IS NOT A
    //           CONVENTION, and it is a strong convention : your window has no children today,
    //           it may have them tomorrow - do you want to remain childless forever? (Note :
    //           this NULL is for you and your children, NOT for your father - your father has
    //           his own WndProc, he will look after himself.)
    //   0, 0  - the third and the fourth parameter decide the RANGE of the messages you want -
    //           this is the minimum of that range and this is the maximum. When the minimum and
    //           the maximum are both given as zero, it means WE WANT ALL THE MESSAGES.
    // The return value of GetMessage() is BOOL - so long as it returns TRUE the loop keeps
    // running; the loop ends when GetMessage() returns FALSE.
    while(GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);     // send the filled message to be translated i.e. send it to the
                                    // lungs to be oxygenated
        DispatchMessage(&msg);      // dispatch the translated message to the whole body i.e. send it
                                    // to WndProc. THIS is HOW the OS sends the message to WndProc -
                                    // the answer is in its very name : DISPATCH.
    }

    // msg.wParam is the parameter that YOU gave to PostQuitMessage() below - there you gave 0,
    // so this is 0; give -1 to PostQuitMessage and msg.wParam will be -1.
    // msg.wParam is WPARAM i.e. WORD, WORD is internally UINT, UINT is internally unsigned int,
    // whereas the return value of WinMain is int - so an unsigned int has to be typecast into
    // int (down cast). Hence the (int) typecast.
    return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // code
    switch(iMsg)
    {
        // When you click on the close button of the window, or press Alt+F4, or click on the
        // system menu and choose Close, the OS internally sends WM_DESTROY.
        // PostQuitMessage() means : POST the message named WM_QUIT. And WM_QUIT IS THE ONLY
        // MESSAGE FOR WHICH GetMessage() RETURNS FALSE. So the moment WM_QUIT comes into the
        // message queue, GetMessage() quietly returns FALSE, the message loop is exited and
        // you come down to the return statement.
        // The parameter passed here (0) becomes msg.wParam of the MSG structure, and that
        // becomes the return value of WinMain.
        case WM_DESTROY : PostQuitMessage(0);
        break;

        default:
        break;
    }

    // Whatever messages you do NOT handle go to the DEFAULT WndProc of Windows - DefWindowProc.
    // See its parameters : they are exactly the same parameters as your WndProc's parameters -
    // HWND, UINT (iMsg), WPARAM, LPARAM.
    // And observe one more thing : whether the messages are handled by you (case ... break) or
    // not handled by you, ALL of them go to DefWindowProc anyway - just as all your sins and
    // all your merits go to Chitragupta. DefWindowProc is your Chitragupta : it takes your sins
    // as well as your merits and then decides what is to be done.
    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}
