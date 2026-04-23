#pragma once

#include"DeFine.h"
#include <vector>
#include <locale>
#include <codecvt>

class Convert
{
    public:

	LPCWSTR IntToLPCWSTR(int Number)
	{
		std::string  OneStr = std::to_string(Number);

		int size = OneStr.length();
		wchar_t* buffer = new wchar_t[size + 1];
		MultiByteToWideChar(CP_ACP, 0, OneStr.c_str(), size, buffer, size * sizeof(wchar_t));
		buffer[size] = 0;  //确保以 '\0' 结尾 

		return buffer;
	}

	std::string TCHAR2STRING(TCHAR* STR)
	{

	 int iLen = WideCharToMultiByte(CP_ACP, 0,STR, -1, NULL, 0, NULL, NULL);   //首先计算TCHAR 长度。

	 char* chRtn = new char[iLen * sizeof(char)];  //定义一个 TCHAR 长度大小的 CHAR 类型。

	 WideCharToMultiByte(CP_ACP, 0, STR, -1, chRtn, iLen, NULL, NULL);  //将TCHAR 类型的数据转换为 CHAR 类型。

	std::string str(chRtn); //最后将CHAR 类型数据 转换为 STRING 类型数据。

	return str;
	}

	std::string to_byte_string(const std::wstring& input)
	{
		std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
		return converter.to_bytes(input);
	}

	std::wstring to_wide_string(const std::string& input)
	{
		std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
		return converter.from_bytes(input);
	}

	std::vector<std::string> Split(const std::string& str, const char split)
	{
		std::vector<std::string> Array;
		if (str == "") return Array;

		//在字符串末尾也加入分隔符，方便截取最后一段
		std::string strs = str + split;
		size_t pos = strs.find(split);

		// 若找不到内容则字符串搜索函数返回 npos
		while (pos != strs.npos)
		{
			std::string temp = strs.substr(0, pos);
			Array.push_back(temp);
			//去掉已分割的字符串,在剩下的字符串中进行分割
			strs = strs.substr(pos + 1, strs.size());
			pos = strs.find(split);
		}

		return Array;
	}

	std::string bytesToHexString(const BYTE* bytes, const int length)
	{
		if (bytes == NULL) {
			return "";
		}
		std::string buff;
		const int len = length;
		for (int j = 0; j < len; j++) {
			int high = bytes[j] / 16, low = bytes[j] % 16;
			buff += (high < 10) ? ('0' + high) : ('a' + high - 10);
			buff += (low < 10) ? ('0' + low) : ('a' + low - 10);
		}
		return buff;
	}
};