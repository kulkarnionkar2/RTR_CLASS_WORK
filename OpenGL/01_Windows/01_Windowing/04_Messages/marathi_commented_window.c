/*
    ---------------------------------------------------------------------------------------
    २२ ऑगस्ट २०२६ - RTR7 - 04_Messages : आठ मेसेजेस  @ 1:45:16 - 2:50:57
    ---------------------------------------------------------------------------------------

    पुढे कॉपी करा : window.c, window.rc, window.h, something.ico
    फक्त window.c मध्येच बदल करायचे आहेत.

    ---------------------------------------------------------------------------------------
    त्याआधी : printf ला पर्याय म्हणून MessageBox  @ 1:28:00 - 1:45:00
    ---------------------------------------------------------------------------------------
    हे फळ्यावर शिकवलं, वेगळी डिरेक्टरी नाही. जीयूआय प्रोग्राममध्ये printf व्यवस्थित
    कंपाईल होतो - पण काहीच दाखवत नाही.

    लिटरल स्ट्रिंगसाठी :
        printf("Hello World\n");
        MessageBox(hwnd, TEXT("Hello World"), TEXT("Message"), MB_OK);

    फॉरमॅट केलेल्या व्हॅल्यूसाठी - दोन्ही जगात दोन-दोन लाईनी :
        int num = 5;                     |   TCHAR str[255];
        printf("%d\n", num);             |   wsprintf(str, TEXT("%d"), num);
                                         |   MessageBox(hwnd, str, TEXT("Num"), MB_OK);

    MessageBox चे पॅरामीटर : पॅरेंट विंडोचा हँडल (मेसेज बॉक्सचा स्वतःचा हँडल *नाही*),
    टेक्स्ट, कॅप्शन, आणि बटन/आयकॉनचे फ्लॅग.
    wsprintf = वाईड-कॅरेक्टर sprintf. (sprintf म्हणजे printf-टू-स्ट्रिंग,
    fprintf म्हणजे printf-टू-फाईल.)
    जीयूआय स्ट्रिंगमध्ये \n टाकायचा नाही - तिथे त्याला काहीच अर्थ नाही.

    ---------------------------------------------------------------------------------------
    सांगितलेले नियम आणि इशारे
    ---------------------------------------------------------------------------------------
    - WM_CREATE नेहमी विंडो तयार झाल्यावरचा *पहिला* मेसेज म्हणून येतो, आणि *एकदाच*
      येतो. सगळं इनिशियलायझेशन इथेच.
    - WM_CLOSE हा WM_DESTROY च्या *आधी* येतो. कन्व्हेन्शन : WM_CREATE मध्ये इनिशियलाईज
      करा, WM_CLOSE मध्ये फ्री / अनइनिशियलाईज करा.
    - MessageBox कधीही या मेसेजेसमध्ये टाकायचा नाही : WM_MOUSEMOVE, WM_MOVE,
      WM_SETFOCUS, WM_KILLFOCUS, आणि WM_PAINT (कुठल्याही परिस्थितीत नाही).
      कारण MessageBox स्वतःच एक वेगळी विंडो आहे - म्हणूनच तो फोकसचे मेसेज मोडतो.
    - विंडोजच्या साधारण ३५०-६०० मेसेजेसपैकी हे आठच मेसेजेस आपल्याला डायरेक्ट टेक्स्चर
      पर्यंत घेऊन जातात.

    ---------------------------------------------------------------------------------------
    Sent विरुद्ध Posted मेसेजेस  (शेवटची १५ मिनिटं - "सर्वात महत्त्वाचा भाग")
    ---------------------------------------------------------------------------------------
    Sent   = फोन कॉल. ओएस WndProc ला डायरेक्ट कॉल करते - प्रोसेसिंग नाही, मेसेज लूप
             नाही.  उदा. WM_CREATE, WM_SIZE, WM_DESTROY
    Posted = पत्र. तो मेसेज पूलमध्ये जातो; GetMessage तो HWND नुसार सक्क करते,
             TranslateMessage त्याला प्रोसेस करते, आणि DispatchMessage तो
             wndclass.lpfnWndProc मार्फत WndProc ला पोहोचवते.
             उदा. WM_KEYDOWN, WM_CHAR

    - सगळे हार्डवेअर मेसेजेस posted असतात; पण सगळे posted मेसेज हार्डवेअर मेसेज नसतात -
      WM_QUIT आणि WM_PAINT हे ओएस-स्पेशल आहेत आणि तेही posted आहेत.
    - Sending जास्त फास्ट आहे; पण posting जास्त *महत्त्वाचं* आहे - कारण ॲप्लिकेशनला
      जिवंत ठेवणारी मेसेज लूप फक्त posted मेसेजेसनाच सर्व्ह करते, आणि WM_QUIT स्वतः
      posted आहे.
    - Sent मेसेज कधीच येत नाही जोपर्यंत डिस्पॅच केलेला मेसेज DefWindowProc मधून परत
      येत नाही.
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
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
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

    /* -----------------------------------------------------------------------------
       मेसेज लूपच्या क्लोजिंग ब्रेस नंतर, return च्या वरती
       -----------------------------------------------------------------------------
       PostQuitMessage() चा पॅरामीटर इथे msg.wParam म्हणून परत येतो - ते सिद्ध
       करण्यासाठी हा मेसेज बॉक्स.

       पहिला पॅरामीटर NULL आहे, hwnd *नाही* : इथपर्यंत विंडो ऑलरेडी डिस्ट्रॉय झालेली
       असते, त्यामुळे hwnd दिला तर काहीच दिसणार नाही. NULL म्हणजे डेस्कटॉप हा पॅरेंट.

       (%u वापरलं असतं तर कास्ट करायची गरजही पडली नसती, कारण WPARAM अनसाईन्ड आहे.)
       ----------------------------------------------------------------------------- */
    TCHAR str[255];
    wsprintf(str, TEXT("%d"), (int)msg.wParam);
    MessageBox(NULL, str, TEXT("WPARAM"), MB_OK);

    return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // कोड
    // आठ मेसेजेस, आणि त्यातले सहा मेसेज बॉक्स.
    switch(iMsg)
    {
        case WM_CREATE:
            // विंडो तयार झाल्यावरचा पहिला मेसेज, आणि तो फक्त *एकदाच* येतो -
            // म्हणून सगळं इनिशियलायझेशन इथेच करायचं.
            // (हा SENT मेसेज आहे - फोन कॉलसारखा, मेसेज लूपमधून जातच नाही. म्हणूनच
            //  विंडो दिसण्याच्या *आधीच* हा मेसेज बॉक्स येतो.)
            MessageBox(hwnd, TEXT("WM_CREATE is received"), TEXT("Message"), MB_OK);
        break;

        case WM_SETFOCUS:
            // मुद्दाम इथे मेसेज बॉक्स *नाही* - कारण मेसेज बॉक्स स्वतःच एक विंडो आहे,
            // आणि तो इथे टाकला की तोच फोकस घेतो, मग परत WM_KILLFOCUS येतो, मग परत
            // WM_SETFOCUS... म्हणजे फोकसचे मेसेजच मोडून जातात.
        break;

        case WM_KILLFOCUS:
            // मुद्दाम मेसेज बॉक्स नाही - WM_SETFOCUS सारखंच कारण.
        break;

        case WM_SIZE:
            // हाही SENT मेसेज आहे.
            MessageBox(hwnd, TEXT("WM_SIZE is received"), TEXT("Message"), MB_OK);
        break;

        case WM_KEYDOWN:
            // नॉन-अल्फाबेटिक कीजसाठी WM_KEYDOWN.
            // (हा POSTED मेसेज आहे - हार्डवेअर मेसेज.)
            switch(wParam)
            {
                case VK_ESCAPE:   // VK = व्हर्च्युअल की कोड. पूर्ण यादी एमएसडीएनवर आहे.
                    MessageBox(hwnd, TEXT("WM_KEYDOWN : Escape key is pressed"), TEXT("Message"), MB_OK);
                break;

                default:
                break;
            }
        break;

        case WM_CHAR:
            // अल्फाबेटिक कीजसाठी WM_CHAR.
            // का? कारण पुढे F / L / T / A या कीजनी अनुक्रमे fullscreen / light /
            // texture / animation टॉगल करणार आहोत.
            switch(wParam)
            {
                case 'F':
                case 'f':         // फॉल-थ्रू, मुद्दाम - मोठा F असो वा छोटा f, तेच काम.
                    MessageBox(hwnd, TEXT("WM_CHAR : F key is pressed"), TEXT("Message"), MB_OK);
                break;

                default:
                break;
            }
        break;

        case WM_CLOSE:
            // WM_CLOSE आधी येतो, WM_DESTROY नंतर.
            // कन्व्हेन्शन : WM_CREATE मध्ये इनिशियलाईज करा, WM_CLOSE मध्ये फ्री करा.
            MessageBox(hwnd, TEXT("WM_CLOSE is received"), TEXT("Message"), MB_OK);
        break;

        case WM_DESTROY:
            MessageBox(hwnd, TEXT("WM_DESTROY is received"), TEXT("Message"), MB_OK);

            // कायद्याने हे 0 असायला पाहिजे. इथे 100 फक्त हे सिद्ध करण्यासाठी की
            // PostQuitMessage() चा हा पॅरामीटर मेसेज लूपमध्ये msg.wParam मधून परत येतो.
            // सरांनी सांगितलं की ते नंतर परत 0 करणार आहेत.
            PostQuitMessage(100);
        break;

        default:
        break;
    }

    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

