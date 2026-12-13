/*
    ---------------------------------------------------------------------------------------
    २९ ऑगस्ट २०२६ - RTR7 - FullScreen  @ 49:26 - 3:16:02
    ---------------------------------------------------------------------------------------

    01_Windowing च्या आत नवीन डिरेक्टरी : FullScreen.
    कालच्या (२३ ऑगस्ट) MCHW डिरेक्टरीमधून पाच फाईली पुढे उचला :
        window-clean.c  ->  रीनेम करून window.c   (सेव्ह केलेली २३ ऑगस्ट @ 48:24)
        window.rc, window.h, something.ico          (आयकॉन लेसन, २२ ऑगस्ट)
        build.bat                                    (तयार केलेली २३ ऑगस्ट @ 42:27)

    "clean" म्हणजे काय? (सरांनी परत यादी दिली @ 53:52 - 56:35) :
      - एकही ग्लोबल व्हेरिएबल नाही (iPaintFlag गेला)
      - कुठेही MessageBox नाही
      - WM_PAINT नाही
      - WM_ERASEBKGND नाही
      - आणि बरोब्बर आठ मेसेजेस, रिकाम्या बॉडीसह :
        WM_CREATE, WM_SETFOCUS, WM_KILLFOCUS, WM_SIZE, WM_KEYDOWN (आतला स्विच,
        VK_ESCAPE), WM_CHAR (आतला स्विच, 'F'/'f' फॉल-थ्रू), WM_CLOSE, WM_DESTROY

    (ऋषिकेशनं WM_ERASEBKGND मधून ० रिटर्न केला होता @ 50:00 - ते स्वतःमध्ये बरोबर आहे,
     पण "मुळात आपण इरेज बीकेजीएनडी वापरायचा नाहीये" - RTR6 पासून तो काढून टाकलेला आहे.)

    ---------------------------------------------------------------------------------------
    अल्गोरिदम - कोड लिहायच्या *आधी* डिक्टेट केलेला  @ 1:00:45 - 1:15:32
    ---------------------------------------------------------------------------------------
    "आजचं दुसरं लेसन म्हणजे अल्गोरिदमचं कोडमध्ये रूपांतर कसं करायचं." आधी इंग्रजी स्टेप्स
    वहीत लिहून घ्यायच्या, मग त्या स्टेप्सवर कोड लिहायचा. (सरांनी स्वतः @ 1:12:58 ला
    परत वाचून हा फायनल क्रम दिला.)

      १.  Make our window using EXTENDED style to hide the taskbar, and also set
          window styles accordingly.
      २.  Check whether we are already in full screen or not. If not,
      ३.  Get your current window style.
      ४.  Check whether this style contains WS_OVERLAPPEDWINDOW. If yes,
      ५.  Get current window placement.
      ६.  Get current monitor information.
      ७.  If both above are obtained, then
      ८.  Remove WS_OVERLAPPEDWINDOW from the current style.
      ९.  Set window position to the obtained monitor dimensions.
      १०. Usually in full screen the cursor is hidden, so hide the cursor.
      ११. But if the window is already full screen, then
      १२. Again add WS_OVERLAPPEDWINDOW into the style.
      १३. Set the window placement back to the original.
      १४. Set the window position accordingly as before.
      १५. Start showing the cursor which was hidden.

    स्टेप १ ही ॲक्सेसरी स्टेप आहे आणि ती WinMain मध्ये उतरते; स्टेप २ पासून पुढच्या
    सगळ्या toggleFullScreen() च्या आत राहतात.

    "मी एआय नाहीये... जसं सुचेल आणि जसं महत्त्वाचं वाटेल तसं मी सांगत जातो."

    आजच्या पूर्ण लेसनमध्ये सर फळ्यावरती गेलेच नाहीत, मुद्दाम :
    "म्हणून तर मी फळ्यावरती नाही गेलेलो आहे, मुद्दाम - तुम्हाला तुम्ही कुठे आहात हे
     तुमचं तुम्हाला कळावं."
    ---------------------------------------------------------------------------------------
*/

// हेडर फाईल्स
#include <Windows.h>

// आत्ता बनवलेली लोकल हेडर फाईल. "" वापरतात जेव्हा फाईल लोकल असते.
#include "window.h"

// मॅक्रोज
// ८०० बाय ६०० = ४:३, VGA रेशो, रेड बुकमधून घेतलेला.
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// ग्लोबल फंक्शन डिक्लेरेशन
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// ग्लोबल व्हेरिएबल डिक्लेरेशन
//
// ghwnd - "g फॉर ग्लोबल"  @ 1:37:00 - 1:42:10
// "= NULL स्ट्रिक्टली गरजेचं नाही - ते डिफॉल्ट झिरोच होईल आणि NULL हा ० ला
//  #define केलेला आहे - पण ठेवा."
// हे का लागतं? toggleFullScreen() हे UDF आहे जे WinMain च्या बाहेर आहे आणि WndProc
// च्या पण बाहेर आहे, त्यामुळे त्याला दोघांपैकी कुणाचाही hwnd दिसत नाही. म्हणून तोच
// हँडल आता तीन ठिकाणी राहतो.
HWND ghwnd = NULL;

