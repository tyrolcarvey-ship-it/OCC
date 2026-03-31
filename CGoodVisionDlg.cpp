// CGoodVisionDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "CGoodVisionDlg.h"


// CGoodVisionDlg 对话框

IMPLEMENT_DYNAMIC(CGoodVisionDlg, CDialogEx)

CGoodVisionDlg::CGoodVisionDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_GOOD_VISION, pParent),
	m_apphWnd(NULL)
{

}

CGoodVisionDlg::~CGoodVisionDlg()
{
}

void CGoodVisionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CGoodVisionDlg, CDialogEx)
	ON_WM_DESTROY()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CGoodVisionDlg 消息处理程序


void CGoodVisionDlg::OnDestroy()
{
	CloseExe();
	CDialogEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
}


void CGoodVisionDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码
	CRect rect;
	GetClientRect(&rect);

	if (m_apphWnd != NULL)
	{
		::MoveWindow(m_apphWnd, rect.left, rect.top, rect.Width(), rect.Height(), true);
	}
}
void CGoodVisionDlg::NewProcess()
{
	if (m_apphWnd != NULL)
	{
		CloseExe();
	}
	CRect rect;
	GetClientRect(&rect);
	// 示例：从配置文件读取路径
	TCHAR szPath[MAX_PATH];
	GetModuleFileName(NULL, szPath, MAX_PATH); // 获取当前EXE完整路径
	PathRemoveFileSpec(szPath);                // 移除文件名，保留目录
	PathAppend(szPath, _T("..\\bin\\vision\\GOOD VISION.exe")); // 拼接目标路径

	OpenExe(szPath);
	UINT count = 0;
	do
	{
		m_apphWnd = ::FindWindow(NULL, _T("Gview DMIS CNC Ver:3.16.36-DLL:3.10"));
		m_apphWnd = ::FindWindow(NULL, _T("Gview DMIS CNC"));
		count++;
		Sleep(100);
	} while (m_apphWnd == NULL && count < 100);

	//check for window handle
	if (m_apphWnd != NULL)
	{
		//set parent of ms paint to our dialog.
		HWND hret = ::SetParent(m_apphWnd, m_hWnd);
		if (hret == NULL)
		{
			auto err = GetLastError();
		}
		auto lret = SetWindowLong(m_apphWnd, GWL_STYLE, WS_VISIBLE);
		if (lret == 0)
		{
			auto err = GetLastError();
		}

		//Positioning ms paint.
		BOOL bret = ::MoveWindow(m_apphWnd, rect.left, rect.top, rect.Width(), rect.Height(), true);
		if (!bret)
		{
			auto err = GetLastError();
		}

		//窗口重绘（因创建exe时，设置为SW_HIDE,导致exe窗口会被父窗口覆盖一部分)
		Invalidate();
		::ShowWindow(m_apphWnd, SW_SHOW);
		::UpdateWindow(m_apphWnd);
	}
	else

		MessageBox(_T("Cannot find Window"));

}
void CGoodVisionDlg::OpenExe(LPCSTR filename)
{
	m_ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
	m_ShExecInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
	m_ShExecInfo.hwnd = NULL;
	m_ShExecInfo.lpVerb = "open";
	m_ShExecInfo.lpFile = filename;
	m_ShExecInfo.lpParameters = "";
	m_ShExecInfo.lpDirectory = NULL;
	m_ShExecInfo.nShow = SW_HIDE;
	m_ShExecInfo.hInstApp = NULL;
	ShellExecuteEx(&m_ShExecInfo);
}


void CGoodVisionDlg::CloseExe()
{
	if (m_ShExecInfo.hProcess != NULL)
	{
		TerminateProcess(m_ShExecInfo.hProcess, 0);
		m_ShExecInfo.hProcess = NULL;
	}
}



