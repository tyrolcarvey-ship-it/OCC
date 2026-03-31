#include "stdafx.h"
#include "CompareView.h"
//#include "pch.h"
enum ECompareID
{
	IDC_BTN_MODEL_CHANGE = 1001,
	IDC_BTN_BEST_FIT,
	IDC_BTN_DATUM_FIT
};

IMPLEMENT_DYNCREATE(CompareView, CView)

BEGIN_MESSAGE_MAP(CompareView, CView)
	ON_WM_CREATE()
END_MESSAGE_MAP()


int CompareView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	BtnCreate();
	ReSize();
	return 0;
}


void CompareView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}

void CompareView::BtnCreate()
{
	m_btnModelChange.Create(IDC_BTN_MODEL_CHANGE, CPoint(0, 0), this);
	m_btnModelChange.SetToolTip(_T("模型变换\r\n"));
	m_btnModelChange.SetWindowText(_T("模型变换"));
	m_btnModelChange.SetIcon(_T("2137548.png"));

	m_btnBestfit.Create(IDC_BTN_BEST_FIT, CPoint(0, 0), this);
	m_btnBestfit.SetToolTip(_T("最佳拟合\r\n"));
	m_btnBestfit.SetWindowText(_T("最佳拟合"));
	m_btnBestfit.SetIcon(_T("1454910.png"));//4395208

	m_btnDatumfit.Create(IDC_BTN_DATUM_FIT, CPoint(0, 0), this);
	m_btnDatumfit.SetToolTip(_T("基准拟合\r\n"));
	m_btnDatumfit.SetWindowText(_T("基准拟合"));
	m_btnDatumfit.SetIcon(_T("10151674.png"));
}

void CompareView::ReSize()
{
	if (!m_btnDatumfit.GetSafeHwnd())
	{
		return;
	}

	float amplify = 0.68;
	//ICON图标和文字同时缩小.
	m_btnModelChange.SetAmplify(amplify);
	m_btnBestfit.SetAmplify(amplify);
	m_btnDatumfit.SetAmplify(amplify);

	CRect rcBtn;
	m_btnModelChange.GetWindowRect(rcBtn);
	int btnWidth = int(rcBtn.Width() * amplify);
	int btnHeight = int(rcBtn.Height() * amplify);
	CPoint start(0, 0);

	CRect rc;
	rc = CRect(start, CSize(btnWidth, btnHeight));
	m_btnModelChange.MoveWindow(rc);

	int btnDist = btnWidth + 1;

	rc.OffsetRect(btnDist, 0);
	m_btnBestfit.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnDatumfit.MoveWindow(rc);
}