// b स्मॉल (BOOL आहे म्हणून), F कॅपिटल आणि S कॅपिटल - हंगेरियन.
BOOL bFullScreen = FALSE;      // by default आपली विंडो नॉर्मल आहे, फुल स्क्रीन नाही

// dw स्मॉल, S कॅपिटल. HWND इंटरनली ३२ बिट लॉंग आहे, म्हणून DWORD.
DWORD dwStyle;                 // विंडोची करंट स्टाईल यात घेऊ

// wp - एमएसडीएनचं शॉर्ट नाव. Prev हा hPrevInstance सारखा - "आधीचा".
WINDOWPLACEMENT wpPrev;        // फुल स्क्रीन होण्याआधीची प्लेसमेंट यात सेव्ह करून ठेवू

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // व्हेरिएबल डिक्लेरेशन
    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_OSK");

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

    /* -----------------------------------------------------------------------------
       स्टेप १ : MAKE OUR WINDOW USING EXTENDED STYLE TO HIDE THE TASKBAR, AND ALSO
                 SET WINDOW STYLES ACCORDINGLY.
       -----------------------------------------------------------------------------
       CreateWindow मध्ये पाच बदल  @ 1:24:31 - 1:36:50
       सरांनी स्वतः मोजून सांगितले : नावाचा बदल, एक नवीन पॅरामीटर, आणि तीन नवीन स्टाईल.

       "CreateWindow ला ११ पॅरामीटर आहेत, CreateWindowEx ला १२, आणि *पहिला* नवीन आहे -
        szAppName खाली ढकला आणि त्याच्या वर हा घुसवा."
       ----------------------------------------------------------------------------- */
    hwnd = CreateWindowEx(WS_EX_APPWINDOW,   // बदल १ : नाव -> ...Ex   बदल २ : नवीन पहिला पॅरामीटर
        szAppName,
        TEXT("RTR7_OSK"),
        WS_OVERLAPPEDWINDOW |

        // बदल ३ : "माझ्या खालच्या चाइल्ड विंडोजना क्लिप कर मी वर येताना" -
        //          "कागद क्लिप करता तसं".
        WS_CLIPCHILDREN |

        // बदल ४ : तेच सिबलिंग्जसाठी.
        //          स्पेलिंग नोट : children हा शब्द आधीच अनेकवचनी आहे (extra s नाही),
        //          पण siblings ला मात्र s लागतो.
        WS_CLIPSIBLINGS |

        // बदल ५
        WS_VISIBLE,

        iscreenWidth / 2 - WIN_WIDTH / 2,     // x कोऑर्डिनेट
        iscreenHeight / 2 - WIN_HEIGHT / 2,   // y कोऑर्डिनेट
        WIN_WIDTH,                            // विड्थ
        WIN_HEIGHT,                           // हाईट
        NULL,
        NULL,
        hInstance,
        NULL);
    /*
       WS_EX_APPWINDOW का?
       "ॲप विंडो झेड-ऑर्डरमध्ये टॉपमोस्ट बसते, म्हणून ती टास्कबार झाकते. साधी WS_
        स्टाईल ते करू शकत नाही."

       ---- झेड-ऑर्डरची लांबलचक ॲसाईड  @ 1:28:00 - 1:33:00 ----
       मॉनिटर हा टूडी आहे - X आणि Y, Z नाहीच. "विंडोवर विंडो" म्हणजे प्रत्यक्षात
       रिपेंटिंग आहे, डेप्थ नाही.
       "झेड ऑर्डर इज हॅल्युजिनेशन. झेड ऑर्डर इज नॉट रियल. बट इन प्रोग्रामिंग इट हॅज
        टू बी क्रिएटेड ॲज इफ रियल टू गिव्ह द फील ऑफ थ्रीडी."
    */

    // सेट ग्लोबल विंडो हँडल
    // "ही सिंटॅक्स आहे, स्टेप्सपैकी एक नाही." CreateWindowEx आणि ShowWindow च्या मध्ये.
    ghwnd = hwnd;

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
    // फंक्शन डिक्लेरेशन  @ 1:43:00
    // वॉर्निंगसह डिक्टेट केलेलं : void, मग *स्पेस*, मग toggleFullScreen कॅमलकेसमध्ये,
    // मग (void) आणि सेमीकोलन - "हा प्रोटोटाईप आहे, कॉल नाही."
    void toggleFullScreen(void);

    // कोड
    switch(iMsg)
    {
        case WM_CREATE:
            /* ---- WM_CREATE मध्ये wpPrev इनिशियलाईज  @ 2:16:13 - 2:18:52 ----
               इथेच का? "जे तुम्हाला पुढं वापरायचं असतं आणि इनिशियलाईज करायचं असतं
                          ते इथं करायचं."                                          */
            memset(&wpPrev, 0, sizeof(WINDOWPLACEMENT));

            // फक्त length च का? कारण एमएसडीएन वॉर्न करतं की हा मेंबर स्ट्रक्चर
            // वापरण्याआधी स्ट्रक्चरच्या साईजला सेट करावाच लागतो.
            wpPrev.length = sizeof(WINDOWPLACEMENT);
        break;

        // ---- खालचे आठही मेसेज "clean" कोडमधून आले, रिकाम्या बॉडीसह ----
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
            /* WM_CHAR का, WM_KEYDOWN का नाही?  @ 1:56:38
               F दाबल्यावर दोन्ही मेसेज उठतात. पण इथे WM_KEYDOWN फक्त VK_ESCAPE
               हॅन्डल करतो, त्यामुळे तो WM_CHAR पर्यंत फॉल-थ्रू होतो.               */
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
                    /* ---- ऑप्टिमायझेशन जे दाखवून मग निषिद्ध केलं  @ 1:59:13 - 2:03:11 ----
                       या दहा लाईनींऐवजी दोन लाईनी लिहिता येतात :
                           toggleFullScreen();
                           bFullScreen = !bFullScreen;
                       सरांनी ते फळ्यावर लिहून दाखवलं आणि मग स्वतःच त्याविरुद्ध युक्तिवाद
                       केला : "आधी गाणं शिकायचंय, मग चांगलं शिकायचंय."
                       वरचा if/else २७ किंवा ४७ वर्षांनीही बरोबर वाचता येतो; दोन ओळींचा
                       कोड मात्र NOT ऑपरेटर विसरल्या क्षणी वाचता येईनासा होतो.
                       "ऑप्टिमायझेशनच्या नावाखाली शाइनिंग करायला जाऊ नका."
                       - म्हणून तो कोडच्या *शेजारी* नोट म्हणून ठेवायचा, कोड म्हणून नाही. */
                break;

                default:
                break;
            }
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

