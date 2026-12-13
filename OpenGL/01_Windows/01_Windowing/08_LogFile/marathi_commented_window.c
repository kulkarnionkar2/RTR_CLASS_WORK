/*
    ---------------------------------------------------------------------------------------
    २९ ऑगस्ट २०२६ - RTR7 - LogFile  @ 3:16:37 - 3:53
    ---------------------------------------------------------------------------------------

    नवीन डिरेक्टरी : LogFile - "एल कॅपिटल, एफ कॅपिटल. नंबर तुम्ही टाका."
    FullScreen मधल्या पाचही फाईली पुढे कॉपी करा.

    (हे लेसन 30_part_1.m4a मध्ये नाहीये - ते रेकॉर्डिंग याच्या आधीच थांबतं. या
     सेशनचं मुख्य रेकॉर्डिंग हेच सोर्स ऑफ रेकॉर्ड आहे.)

    लॉग फाईल कशासाठी?  @ 3:20:10
    "लॉग नसेल तर ना तुम्हाला एरर मिळते ना काय घडलं याची काही कल्पना येते -
     सगळी माती होऊन बसेल."

    या लेसनमध्ये FullScreen च्या कोडमध्ये फक्त चारच गोष्टी ॲड होतात :
       १. दोन हेडर फाईल्स      - stdio.h आणि stdlib.h
       २. एक ग्लोबल व्हेरिएबल  - FILE *gpFile
       ३. WinMain च्या सुरुवातीला - लॉग फाईल तयार करणं
       ४. मेसेज लूपनंतर          - लॉग फाईल बंद करणं
    बाकी सगळा कोड FullScreen सारखाच.
    ---------------------------------------------------------------------------------------
*/

// हेडर फाईल्स
#include <Windows.h>

// ---- ॲड झालेल्या दोन हेडर फाईल्स  @ 3:27:06 - 3:38:10 ----
// Windows.h च्या खाली ॲड करायच्या.
#include <stdio.h>      // fopen(), fprintf(), fclose() साठी
#include <stdlib.h>     // exit() साठी

// आत्ता बनवलेली लोकल हेडर फाईल. "" वापरतात जेव्हा फाईल लोकल असते.
#include "window.h"

// मॅक्रोज
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// ग्लोबल फंक्शन डिक्लेरेशन
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// ग्लोबल व्हेरिएबल डिक्लेरेशन
HWND ghwnd = NULL;             // g = ग्लोबल. toggleFullScreen() ला hwnd दिसत नाही म्हणून.
BOOL bFullScreen = FALSE;      // by default आपली विंडो नॉर्मल आहे, फुल स्क्रीन नाही
DWORD dwStyle;                 // विंडोची करंट स्टाईल यात घेऊ
WINDOWPLACEMENT wpPrev;        // फुल स्क्रीन होण्याआधीची प्लेसमेंट यात सेव्ह करून ठेवू

