/*
    ---------------------------------------------------------------------------------------
    २३ ऑगस्ट २०२६ - RTR7 - 05_HelloWorld : WM_PAINT आणि विंडोमध्ये Hello World
    ---------------------------------------------------------------------------------------

    कालच्या 04_Messages मधल्या पाच फाईली पुढे कॉपी करा. फक्त window.c मध्ये बदल.
    काल MessageBox वापरून मेसेजेस दाखवत होतो; आज ते सगळे मेसेज बॉक्स काढून टाकून
    खरं *रेंडरिंग* सुरू करतोय - विंडोच्या क्लायंट एरियामध्ये.

    आजपासून hbrBackground हा BLACK_BRUSH आहे (पूर्वी WHITE_BRUSH होता), कारण आता
    क्लायंट एरिया काळा हवा आणि त्यावर रंगीत टेक्स्ट दाखवायचं आहे.

    "हे सगळं रिटेन मोड रेंडरिंग आहे. WM_PAINT मध्ये जे काही तुम्ही केलंत - हॅलो वर्ल्ड,
     कलर्ड फॉन्ट वगैरे - ते सगळं रिटेन मोड रेंडरिंग आहे."
    (आणि म्हणूनच पुढे ओपन जीएलच्या वेळेला हा WM_PAINT आपण पूर्णपणे काढून टाकणार आहोत :
     "WM_PAINT इज नॉट गुड फॉर रेंडरिंग एपीआय.")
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

    // आजपासून काळा ब्रश - क्लायंट एरिया काळा हवा, त्यावर रंगीत टेक्स्ट दिसावं म्हणून.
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

    // मेसेज लूप
    // (कालचा WPARAM वाला मेसेज बॉक्स काढून टाकलेला आहे, आणि PostQuitMessage परत
    //  ० वर आणलेला आहे - "कायद्याने ते ० असायला पाहिजे".)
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

    // HDC = हँडल टू डिव्हाईस कॉन्टेक्स्ट.
    // विंडोनं रिप्रेझेंट केलेल्या ग्राफिक कार्डचा "स्पेशलिस्ट" - त्या डिव्हाईसची
    // अवस्था सांगणारा कॉन्टेक्स्ट, आणि त्याचा हँडल.
    HDC hdc;

    // PAINTSTRUCT - "एमएसडीएन सुद्धा याला ps म्हणतो, म्हणून मी पण ps."
    PAINTSTRUCT ps;

    // RECT = rectangle. "याला पण rc म्हणणं हे कन्व्हेन्शन आहे."
    RECT rc;

    // एम्प्टी ॲरे ब्रॅकेट - हे स्पॉट इनिशियलायझेशन आहे, म्हणून इथे [255] लिहायची
    // गरज नाही. (एम्प्टी ॲरे ब्रॅकेट पेअर इटसेल्फ इज अ पॉईंटर.)
    TCHAR str[] = TEXT("Hello World !!!");

    // कोड
    switch(iMsg)
    {
        // ---- कालचे सगळे मेसेज बॉक्स काढून टाकले, बॉडी रिकाम्या ठेवल्या ----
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
            switch(wParam)
            {
                case 'F':
                case 'f':
                break;

                default:
                break;
            }
        break;

        case WM_PAINT:
            /* -------------------------------------------------------------------
               हा कोड आधी WM_LBUTTONDOWN मध्ये होता  @ 1:01:04
               नंतर @ 1:35:57 ला त्याला WM_PAINT केला :
               "लेफ्ट माऊस क्लिक केल्यावरच होणार असा नाहीये, तर जेव्हा जेव्हा
                WM_PAINT येईल तेव्हा."
               ------------------------------------------------------------------- */

            // GetClientRect वरतीच ठेवायची.
            // @ 1:07:37 ला सरांनी मुद्दाम या दोन लाईनी स्वॅप करायला सांगितल्या -
            // आधी rectangle मिळवा, मग DC घ्या.
            //
            // GetClientRect विंडोचा *क्लायंट एरिया* चा rectangle rc मध्ये भरून देतं
            // (कॅप्शन बार, बॉर्डर वगैरे वगळून - तो NC म्हणजे नॉन-क्लायंट एरिया).
            GetClientRect(hwnd, &rc);

            // GetDC() चा आता BeginPaint() झाला.
            // "BeginPaint फक्त WM_PAINT मध्ये वापरायचं असतं. WM_PAINT च्या बाहेर
            //  जर तुम्हाला डीसी पाहिजे असेल, GetDC इज द राईट चॉईस."
            hdc = BeginPaint(hwnd, &ps);

            // जे टेक्स्ट काढणार त्याचा बॅकग्राऊंड पण मागच्या ब्रशसारखा करा -
            // म्हणजे तो ब्लेंड होईल. आपला hbrBackground काळा आहे, म्हणून इथेही
            // RGB(0, 0, 0) - काळा.
            //
            // RGB हा मॅक्रो आहे, आणि त्याची रेंज ० ते २५५ आहे (म्हणजे २५६ व्हॅल्यू)
            // प्रत्येक चॅनेलसाठी. (पुढे ओपन जीएलमध्ये हीच रेंज ०.० ते १.० फ्लोटिंग
            // होणार आहे - "अजिबात त्या २५५ आकड्यावर जाऊ नका" तेव्हा.)
            SetBkColor(hdc, RGB(0, 0, 0));

            // मॅट्रिक्स कॉम्बिनेशन - काळ्यावर हिरवं.
            SetTextColor(hdc, RGB(0, 255, 0));

            // DrawText चे पाच पॅरामीटर :
            //   hdc  - कुणाला सांगताय काढायला? स्पेशलिस्टला.
            //   str  - काय काढायचं?
            //   -1   - किती कॅरेक्टर काढायचे? -1 म्हणजे "सगळे कॅरेक्टर दाखव".
            //          इथे आकडा दिला असता तर तेवढेच कॅरेक्टर आले असते.
            //   &rc  - कुठल्या rectangle मध्ये काढायचं?
            //   फ्लॅग :
            //     DT_SINGLELINE - एकाच ओळीत
            //     DT_CENTER     - हॉरिझॉन्टली मध्यभागी
            //     DT_VCENTER    - व्हर्टिकली मध्यभागी
            //   (DT_VCENTER फक्त DT_SINGLELINE बरोबरच काम करतो.)
            DrawText(hdc, str, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

            // ReleaseDC() चा आता EndPaint() झाला.
            // हा BeginPaint ला कॉम्प्लिमेंटरी आहे, आणि त्याचेच पॅरामीटर घेतो.
            // (नेहमीचा नियम : जे उघडलं ते बंद करा, जे घेतलं ते परत द्या.)
            EndPaint(hwnd, &ps);
        break;

        case WM_CLOSE:
        break;

        case WM_DESTROY : PostQuitMessage(0);   // परत ० वर - कायद्याने ते ०च पाहिजे
        break;

        default:
        break;
    }

    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

/*
    ---------------------------------------------------------------------------------------
    रन
    ---------------------------------------------------------------------------------------
    काळ्या क्लायंट एरियाच्या बरोबर मध्यभागी हिरव्या रंगात "Hello World !!!" दिसलं पाहिजे.
    विंडो रिसाईज करा - टेक्स्ट मध्यभागीच राहतं, कारण प्रत्येक रिसाईजला WM_PAINT परत
    येतो आणि GetClientRect नवीन rectangle देतो.

    ---------------------------------------------------------------------------------------
    window-clean.c बद्दल  @ 48:24
    ---------------------------------------------------------------------------------------
    याच दिवशी सरांनी या फाईलची एक "clean" कॉपी वेगळी सेव्ह करायला सांगितली -
    window-clean.c. त्यात :
        - एकही ग्लोबल व्हेरिएबल नाही
        - कुठेही MessageBox नाही
        - WM_PAINT नाही
        - WM_ERASEBKGND नाही
        - आणि बरोब्बर आठ मेसेजेस, रिकाम्या बॉडीसह
    हीच फाईल पुढे २९ ऑगस्टला FullScreen चा स्टार्टिंग पॉईंट होणार आहे.
    ---------------------------------------------------------------------------------------
*/
