//#include "pch.h"
#include "stdafx.h"
#include "MenuView.h"
BEGIN_MESSAGE_MAP(MenuView, CView)
	ON_COMMAND(4294967294, &MenuView::OnFileOpen)
END_MESSAGE_MAP()


void MenuView::OnFileOpen()
{
	// TODO: 在此添加命令处理程序代码
	CMainFrame* pMain = (CMainFrame*)AfxGetApp()->m_pMainWnd;
}
