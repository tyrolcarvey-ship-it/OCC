//#include "pch.h"
#include "stdafx.h"
#include "AngleView.h"

enum EAngleId
{
	IDC_BTN_LINE = 1301,
	IDC_BTN_PLANE,

};

IMPLEMENT_DYNCREATE(AngleView,CView)

BEGIN_MESSAGE_MAP(AngleView, CView)
	ON_WM_CREATE()
	ON_COMMAND(IDC_BTN_LINE,OnButtonLine)
	ON_COMMAND(IDC_BTN_PLANE, OnButtonPlane)
	ON_COMMAND(IDC_BTN_CANCEL, OnButtonCancel)
END_MESSAGE_MAP()

void AngleView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}

CStl3DLasetDoc* AngleView::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStl3DLasetDoc)));
	return (CStl3DLasetDoc*)m_pDocument;
}

int AngleView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	// TODO:  在此添加您专用的创建代码
	BtnCreate();
	ReSize();
	return 0;
}
//切换选择线
void AngleView::OnButtonLine()
{
	CStl3DLasetView* pview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pview->ActiveSelect.SwitchSelectFuc(SelectState::line);
}
//切换选择面
void AngleView::OnButtonPlane()
{
	CStl3DLasetView* pview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pview->ActiveSelect.SwitchSelectFuc(SelectState::plane);
	pview->ActiveSelect.worldpoints.clear();
}

void AngleView::OnButtonCancel()
{
	CStl3DLasetView* pview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pview->ActiveSelect.SwitchSelectFuc(SelectState::Null); pview->ActiveSelect.m_angle = true;
	pview->SetUpdate(DrawType::line); pview->SetUpdate(DrawType::quad);
}

void AngleView::BtnCreate()
{
	m_btnLine.Create(IDC_BTN_LINE, CPoint(0, 0), this);
	m_btnLine.SetToolTip(_T("选线\r\n"));
	m_btnLine.SetWindowText("选    线");

	m_btnPlane.Create(IDC_BTN_PLANE, CPoint(0, 0), this);
	m_btnPlane.SetToolTip(_T("选面\r\n"));
	m_btnPlane.SetWindowText("选    面");

	m_btnCancel.Create(IDC_BTN_CANCEL, CPoint(0, 0), this);
	m_btnCancel.SetToolTip(_T("取消\r\n"));
	m_btnCancel.SetWindowText("取    消");
}

void AngleView::ReSize()
{
	if (!m_btnCancel.GetSafeHwnd())
		return;
	float amplify = 0.58f;
	m_btnLine.SetAmplify(amplify);
	m_btnPlane.SetAmplify(amplify);
	m_btnCancel.SetAmplify(amplify);

	CRect rcBtn;
	m_btnLine.GetWindowRect(rcBtn);
	int btnWidth = int(rcBtn.Width() * amplify);
	int btnHeight = int(rcBtn.Height() * amplify);
	CPoint start(0, 0);

	CRect rc;
	rc = CRect(start, CSize(btnWidth, btnHeight));
	m_btnLine.MoveWindow(rc);

	int btnDist = btnHeight + 1;

	rc.OffsetRect(0, btnDist);
	m_btnPlane.MoveWindow(rc);

	rc.OffsetRect(0, btnDist);
	m_btnCancel.MoveWindow(rc);
}
