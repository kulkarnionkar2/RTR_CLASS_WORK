/*
    ---------------------------------------------------------------------------------------
    २२ ऑगस्ट २०२६ - RTR7 - 03_Icon  @ 36:10 - 87:40
    ---------------------------------------------------------------------------------------

    window.c पुढे कॉपी करा, आणि तुमची स्वतःची ४८ x ४८ ची something.ico फाईल
    या डिरेक्टरीमध्ये आणा.

    या लेसनमध्ये तीन फाईली लागतात :
        window.h   - नवीन  (File > New > Visual C++ > Header File)
        window.rc  - नवीन  (Text File म्हणून तयार करा, मग Save As करून .rc एक्स्टेंशन)
        window.c   - यात फक्त तीन बदल

    ---------------------------------------------------------------------------------------
    window.h  (नवीन फाईल)
    ---------------------------------------------------------------------------------------
        #pragma once

        #define MY_ICON 100

    #pragma once म्हणजे : "जर हीच हेडर फाईल अनेकदा इंक्लुड झाली - डायरेक्टली किंवा
    इनडायरेक्टली - तर ती एकदाच कन्सिडर कर." (नाहीतर रीडेफिनेशनच्या एरर येतात.)
    MY_ICON ला १०० ही युनिक व्हॅल्यू दिलेली आहे.

    ---------------------------------------------------------------------------------------
    window.rc  (नवीन फाईल)
    ---------------------------------------------------------------------------------------
        #include "Window.h"

        MY_ICON ICON MacRoBoT_transition_01.ico

    हे असं वाचायचं : "एसडीके, माझी MacRoBoT_transition_01.ico घे, तिच्यापासून एक ICON
    रिसोर्स बनव, आणि त्याला MY_ICON ही युनिक व्हॅल्यू दे."
    डबल कोट का? कारण ती हेडर फाईल *तुमच्या स्वतःच्या* डिरेक्टरीमध्ये आहे, एसडीकेच्या
    पाथवर नाही.
    ---------------------------------------------------------------------------------------
*/

// हेडर फाईल फॉर विंडोज एपीआय फंक्शन्स
#include <Windows.h>

// ---- बदल १ ----
// आत्ता बनवलेली लोकल हेडर फाईल. "" वापरतात जेव्हा फाईल लोकल असते
// (म्हणजे तुमच्या स्वतःच्या डिरेक्टरीमध्ये असते, एसडीकेच्या इंक्लुड पाथवर नाही).
# include "window.h"

// मॅक्रोज
// ८०० बाय ६०० = ४:३, VGA रेशो, रेड बुकमधून घेतलेला.
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// ग्लोबल फंक्शन डिक्लेरेशन
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // व्हेरिएबल डिक्लेरेशन
    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_OSK");

    // कोड
    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = CS_HREDRAW | CS_VREDRAW;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);

    /* -----------------------------------------------------------------------------
       बदल २ आणि बदल ३ - दोन्ही आयकॉनचे मेंबर
       -----------------------------------------------------------------------------
       पूर्वी हे दोन्ही असे होते :
            wndclass.hIcon   = LoadIcon(NULL, IDI_APPLICATION);
            wndclass.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

       तिथला NULL चा अर्थ होता : "माझ्याकडे आयकॉन नाहीये, तुझा डिफॉल्ट मला दे."
       आता मात्र आपल्याकडे स्वतःचा आयकॉन आहे! म्हणून NULL च्या जागी hInstance द्यायचा -
       जो WinMain चा पहिलाच पॅरामीटर आहे. (म्हणजे "हा आयकॉन *माझ्या* या इन्स्टन्समध्ये
       एम्बेड केलेला आहे, तिथून घे.")
       ----------------------------------------------------------------------------- */

    // MAKEINTRESOURCE हा एक मॅक्रो आहे :
    // "माझ्या MY_ICON ला इंटिजर इक्विव्हॅलंट बनवतो कोण? => MAKEINTRESOURCE"
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));

    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;

    // hIconSm - हा WNDCLASSEX चा बारावा (शेवटचा) मेंबर आहे. WNDCLASS मध्ये तो नव्हता;
    // EX मध्ये cbSize (पहिला) आणि hIconSm (शेवटचा) हे दोनच नवीन ॲड झाले - म्हणूनच
    // मुद्दाम एक पहिल्यांदा आणि एक शेवटी ठेवलेला आहे.
    wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));

    RegisterClassEx(&wndclass);

    //----------------- सेंटरिंग (कालचंच, जसंच्या तसं) -----------------
    // SM_CXSCREEN => SM = System Metrics + "स्क्रीनचा x दे"
    int iscreenWidth = GetSystemMetrics(SM_CXSCREEN);
    // SM_CYSCREEN => SM = System Metrics + "स्क्रीनचा y दे"
    int iscreenHeight = GetSystemMetrics(SM_CYSCREEN);

    // लॉजिक : फरशीचा मध्य वजा रुमालाचा मध्य.
    hwnd = CreateWindow(szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW,
        iscreenWidth / 2  - WIN_WIDTH / 2,  // <==== पूर्वी होतं ==== CW_USEDEFAULT   // x
        iscreenHeight / 2 - WIN_HEIGHT / 2, // <==== पूर्वी होतं ==== CW_USEDEFAULT   // y
        WIN_WIDTH,                          // <==== पूर्वी होतं ==== CW_USEDEFAULT   // विड्थ
        WIN_HEIGHT,                         // <==== पूर्वी होतं ==== CW_USEDEFAULT   // हाईट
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
    switch(iMsg)
    {
        case WM_DESTROY : PostQuitMessage(0);
        break;

        default:
        break;
    }

    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

/*
    ---------------------------------------------------------------------------------------
    बिल्ड - आता तीन कमांड
    ---------------------------------------------------------------------------------------
        cl.exe  /c /EHsc window.c
        rc.exe  window.rc
        link.exe window.obj window.res user32.lib gdi32.lib /SUBSYSTEM:WINDOWS

    काय होतं :
        .c   ->  .obj    cl.exe नं  (कंपायलर)
        .rc  ->  .res    rc.exe नं  (रिसोर्स कंपायलर)
        आणि लिंकर तो .res त्या .obj च्या डोक्यावर एम्बेड करतो.

    ---------------------------------------------------------------------------------------
    आयकॉन तीन ठिकाणी दिसतो
    ---------------------------------------------------------------------------------------
        १. विंडोच्या डाव्या वरच्या कोपऱ्यात (कॅप्शन बारमध्ये)
        २. टास्कबारमध्ये
        ३. एक्सप्लोररमध्ये - हा तिसरा ओएस पहिल्या दोघांवरनं काढून घेते.

    ---------------------------------------------------------------------------------------
    साईड नोट
    ---------------------------------------------------------------------------------------
    /EMBED हा विंडोजचा डिफॉल्ट आहे - रिसोर्स एक्झिक्युटेबलच्या आत जातो.
    /LINKRESOURCE केलं तर रिसोर्स बाहेरच राहतो.
    लिनक्स आणि मॅक याच्या बरोबर उलट्या बाजूला डिफॉल्ट ठेवतात.
    ---------------------------------------------------------------------------------------
*/