// ---- आजचं नवीन ग्लोबल व्हेरिएबल  @ 3:26:28 ----
// "g फॉर ग्लोबल, p फॉर पॉईंटर." आणि FILE हा त्याचा टाईप.
// सरांनी @ 3:30:16 ला मुद्दाम नोंदवलं की *हा* मात्र g घेऊनच येतो, इतर काहींसारखा नाही.
FILE *gpFile = NULL;

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // व्हेरिएबल डिक्लेरेशन
    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_OSK");

    /* -----------------------------------------------------------------------------
       लॉग फाईल क्रिएशन  @ 3:30:55 - 3:40:35
       "WinMain मध्ये, पहिल्या wndclass. वाल्या लाईनीच्या *वरती*."
       ----------------------------------------------------------------------------- */

    // "w" - स्मॉल w.
    // "फाईल आधी असेल तर ओपन कर, नसेल तर तयार कर, आणि *रायटिंगसाठी* ओपन करतोय म्हणून
    //  त्यातला आतला मजकूर रिकामा कर."
    gpFile = fopen("Log.txt", "w");
    if (gpFile == NULL)
    {
        // पहिला पॅरामीटर hwnd नाही, NULL आहे - "अजून विंडो अस्तित्वातच नाहीये."
        // (हेच लॉजिक २२ ऑगस्टच्या मेसेज-लूपनंतरच्या मेसेज बॉक्सचं होतं.)
        MessageBox(NULL, TEXT("Log File Can Not Be Created ... Exitting !!!"), TEXT("Error"), MB_OK);

        // exit(0), exit(-1) नाही  @ 3:37:05
        // "ही एरर इतकी महत्त्वाची नाहीये."
        exit(0);
    }
    else
    {
        // "fprintf फाईलमध्ये जातो - स्क्रीनवर नाही आणि टर्मिनलवर पण नाही."
        // आपली आद्याक्षरं दोन्ही स्ट्रिंगमध्ये टाकायची @ 3:44:55 - सर स्वतःची VDG
        // वापरतात; इथे OSK.
        fprintf(gpFile, "Program Started Successfully ... [OSK]\n");
    }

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

    // स्टेप १ : MAKE OUR WINDOW USING EXTENDED STYLE TO HIDE THE TASKBAR, AND ALSO
    //           SET WINDOW STYLES ACCORDINGLY.
    // CreateWindow -> CreateWindowEx : ११ पॅरामीटरचा १२ झाला, आणि *पहिला* नवीन आहे.
    hwnd = CreateWindowEx(WS_EX_APPWINDOW,   // नवीन पहिला पॅरामीटर (एक्स्टेंडेड स्टाईल)
        szAppName,                           // ॲप विंडो झेड-ऑर्डरमध्ये टॉपमोस्ट बसते,
        TEXT("RTR7_OSK"),                    // म्हणून ती टास्कबार झाकते.
        WS_OVERLAPPEDWINDOW |
        WS_CLIPCHILDREN |                    // नवीन : माझ्या चाइल्ड विंडोजना क्लिप कर
        WS_CLIPSIBLINGS |                    // नवीन : तसंच सिबलिंग्जना
        WS_VISIBLE,                          // नवीन
        iscreenWidth / 2 - WIN_WIDTH / 2,     // x कोऑर्डिनेट
        iscreenHeight / 2 - WIN_HEIGHT / 2,   // y कोऑर्डिनेट
        WIN_WIDTH,                            // विड्थ
        WIN_HEIGHT,                           // हाईट
        NULL,
        NULL,
        hInstance,
        NULL);

    // सेट ग्लोबल विंडो हँडल
    // toggleFullScreen() हे WinMain आणि WndProc दोघांच्याही बाहेरचं UDF आहे, त्यामुळे
    // त्याला दोघांपैकी कुणाचाही hwnd दिसत नाही. म्हणून तोच हँडल आता तीन ठिकाणी.
    ghwnd = hwnd;

    ShowWindow(hwnd, iCmdShow);

    UpdateWindow(hwnd);

    while(GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    /* -----------------------------------------------------------------------------
       क्लोज द लॉग फाईल  @ 3:41:16 - 3:43:26
       "मेसेज लूपच्या क्लोजिंग ब्रेस नंतर, return च्या वरती."
       -----------------------------------------------------------------------------
       if (gpFile) आधी का? ही सरांना हवी असलेली सवय आहे - malloc केलेलं free
       करण्याआधी चेक करतात तसंच :
       "आधी तो आहे का चेक करायचं, मग फ्री करायचा, आणि मग भांडं स्वच्छ करायचं."
       ----------------------------------------------------------------------------- */
    if (gpFile)
    {
        fprintf(gpFile, "Program Terminated Successfully ... [OSK]\n");
        fclose(gpFile);
        gpFile = NULL;      // भांडं स्वच्छ
    }

    return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // फंक्शन डिक्लेरेशन
    // void, मग स्पेस, मग toggleFullScreen कॅमलकेसमध्ये, मग (void) आणि सेमीकोलन -
    // "हा प्रोटोटाईप आहे, कॉल नाही."
    void toggleFullScreen(void);

    // कोड
    switch(iMsg)
    {
        case WM_CREATE:
            // "जे तुम्हाला पुढं वापरायचं असतं आणि इनिशियलाईज करायचं असतं ते इथं करायचं."
            memset(&wpPrev, 0, sizeof(WINDOWPLACEMENT));
            // फक्त length च का? एमएसडीएन वॉर्न करतं की हा मेंबर स्ट्रक्चर वापरण्याआधी
            // स्ट्रक्चरच्या साईजला सेट करावाच लागतो.
            wpPrev.length = sizeof(WINDOWPLACEMENT);
        break;

        // ---- "clean" कोडमधले आठ मेसेज, रिकाम्या बॉडीसह ----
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
            // WM_CHAR का, WM_KEYDOWN का नाही? F दाबल्यावर दोन्ही उठतात, पण इथे
            // WM_KEYDOWN फक्त VK_ESCAPE हॅन्डल करतो, म्हणून तो WM_CHAR पर्यंत
            // फॉल-थ्रू होतो.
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
                    // या १० लाईनींऐवजी २ लाईनींचा ऑप्टिमाईझ्ड कोड :
                    //     toggleFullScreen();
                    //     bFullScreen = !bFullScreen;
                    // "आधी गाणं शिकायचंय, मग चांगलं शिकायचंय."
                    // "ऑप्टिमायझेशनच्या नावाखाली शाइनिंग करायला जाऊ नका."
                    // - नोट म्हणून ठेवायचा, कोड म्हणून नाही.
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

void toggleFullScreen(void)
{
    // व्हेरिएबल डिक्लेरेशन
    MONITORINFO mi;     // "एम आय म्हणजे मिशन इम्पॉसिबल नाही". हा लोकल आहे.

    // कोड
    // स्टेप २ : CHECK WHETHER WE ARE ALREADY IN FULL SCREEN OR NOT. IF NOT,
    if (bFullScreen == FALSE)
    {
        // स्टेप ३ : GET YOUR CURRENT WINDOW STYLE
        // GetWindowLong विरुद्ध GetWindowLongPtr - दोन्ही व्हॅलिड, Ptr नवीन. जुनं
        // मुद्दाम शिकवतो : जुना कॉल नवीन विंडोजवर चालतो, नवीन जुन्यावर चालेलच याची
        // गॅरंटी नाही.
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);

        // स्टेप ४ : CHECK WHETHER THIS STYLE CONTAINS WS_OVERLAPPEDWINDOW. IF YES,
        // तीन बिटवाईज ऑपरेटर : & म्हणजे चेक करणं "आहे का", & ~ म्हणजे निगेट करणं,
        // आणि | म्हणजे ॲड करणं.
        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            // wpPrev सारखंच mi ला पण memset आणि एकच मेंबर सेट
            memset(&mi, 0, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);

            // स्टेप ५ : GET CURRENT WINDOW PLACEMENT
            // स्टेप ६ : GET CURRENT MONITOR INFORMATION
            // स्टेप ७ : IF BOTH ABOVE ARE OBTAINED, THEN
            // दोन्ही फंक्शन BOOL रिटर्न करतात - म्हणूनच हे एकच && वालं if चालतं.
            // MonitorFromWindow लागलं कारण GetMonitorInfo चा पहिला पॅरामीटर HMONITOR
            // आहे जो आपल्याकडे नाही; आणि याची रिटर्न व्हॅल्यू *हाच* HMONITOR आहे -
            // जसं LoadIcon HICON रिटर्न करतं तसं. F म्हणजे flag.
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
                    // क्लायंट एरिया रिसाईज झाला की फ्रेम (कॅप्शन बार, बॉर्डर) पण हलली
                    // पाहिजे. क्लायंट एरियाच्या बाहेरचा भाग म्हणजे NC - नॉन-क्लायंट -
                    // एरिया, जो पूर्णपणे ओएसच्या मालकीचा असतो. हा फ्लॅग इंटरनली
                    // WM_NCCALCSIZE पाठवतो. आत जातानाही आणि बाहेर येतानाही लागतो.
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
            0,
            0,
            0,
            0,                    // कोऑर्डिनेट्स इग्नोर करता येतात - SetWindowPlacement
                                  // नं आधीच x, y, width, height सगळं पुरवलेलं आहे
            SWP_NOMOVE |          // प्लेसमेंटनं केलेला मूव्ह हलवू नकोस
            SWP_NOSIZE |          // प्लेसमेंटनं दिलेला साईज हलवू नकोस
            // ओन्ड विंडो (टूलटिप, डायलॉग) ही चाइल्ड नसते : तुम्ही तिचे मालक असता पण
            // बाप नसता. "माझं एक घर आहे, मी ते भाड्यानं दिलं - मी त्याचा मालक आहे,
            // पण प्रज्ञाचा मात्र मी बाप आहे."
            // माणसाला दोन्ही सारखे वाटतात; प्रोग्रामला नाही - वेगळ्या व्हॅल्यू,
            // दोन्ही लागतात.
            SWP_NOOWNERZORDER |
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
    बिल्ड करा, रन करा, फुल स्क्रीन टॉगल करा, बंद करा - मग Log.txt वर डबल क्लिक.
    दोन्ही ओळी तिथे असल्याच पाहिजेत :
        Program Started Successfully ... [OSK]
        Program Terminated Successfully ... [OSK]
    "याचं डन घ्यायची गरज नाही."
    ---------------------------------------------------------------------------------------
*/
