// AddCoordDlg.cpp: 实现文件
//
//#include "pch.h"
#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "AddCoordDlg.h"


// AddCoordDlg 对话框

IMPLEMENT_DYNAMIC(AddCoordDlg, CDialogEx)

AddCoordDlg::AddCoordDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG4, pParent)
{

}

AddCoordDlg::~AddCoordDlg()
{
}

void AddCoordDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(AddCoordDlg, CDialogEx)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDOK, &AddCoordDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &AddCoordDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// AddCoordDlg 消息处理程序


int AddCoordDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	SetWindowPos(&wndTopMost, 110, 108, 411, 291, SWP_HIDEWINDOW);
	// TODO:  在此添加您专用的创建代码

	return 0;
}

//确认激活坐标系后删除坐标系显示
void AddCoordDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	pView->DeleteCoordinate();
	CDialogEx::OnOK();
}

//删除坐标系显示
void AddCoordDlg::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	pView->DeleteCoordinate();
	CDialogEx::OnCancel();
}
