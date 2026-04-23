#pragma once

#include"DeFine.h"


class MsgLog
{
private:
	
public:

	void ShowError(LPCWSTR Error)
	{
	   MessageBox(NULL, Error, L"OneError", MB_OK | MB_ICONWARNING);
	}
	void ShowNormal(LPCWSTR Msg)
	{
		MessageBox(NULL, Msg, L"OneMsg", MB_OK | MB_ICONINFORMATION);
	}
};