// WSAManager.cpp : Defines the entry point for the application.
//
#include"DeFine.h"
#include "WSAManager.h"//自定义头文件
#include "WSAServerHelper.cpp"
#include"UIHelper.cpp"

#define MAX_LOADSTRING 100



// Global Variables:

int GWL_HINSTANCE = (-6);

WSAServer *Server = NULL;//用来存放server的指针

CWinThread *ListenThreadHandle = NULL;//用来存放消息接收线程的指针

//Controls

HWND MsgListBox;//列表框控件对象
HWND PortHandle;//地址文本框句柄



HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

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
	LoadStringW(hInstance, IDC_WSAMANAGER, szWindowClass, MAX_LOADSTRING);
	MyRegisterClass(hInstance);

	// Perform application initialization:
	if (!InitInstance(hInstance, nCmdShow))
	{
		return FALSE;
	}

	HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_WSAMANAGER));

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

	return (int)msg.wParam;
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

	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_WSAMANAGER));
	wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_WSAMANAGER);
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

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

	int Width = 850;
	int Height = 550;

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

UINT ListenThread(LPVOID lpParameter)
{
	Server->LoopService();
	return 0;
}

std::wstring GetProgramDir()
{
	TCHAR exeFullPath[MAX_PATH]; // Full path  
	GetModuleFileName(NULL, exeFullPath, MAX_PATH);
	std::wstring strPath = __TEXT("");
	strPath = (std::wstring)exeFullPath;    // Get full path of the file  
	int pos = strPath.find_last_of(L'\\', strPath.length());
    return strPath.substr(0, pos);  // Return the directory without the file name  
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_CREATE:
	{
		Convert OneConvert;
		
		TCHAR szPath[MAX_PATH];

		GetCurrentDirectory(MAX_PATH, szPath);//获取当前目录

		std::wstring SystemDB = GetProgramDir() + std::wstring(L"\\System.db");

		HFONT Font = CreateFont(25, 0, 0, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"MS Sans Serif");//默认字体


		HWND Static1;
		Static1 = CreateWindow(TEXT("static"), TEXT("Server Port:"), WS_CHILD | WS_VISIBLE | SS_RIGHT,
			10, 25,
			160, 20,
			hWnd,
			NULL,
			((LPCREATESTRUCT)lParam)->hInstance,
			NULL);

		PortHandle = CreateWindow(TEXT("edit"), TEXT("16533"), WS_CHILD | WS_VISIBLE | WS_BORDER,
			180, 20,
			180, 35,
			hWnd,
			NULL,
			NULL,
			NULL);

		Edit_SetCueBannerText(PortHandle, L"Default text");//默认文本框样式
		SendMessage(PortHandle, WM_SETFONT, (WPARAM)Font, 0);//设置文本字体

		// (HMENU)0,对应ID 传递到WndProc WM_COMMAND  wmId = 0
		//后两个参数xy width height
		CreateWindow(TEXT("button"), TEXT("启动服务"), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
			10,85,
			160, 35,
			hWnd,
			(HMENU)1,
			((LPCREATESTRUCT)lParam)->hInstance,
			NULL);

		CreateWindow(TEXT("button"), TEXT("停止服务"), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
			180, 85,
			160, 35,
			hWnd,
			(HMENU)2,
			((LPCREATESTRUCT)lParam)->hInstance,
			NULL);

		MsgListBox = CreateWindow(TEXT("listbox"),NULL, WS_CHILD | WS_VISIBLE | WS_TABSTOP | LBS_STANDARD,
			10, 140,
			780, 300,
			hWnd,
			NULL,
			(HINSTANCE)GetWindowLongW(hWnd, GWL_HINSTANCE),
			NULL);
	}
	break;
	case WM_COMMAND:
	{
		int wmId = LOWORD(wParam);
		int wmEvent = HIWORD(wParam);
		// Parse the menu selections:
		switch (wmId)
		{
		case 1:
		{
			//初始化 Socket服务

			if (Server == nullptr)
			{
				TCHAR Content[255];
				GetWindowText(PortHandle, Content, 255);

				Convert OneConvert;

				std::string InstallServicePort = OneConvert.TCHAR2STRING(Content);


				Server = new WSAServer(atoi(InstallServicePort.c_str()));//初始化服务类 

				if (Server->CreatSucess)
				{
					Server->InputListBox = new ListBox(MsgListBox);
					ListenThreadHandle = AfxBeginThread(ListenThread, NULL);
				}
			}
			else
			{
				Server->OneMsg->ShowError(L"请不要再次初始化!");
			}
		}
        break;
		case 2:
		{
			if (Server != nullptr)
			{
				ListenThreadHandle->Delete();//终止消息循环线程
				ListenThreadHandle = 0;

				Server->Close();
				delete Server;
				Server = nullptr;

				MessageBox(NULL, L"以释放!", L"提示", MB_OK | MB_ICONINFORMATION);
			}
		}
		break;
		case RI_MOUSE_MIDDLE_BUTTON_DOWN:
			DestroyWindow(hWnd);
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
