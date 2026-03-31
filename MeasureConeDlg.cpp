// MeasureConeDlg.cpp: 实现文件
//
//#include "pch.h"
#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "MeasureConeDlg.h"


// MeasureConeDlg 对话框

IMPLEMENT_DYNAMIC(MeasureConeDlg, CDialogEx)

MeasureConeDlg::MeasureConeDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_MEASURECONE, pParent)
{

}

MeasureConeDlg::~MeasureConeDlg()
{
}

void MeasureConeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(MeasureConeDlg, CDialogEx)
	ON_WM_CREATE()
END_MESSAGE_MAP()


// MeasureConeDlg 消息处理程序


int MeasureConeDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码

	return 0;
}
