#pragma once
#include ".\stdstring.h"

String GetAppPath();
CString GetSkinPath(const CString& skinName);
CString GetIconPath(const CString& iconName);
CString GetSet(CString appstr, CString keystr, CString defval, CString filepath);