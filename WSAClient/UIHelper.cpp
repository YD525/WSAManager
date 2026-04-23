#pragma once

#include"DeFine.h"

class ListBox
{
public:
	HWND CurrentListBox;

	ListBox(HWND OneHwnd)
	{
		CurrentListBox = OneHwnd;
	}

	int GetCount()
	{
		return (int)SendMessageW(CurrentListBox, LB_GETCOUNT, 0, 0);
	}

	void AddText(LPARAM Msg)
	{
		SendMessageW(CurrentListBox, LB_INSERTSTRING, GetCount(), Msg);
	}

	void RemoveAt(int ID)
	{
		SendMessageW(CurrentListBox, LB_DELETESTRING, ID, 0);
	}

	int GetCursorLine()
	{
		int Index = (int)SendMessageW(CurrentListBox, LB_GETCURSEL, 0, 0);
		return Index;
	}

	TCHAR* GetValueByLine(int Index)
	{
		TCHAR String[MAX_PATH];

		SendMessageW(CurrentListBox, LB_GETTEXT, Index, (LPARAM)String);

		return String;
	}

	TCHAR* GetSelectValue()
	{
		return GetValueByLine(GetCursorLine());
	}

	void ScrollToEnd()
	{
		SendMessageW(CurrentListBox, WM_VSCROLL, SB_LINEDOWN, NULL);
	}
};