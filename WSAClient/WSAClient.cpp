// WSAClient.cpp : Defines the entry point for the application.
//
#include"DeFine.h"
#include "WSAClient.h"//自定义头文件
#include"UIHelper.cpp"
#include"WASClientHelper.cpp"

#define MAX_LOADSTRING 100



// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name


// Controls
int GWL_HINSTANCE = (-6);
HWND AddressHandle;//地址文本框句柄
HWND MessageHandle;//消息文本框句柄
HWND MsgListBox;//状态列表框句柄
WSAMClient* Client = nullptr;//用来存放client的指针


// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_WSACLIENT, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_WSACLIENT));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_WSACLIENT));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_WSACLIENT);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   int Width = 900;
   int Height = 500;

   HWND hWnd = CreateWindowW(szWindowClass, szTitle,
       WS_OVERLAPPEDWINDOW,
       (GetSystemMetrics(SM_CXSCREEN) - (Width)) / 2, (GetSystemMetrics(SM_CYSCREEN) - (Height)) / 2,//居中窗体
       Width, Height, //主窗体宽高
       nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {

    case WM_CREATE:
    {
        // (HMENU)0,对应ID 传递到WndProc WM_COMMAND  wmId = 0
        //后两个参数xy width height

        HFONT Font = CreateFont(25, 0, 0, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"MS Sans Serif");//默认字体
        
     


        //组1
        HWND Static1;
		Static1 = CreateWindow(TEXT("static"), TEXT("Server Address:"), WS_CHILD | WS_VISIBLE | SS_RIGHT,
            10, 25, 
            150, 20, 
            hWnd,
            NULL,
            ((LPCREATESTRUCT)lParam)->hInstance,
            NULL);

        AddressHandle = CreateWindow(TEXT("edit"), TEXT("127.0.0.1:16533"), WS_CHILD | WS_VISIBLE | WS_BORDER,
            170, 20,
            180, 35,
            hWnd,
            NULL,
            NULL,
            NULL);

        Edit_SetCueBannerText(AddressHandle, L"Default text");//默认文本框样式
        SendMessage(AddressHandle, WM_SETFONT, (WPARAM)Font, 0);//设置文本字体

        CreateWindow(TEXT("button"), TEXT("测试连接"), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
          370, 20,
          160, 35,
          hWnd,
          (HMENU)1,
          ((LPCREATESTRUCT)lParam)->hInstance,
         NULL);


        //组2
        HWND Static2;
        Static2 = CreateWindow(TEXT("static"), TEXT("Send Message:"), WS_CHILD | WS_VISIBLE | SS_RIGHT,
            10, 75,
            150, 20,
            hWnd,
            NULL,
            ((LPCREATESTRUCT)lParam)->hInstance,
            NULL);

        MessageHandle = CreateWindow(TEXT("edit"), TEXT("TestMsg"), WS_CHILD | WS_VISIBLE | WS_BORDER,
            170, 65,
            180, 35,
            hWnd,
            NULL,
            NULL,
            NULL);

        Edit_SetCueBannerText(MessageHandle, L"Default text");//默认文本框样式
        SendMessage(MessageHandle, WM_SETFONT, (WPARAM)Font, 0);//设置文本字体

        CreateWindow(TEXT("button"), TEXT("发送数据"), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            370, 65,
            160, 35,
            hWnd,
            (HMENU)2,
            ((LPCREATESTRUCT)lParam)->hInstance,
            NULL);

        CreateWindow(TEXT("button"), TEXT("下载文件"), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            540, 65,
            160, 35,
            hWnd,
            (HMENU)3,
            ((LPCREATESTRUCT)lParam)->hInstance,
            NULL);

        //组3

        MsgListBox = CreateWindow(TEXT("listbox"), NULL, WS_CHILD | WS_VISIBLE | WS_TABSTOP | LBS_STANDARD,
            10, 115,
            800, 300,
            hWnd,
            NULL,
            (HINSTANCE)GetWindowLongW(hWnd, GWL_HINSTANCE),
            NULL);
    
    }
    break;

    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {

            case 1:
            {
                NextCall:

                if (Client == nullptr)
                {
                    TCHAR Content[255];
                    GetWindowText(AddressHandle, Content, 255);

                    Convert OneConvert;

                    std::string Address = OneConvert.TCHAR2STRING(Content);

                    std::string Port = OneConvert.Split(Address,':')[1];

                    Address = OneConvert.Split(Address, ':')[0];

                    Client = new WSAMClient(Address, atoi(Port.c_str()));//初始化服务类 

                    if (Client->CreatSucess)
                    {
                        Client->InputListBox = new ListBox(MsgListBox);
                    }
                }
                else
                {
                    Client->Close();
                    delete Client;
                    Client = 0;

                    goto NextCall;
                }
            }
            break;

            case 2:
            {
                if (Client != nullptr)
                {
                    if (Client->CreatSucess)
                    {
                        TCHAR Content[255];
                        GetWindowText(MessageHandle, Content, 255);

                        Convert OneConvert;

                        std::string GetMsg = OneConvert.TCHAR2STRING(Content);

                        Client->SendMsgToServer(GetMsg);
                    }
                }
            }
            break;

            case 3:
            {
                //DownLoad:

                if (Client != nullptr)
                {
                    if (Client->CreatSucess)
                    {
                        int FileSize = 1024;//定义文件大小

                        std::string FileByteHexs = "";
                        std::string DownLoadProcess = "";

                        int CurrentRate = 0;

                        while (true)
                        {
                            std::string DownLoadOrder = "DownLoad:1.png,Block>" + std::to_string(CurrentRate);
                            Client->SendMsgToServer(DownLoadOrder,&DownLoadProcess);

                            std::wstring DownLoadData = Client->OneConvert->to_wide_string(DownLoadProcess).c_str();
                            std::wstring DownLoadRate = Client->OneConvert->to_wide_string("DownBlock:" + std::to_string(CurrentRate) + "Size:" + std::to_string(sizeof(DownLoadData))).c_str();

                            Client->InputListBox->AddText((LPARAM)DownLoadData.c_str());
                            Client->InputListBox->ScrollToEnd();

                            Client->InputListBox->AddText((LPARAM)DownLoadRate.c_str());
                            Client->InputListBox->ScrollToEnd();

                            if (DownLoadProcess.find("Sucess!") != std::string::npos)
                            {
                                break;//请求完所有字节后退出
                            }

                            FileByteHexs += DownLoadProcess;

                            CurrentRate++;
                        }
                    }
                }
            }
            break;

            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: Add any drawing code that uses hdc here...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