/* =======================================================================================
   toggleFullScreen()  @ 2:03:11 - 3:16:02
   ======================================================================================= */
void toggleFullScreen(void)
{
    // व्हेरिएबल डिक्लेरेशन
    // "एम आय म्हणजे मिशन इम्पॉसिबल नाही." हा लोकल आहे (ghwnd, dwStyle, wpPrev
    // प्रमाणे ग्लोबल नाही) कारण तो फक्त इथेच लागतो.
    MONITORINFO mi;

    // कोड

    // स्टेप २ : CHECK WHETHER WE ARE ALREADY IN FULL SCREEN OR NOT. IF NOT,
    if (bFullScreen == FALSE)
    {
        // स्टेप ३ : GET YOUR CURRENT WINDOW STYLE
        //
        // GetWindowLong विरुद्ध GetWindowLongPtr  @ 2:10:00
        // "दोन्ही व्हॅलिड आहेत, Ptr वालं नवीन आहे. मी जुनं मुद्दाम शिकवतो : जुना कॉल
        //  नवीन विंडोजवर चालतो, पण नवीन कॉल जुन्या विंडोजवर चालेलच याची गॅरंटी नाही."
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);

        // स्टेप ४ : CHECK WHETHER THIS STYLE CONTAINS WS_OVERLAPPEDWINDOW. IF YES,
        //
        // ---- तीन बिटवाईज ऑपरेटर  @ 2:49:00 ----
        //   &    म्हणजे चेक करणं - "आहे का"
        //   & ~  म्हणजे निगेट करणं - काढून टाकणं
        //   |    म्हणजे ॲड करणं
        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            // wpPrev सारखंच mi ला पण memset आणि एकच मेंबर सेट
            memset(&mi, 0, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);

            // स्टेप ५ : GET CURRENT WINDOW PLACEMENT
            // स्टेप ६ : GET CURRENT MONITOR INFORMATION
            // स्टेप ७ : IF BOTH ABOVE ARE OBTAINED, THEN
            //
            // रिटर्न व्हॅल्यू  @ 2:32:30 - GetWindowPlacement आणि GetMonitorInfo
            // दोन्ही BOOL रिटर्न करतात, आणि म्हणूनच हे एकच && वालं if-स्टेटमेंट चालतं.
            //
            // MonitorFromWindow का लागलं?  @ 2:27:51
            // "कारण GetMonitorInfo चा पहिला पॅरामीटर HMONITOR आहे जो आपल्याकडे नाही.
            //  आणि MonitorFromWindow ची रिटर्न व्हॅल्यू *हाच* HMONITOR आहे - जसं
            //  LoadIcon HICON रिटर्न करतं तसं."
            // प्रायमरी म्हणजे ज्या मॉनिटरला ग्राफिक्स कार्ड आहे तो; अनेक असतील तर
            // इंडेक्स ०. आणि त्यातला F म्हणजे *flag* - MONITORINFOF_PRIMARY.
            if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                // स्टेप ८ : REMOVE WS_OVERLAPPEDWINDOW FROM THE CURRENT STYLE
                SetWindowLong(ghwnd, GWL_STYLE,
                    dwStyle & ~WS_OVERLAPPEDWINDOW);   // ~ = निगेट = काढून टाक

                // स्टेप ९ : SET WINDOW POSITION TO THE OBTAINED MONITOR DIMENSIONS
                SetWindowPos(ghwnd,
                    HWND_TOP,
                    mi.rcMonitor.left,                          // x
                    mi.rcMonitor.top,                           // y
                    mi.rcMonitor.right - mi.rcMonitor.left,     // विड्थ = right - left
                    mi.rcMonitor.bottom - mi.rcMonitor.top,     // हाईट = bottom - top

                    // ---- SWP_FRAMECHANGED  @ 2:43:09 ----
                    // "जेव्हा क्लायंट एरिया रिसाईज होतो, तेव्हा फ्रेम - म्हणजे कॅप्शन
                    //  बार आणि बॉर्डर - पण त्याच्याबरोबर हलली पाहिजे."
                    // क्लायंट एरियाच्या बाहेरचा भाग म्हणजे NC - नॉन-क्लायंट - एरिया,
                    // जो पूर्णपणे ओएसच्या मालकीचा असतो.
                    // हा फ्लॅग इंटरनली WM_NCCALCSIZE पाठवतो.
                    // आत जातानाही लागतो आणि बाहेर येतानाही लागतो.
                    SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        }

        // स्टेप १० : USUALLY IN FULL SCREEN THE CURSOR IS HIDDEN, SO HIDE THE CURSOR
        ShowCursor(FALSE);
    }
    else // स्टेप ११ : BUT IF THE WINDOW IS ALREADY FULL SCREEN, THEN
    {
        // स्टेप १२ : AGAIN ADD WS_OVERLAPPEDWINDOW INTO THE STYLE  ( | = ॲड )
        SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);

        // स्टेप १३ : SET THE WINDOW PLACEMENT BACK TO THE ORIGINAL
        SetWindowPlacement(ghwnd, &wpPrev);

        // स्टेप १४ : SET THE WINDOW POSITION ACCORDINGLY AS BEFORE
        SetWindowPos(ghwnd,
            HWND_TOP,
            // ---- 0, 0, 0, 0  @ 2:51:00 ----
            // "कोऑर्डिनेट्स इग्नोर करता येतात - SetWindowPlacement नं आधीच x, y,
            //  width आणि height सगळं पुरवलेलं आहे."
            0,
            0,
            0,
            0,
            SWP_NOMOVE |          // प्लेसमेंटनं केलेला मूव्ह हलवू नकोस
            SWP_NOSIZE |          // प्लेसमेंटनं दिलेला साईज हलवू नकोस

            /* ---- SWP_NOOWNERZORDER विरुद्ध SWP_NOZORDER  @ 2:54:14 ----
               *ओन्ड* विंडो (टूलटिप, डायलॉग) ही *चाइल्ड* नसते : तुम्ही तिचे मालक असता
               पण तिचे बाप नसता.
               "माझं एक घर आहे, मी ते भाड्यानं दिलं - मी त्याचा मालक आहे, पण प्रज्ञाचा
                मात्र मी बाप आहे."
               माणसाला हे दोन फ्लॅग सारखे वाटतात; प्रोग्रामला नाही - वेगळ्या व्हॅल्यू,
               आणि दोन्ही लागतात.                                                     */
            SWP_NOOWNERZORDER |   // ओन्ड विंडोजची झेड-ऑर्डर बदलली तरी मी बदलू नको
            SWP_NOZORDER |        // स्वतःची झेड-ऑर्डर पण बदलू नकोस
            SWP_FRAMECHANGED);

        // स्टेप १५ : START SHOWING THE CURSOR WHICH WAS HIDDEN
        ShowCursor(TRUE);
    }
}

/*
    ---------------------------------------------------------------------------------------
    रन
    ---------------------------------------------------------------------------------------
    कमांड प्रॉम्प्टवर b + Tab + Enter, मग window.exe वर डबल क्लिक.
    काळा क्लायंट एरिया, सेंटरला. F दाबा - फुल स्क्रीन. परत F - परत नॉर्मल.
    ---------------------------------------------------------------------------------------
*/
