// SZZR_2D3D_DLL.cpp: 定义 DLL 的初始化例程。
//

//#include "pch.h"
#include "framework.h"
#include "SZZR_2D3D_DLL.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//
//TODO:  如果此 DLL 相对于 MFC DLL 是动态链接的，
//		则从此 DLL 导出的任何调入
//		MFC 的函数必须将 AFX_MANAGE_STATE 宏添加到
//		该函数的最前面。
//
//		例如: 
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// 此处为普通函数体
//		}
//
//		此宏先于任何 MFC 调用
//		出现在每个函数中十分重要。  这意味着
//		它必须作为以下项中的第一个语句:
//		出现，甚至先于所有对象变量声明，
//		这是因为它们的构造函数可能生成 MFC
//		DLL 调用。
//
//		有关其他详细信息，
//		请参阅 MFC 技术说明 33 和 58。
//

// CSZZR2D3DDLLApp

BEGIN_MESSAGE_MAP(CSZZR2D3DDLLApp, CWinApp)
END_MESSAGE_MAP()


// CSZZR2D3DDLLApp 构造

CSZZR2D3DDLLApp::CSZZR2D3DDLLApp()
{
	// TODO:  在此处添加构造代码，
	// 将所有重要的初始化放置在 InitInstance 中
}


// 唯一的 CSZZR2D3DDLLApp 对象

CSZZR2D3DDLLApp theApp;


// CSZZR2D3DDLLApp 初始化

BOOL CSZZR2D3DDLLApp::InitInstance()
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());
    InitCommonControls();
    CWinApp::InitInstance();
    
    AfxEnableControlContainer();  // 必须调用
    LoadStdProfileSettings(4);
    if (!pTemplate)
    {
        pTemplate = new CSingleDocTemplate(
            IDR_MAINFRAME,
            RUNTIME_CLASS(CStl3DLasetDoc),
            RUNTIME_CLASS(CMainFrame),
            RUNTIME_CLASS(CStl3DLasetView)
        );
        //DWORD dwError = GetLastError();
        if (!pTemplate)
        {
            AfxMessageBox(_T("文档模板创建失败"));
            return FALSE;
        }

        AddDocTemplate(pTemplate);
    }
    
	return TRUE;
}

CMainFrame* pMain = nullptr;

extern "C" MYMFCDLL1_API void ShowDllMDI()
{
    AFX_MANAGE_STATE(AfxGetStaticModuleState());
    AfxSetResourceHandle(AfxGetInstanceHandle());
    if (!pMain)
    {
        pMain = new CMainFrame;
        if (!pMain->LoadFrame(IDR_MAINFRAME))
        {
            AfxMessageBox(_T("主框架加载失败"));
            delete pMain;
            return;
        }

        AfxGetApp()->m_pMainWnd = pMain;

        CSZZR2D3DDLLApp* pApp = (CSZZR2D3DDLLApp*)AfxGetApp();
        if (pApp->pTemplate)
        {
            pApp->pTemplate->OpenDocumentFile(nullptr);
        }

        pMain->ShowWindow(SW_SHOW);
        pMain->UpdateWindow();
    }
    else if (::IsWindow(pMain->GetSafeHwnd()))
    {
        pMain->ShowWindow(SW_RESTORE);
    }
    else
    {
        pMain = nullptr;
    }
}