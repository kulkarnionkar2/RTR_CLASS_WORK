/*
    ---------------------------------------------------------------------------------------
    २३ ऑगस्ट २०२६ - RTR7 - 06_MCHW : Multi Coloured Hello World
    ---------------------------------------------------------------------------------------

    MCHW = M-ulti C-oloured H-ello W-orld.
    05_HelloWorld मधल्या फाईली पुढे कॉपी करा. फक्त window.c मध्ये बदल.

    उद्दिष्ट : कीबोर्डवरून R, G, B, C, M, Y दाबल्यावर "Hello World !!!" चा रंग
    बदलला पाहिजे.

        R -> Red        C -> Cyan
        G -> Green      M -> Magenta
        B -> Blue       Y -> Yellow

    "RGB आणि CMY - नवीन काही नाही. RGB माहितीच आहे, आणि CMY हे त्यांचे
     कॉम्प्लिमेंटरी रंग आहेत."

        रंग      =  R    G    B
        -------------------------
        Red      = 255,  0,   0
        Green    =  0,  255,  0
        Blue     =  0,   0,  255
        Cyan     =  0,  255, 255      (Green + Blue,  म्हणजे Red चा complement)
        Magenta  = 255,  0,  255      (Red + Blue,    म्हणजे Green चा complement)
        Yellow   = 255, 255,  0       (Red + Green,   म्हणजे Blue चा complement)

    या लेसनमधली मुख्य नवीन गोष्ट : InvalidateRect() - म्हणजे ओएसला *फोर्स* करून
    WM_PAINT मागवणं.

    ही डिरेक्टरी पुढच्या आठवड्याचा (२९ ऑगस्ट - FullScreen) स्टार्टिंग पॉईंट आहे.
    इथेच build.bat तयार झाली @ 42:27 आणि window-clean.c सेव्ह झाली @ 48:24.
    ---------------------------------------------------------------------------------------
*/

// हेडर फाईल फॉर विंडोज एपीआय फंक्शन्स
#include <Windows.h>

// आत्ता बनवलेली लोकल हेडर फाईल. "" वापरतात जेव्हा फाईल लोकल असते.
#include "window.h"

