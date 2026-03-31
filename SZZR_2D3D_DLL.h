// SZZR_2D3D_DLL.h: SZZR_2D3D_DLL DLL 的主标头文件
//

#pragma once

#ifndef __AFXWIN_H__
	#error "在包含此文件之前包含 'pch.h' 以生成 PCH"
#endif

#include "resource.h"		// 主符号
#include "MainFrm.h"

// CSZZR2D3DDLLApp
// 有关此类实现的信息，请参阅 SZZR_2D3D_DLL.cpp
//

class CSZZR2D3DDLLApp : public CWinApp
{
public:
	CSZZR2D3DDLLApp();
	CSingleDocTemplate* pTemplate = nullptr;
// 重写
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};

extern CMainFrame* pMain;

#define MYMFCDLL1_API __declspec(dllexport)

extern "C" MYMFCDLL1_API void ShowDllMDI();