//#include "pch.h"
#include "stdafx.h"
#include "AnalysisView.h"

enum EAnalysisID
{
	IDC_BTN_CLICK = 901,
	IDC_BTN_INTERFACE,
	IDC_BTN_SPECTRUM
};

IMPLEMENT_DYNCREATE(AnalysisView, CView)

BEGIN_MESSAGE_MAP(AnalysisView, CView)
	ON_WM_CREATE()
END_MESSAGE_MAP()


int AnalysisView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码

	BtnCreate();
	ReSize();
	return 0;
}


void AnalysisView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}

void AnalysisView::BtnCreate()
{
	m_btnClick.Create(IDC_BTN_CLICK, CPoint(0, 0), this);
	m_btnClick.SetToolTip(_T("点选\r\n"));
	m_btnClick.SetWindowText(_T("点    选"));
	m_btnClick.SetIcon(_T("7857023.png"));

	m_btnInterface.Create(IDC_BTN_INTERFACE, CPoint(0, 0), this);
	m_btnInterface.SetToolTip(_T("界面\r\n"));
	m_btnInterface.SetWindowText(_T("界    面"));
	m_btnInterface.SetIcon(_T("1729542.png"));//4395208

	m_btnSpectrum.Create(IDC_BTN_SPECTRUM, CPoint(0, 0), this);
	m_btnSpectrum.SetToolTip(_T("色谱\r\n"));
	m_btnSpectrum.SetWindowText(_T("色    谱"));
	m_btnSpectrum.SetIcon(_T("4491385.png"));
}

void AnalysisView::ReSize()
{
	if (!m_btnSpectrum.GetSafeHwnd())
	{
		return;
	}

	float amplify = 0.68;
	//ICON图标和文字同时缩小.
	m_btnClick.SetAmplify(amplify);
	m_btnInterface.SetAmplify(amplify);
	m_btnSpectrum.SetAmplify(amplify);

	CRect rcBtn;
	m_btnClick.GetWindowRect(rcBtn);
	int btnWidth = int(rcBtn.Width() * amplify);
	int btnHeight = int(rcBtn.Height() * amplify);
	CPoint start(0, 0);

	CRect rc;
	rc = CRect(start, CSize(btnWidth, btnHeight));
	m_btnClick.MoveWindow(rc);

	int btnDist = btnWidth + 1;

	rc.OffsetRect(btnDist, 0);
	m_btnInterface.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnSpectrum.MoveWindow(rc);
}