// मॅक्रोज
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// ग्लोबल फंक्शन डिक्लेरेशन
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// ग्लोबल व्हेरिएबल डिक्लेरेशन
//
// i = इंटिजर (हंगेरियन नोटेशन).
// हा ग्लोबल का? कारण तो WM_CHAR मध्ये *सेट* होतो आणि WM_PAINT मध्ये *वाचला* जातो -
// दोन वेगवेगळ्या केसेसमध्ये. लोकल असता तर प्रत्येक कॉलला तो रीसेट झाला असता.
//
// -१ नं मुद्दाम इनिशियलाईज केला :
// "नुसता सेमीकोलन ठेवला असता तर by default ० झाला असता, पण मला -१ पाहिजे."
// का -१? कारण विंडो पहिल्यांदा येते तेव्हा युजरनं अजून कुठलीच की दाबलेली नसते;
// तेव्हा खालच्या if-else लॅडरमध्ये तो शेवटच्या else ला जावा आणि पांढरा रंग यावा.
int iPaintFlag = -1;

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
    wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;
    wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MY_ICON));

    RegisterClassEx(&wndclass);

    //----------------- सेंटरिंग -----------------
    int iscreenWidth = GetSystemMetrics(SM_CXSCREEN);
    int iscreenHeight = GetSystemMetrics(SM_CYSCREEN);

    hwnd = CreateWindow(szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW,
        iscreenWidth / 2  - WIN_WIDTH / 2,  // x कोऑर्डिनेट
        iscreenHeight / 2 - WIN_HEIGHT / 2, // y कोऑर्डिनेट
        WIN_WIDTH,                          // विड्थ
        WIN_HEIGHT,                         // हाईट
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
    // व्हेरिएबल डिक्लेरेशन
    HDC hdc;                                // ग्राफिक कार्डचा "स्पेशलिस्ट"
    PAINTSTRUCT ps;                         // एमएसडीएन सुद्धा याला ps म्हणतो
    RECT rc;                                // rect = rectangle, याला rc म्हणणं कन्व्हेन्शन
    TCHAR str[] = TEXT("Hello World !!!");  // स्पॉट इनिशियलायझेशन, म्हणून [255] नाही

    // कोड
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
            // अल्फाबेटिक कीजसाठी WM_CHAR - म्हणूनच R/G/B/C/M/Y इथे हॅन्डल होतात.
            switch(wParam)
            {
                case 'F':
                case 'f':
                break;

                // ---- RGB आणि CMY ----
                // "नवीन काही नाही - RGB माहितीच आहे, आणि CMY हे त्यांचे
                //  कॉम्प्लिमेंटरी रंग आहेत."

                case 'R':
                case 'r':
                    iPaintFlag = 1;

                    /* -----------------------------------------------------------
                       InvalidateRect() - या लेसनमधली मुख्य नवीन गोष्ट
                       -----------------------------------------------------------
                       यानं आपण ओएसला *फोर्स* करतोय WM_PAINT पाठवायला :
                       "ओएस, माझ्या विंडोचा rectangle invalid कन्सिडर कर."
                       तो खरंतर valid आहे! पण आपण मुद्दाम फोर्स करतोय, कारण फ्लॅग
                       बदलला असला तरी ओएस स्वतःहून repaint करणार नाही.

                       तीन पॅरामीटर :
                         hwnd  - कुठली विंडो invalid करायची
                         NULL  - "पूर्ण क्लायंट एरिया" (rectangle दिला असता तर
                                 फक्त तेवढाच भाग invalid झाला असता)
                         TRUE  - बॅकग्राऊंड इरेज कर (नाहीतर जुनं टेक्स्ट तसंच
                                 राहून त्यावर नवीन येईल)

                       ---- सरांचा इशारा ----
                       "हे प्रत्येक case च्या *आत* लिहायचं आहे. switch च्या *बाहेर*
                        ठेवलं तर कुठल्याही की ला जाईल - that's bad practice,
                        bad, bad, bad."
                       ----------------------------------------------------------- */
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'G':
                case 'g':
                    iPaintFlag = 2;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'B':
                case 'b':
                    iPaintFlag = 3;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'C':
                case 'c':
                    iPaintFlag = 4;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'M':
                case 'm':
                    iPaintFlag = 5;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                case 'Y':
                case 'y':
                    iPaintFlag = 6;
                    InvalidateRect(hwnd, NULL, TRUE);
                break;

                default:
                    // वरच्या सहापैकी कुठलीच की नसेल तर परत -१ - म्हणजे पांढरा.
                    iPaintFlag = -1;
                break;
            }
        break;

        case WM_PAINT:
            // आधी rectangle मिळवा, मग DC घ्या (सरांनी @ 1:07:37 ला मुद्दाम या दोन
            // लाईनी स्वॅप करायला सांगितल्या होत्या).
            GetClientRect(hwnd, &rc);

            // GetDC() चा WM_PAINT मध्ये BeginPaint() होतो.
            hdc = BeginPaint(hwnd, &ps);

            // टेक्स्टचा बॅकग्राऊंड मागच्या ब्रशसारखाच काळा - म्हणजे तो ब्लेंड होईल.
            SetBkColor(hdc, RGB(0, 0, 0));

            /* -----------------------------------------------------------------
               if - else if चा लॅडर.
               जागा : SetBkColor च्या *खाली* आणि DrawText च्या *वरती*.
               ----------------------------------------------------------------- */
            if (iPaintFlag == 1)
                SetTextColor(hdc, RGB(255, 0, 0));        // लाल
            else if (iPaintFlag == 2)
                SetTextColor(hdc, RGB(0, 255, 0));        // हिरवा
            else if (iPaintFlag == 3)
                SetTextColor(hdc, RGB(0, 0, 255));        // निळा
            else if (iPaintFlag == 4)
                SetTextColor(hdc, RGB(0, 255, 255));      // सायन    = हिरवा + निळा
            else if (iPaintFlag == 5)
                SetTextColor(hdc, RGB(255, 0, 255));      // मजेंटा  = लाल + निळा
            else if (iPaintFlag == 6)
                SetTextColor(hdc, RGB(255, 255, 0));      // पिवळा   = लाल + हिरवा
            else
                // पांढरा - विंडो पहिल्यांदा येते तेव्हा iPaintFlag -१ असतो,
                // म्हणून पहिल्या खेपेला इथेच येतो.
                SetTextColor(hdc, RGB(255, 255, 255));

            // -1 म्हणजे "सगळे कॅरेक्टर दाखव".
            // DT_SINGLELINE - एका ओळीत, DT_CENTER - हॉरिझॉन्टली मध्ये,
            // DT_VCENTER - व्हर्टिकली मध्ये (हा फक्त SINGLELINE बरोबरच चालतो).
            DrawText(hdc, str, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

            // ReleaseDC() चा WM_PAINT मध्ये EndPaint() होतो - BeginPaint ला
            // कॉम्प्लिमेंटरी, आणि तेच पॅरामीटर.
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

/*
    ---------------------------------------------------------------------------------------
    build.bat  @ 42:27  (याच दिवशी तयार झाली)
    ---------------------------------------------------------------------------------------
        cl.exe  /c /EHsc window.c
        rc.exe  window.rc
        link.exe window.obj window.res user32.lib gdi32.lib /SUBSYSTEM:WINDOWS

    कमांड प्रॉम्प्टवर फक्त  b + Tab + Enter  केलं की तिन्ही कमांड चालतात.

    ---------------------------------------------------------------------------------------
    रन
    ---------------------------------------------------------------------------------------
    विंडो येते - काळ्या पार्श्वभूमीवर पांढरं "Hello World !!!" (iPaintFlag = -१).
    आता R, G, B, C, M, Y दाबा - प्रत्येक वेळी रंग बदलतो.
    कसं? की दाबली -> WM_CHAR -> iPaintFlag सेट -> InvalidateRect() -> ओएस
    WM_PAINT पाठवते -> लॅडर नवीन रंग निवडतो -> DrawText तो रंग वापरतो.

    ---------------------------------------------------------------------------------------
    window-clean.c  @ 48:24
    ---------------------------------------------------------------------------------------
    याच डिरेक्टरीत या फाईलची "clean" कॉपी वेगळी सेव्ह करायची :
        - एकही ग्लोबल व्हेरिएबल नाही (iPaintFlag गेला)
        - कुठेही MessageBox नाही
        - WM_PAINT नाही
        - WM_ERASEBKGND नाही
        - आणि बरोब्बर आठ मेसेजेस, रिकाम्या बॉडीसह
    हीच फाईल पुढे २९ ऑगस्टला FullScreen चा स्टार्टिंग पॉईंट होणार आहे -
    तिथे तिला window.c असं रीनेम करायचं.
    ---------------------------------------------------------------------------------------
*/
