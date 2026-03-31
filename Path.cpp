//#include "pch.h"
#include "stdafx.h"
#include ".\stdstring.h"

String GetFilePath(const String& fileName)
{
    const TCHAR* str = fileName.c_str();
    for (size_t i = fileName.size() - 2; i > 0; --i)
    {
        if (str[i] == TCHAR('\\'))
        {
            return fileName.substr(0, i + 1);
        }
    }
	// 直接返回固定路径 "D:\\baogao"
	//return String("D:\\baogao\\");
}

bool FileExisting(const TCHAR* file)
{
	WIN32_FIND_DATA fData;

	HANDLE hFind = ::FindFirstFile(file, &fData);
	bool bOK = hFind != INVALID_HANDLE_VALUE;
	if(bOK)::FindClose(hFind);

	return bOK;
}

String GetAppPath()
{
	TCHAR path_buffer[1024];
	memset(path_buffer, 0, sizeof(path_buffer));

	GetModuleFileName(NULL, path_buffer, ARRAY_COUNT(path_buffer));
	return GetFilePath(path_buffer);
}

CString GetSkinPath(const CString& skinName)
{
	CString skinpath = (GetAppPath() + _T("skin\\")).c_str();
	skinpath += skinName;
	return skinpath;
}

CString GetIconPath(const CString& iconName)
{
	CString iconpath = (GetAppPath() + _T("icon\\")).c_str();
	iconpath += iconName;
	return iconpath;
}

CString GetSet(CString appstr, CString keystr, CString defval, CString filepath)
{
	CString wstr;
	TCHAR val[1024];
	::GetPrivateProfileString(appstr, keystr, defval, val, 1024, filepath);
	wstr = (TCHAR*)val;
	if (wstr.GetLength() < 1)
	{
		wstr = defval;
	}
	return wstr;
}