/*
    ---------------------------------------------------------------------------------------
    बिल्ड - 03_Icon सारख्याच तीन कमांड
    ---------------------------------------------------------------------------------------
        cl.exe  /c /EHsc window.c
        rc.exe  window.rc
        link.exe window.obj window.res user32.lib gdi32.lib /SUBSYSTEM:WINDOWS

    ---------------------------------------------------------------------------------------
    रन करून प्रत्यक्ष दिसलेला क्रम
    ---------------------------------------------------------------------------------------
        WM_CREATE   (विंडो दिसण्याच्या आधी, आणि बरोब्बर एकदाच)
             |
        WM_SIZE
             |
        विंडो दिसते
             |
        Escape / F कीज दाबल्यावर त्यांचे बॉक्स
             |
        बंद करताना :  WM_CLOSE  ->  WM_DESTROY  ->  WPARAM चा बॉक्स (100 दाखवतो)

    ---------------------------------------------------------------------------------------
    पुढच्या सेशनसाठी
    ---------------------------------------------------------------------------------------
    - बिटवाईज ऑपरेटर उजळणी करा - OR आणि टिल्ड (~) दोन्ही. उद्या किंवा लवकरच लागतील.
      (युनियन नंतर लागेल, X Window साठी.)
    - उद्या : WM_PAINT आणि विंडोमध्ये Hello World, आणि वेळ मिळाला तर फुल स्क्रीन.
    ---------------------------------------------------------------------------------------
*/
