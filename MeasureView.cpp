#include "stdafx.h"
#include "MeasureView.h"
IMPLEMENT_DYNCREATE(MeasureView, CView)
BEGIN_MESSAGE_MAP(MeasureView, CView)
	ON_WM_CREATE()
	//ON_COMMAND(IDB_BTN1,OnButtonDistance)
	//ON_COMMAND(IDB_BTN2, OnButtonAngle)
	//ON_COMMAND(IDB_BTN4, OnButtonCancel)
	ON_BN_CLICKED(IDC_BTN_DISTANCE, OnButtonDistance)
	ON_BN_CLICKED(IDC_BTN_ANGLE, OnButtonAngle)
	ON_BN_CLICKED(IDC_BTN_CANCEL, OnButtonCancel)

END_MESSAGE_MAP()


int MeasureView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	BtnCreate();
	ReSize();
	return 0;
}


void MeasureView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}

void MeasureView::BtnCreate()
{
	m_btnDistance.Create(IDC_BTN_DISTANCE, CPoint(0, 0), this);
	m_btnDistance.SetToolTip(_T("距离\r\n"));
	//m_btnDistance.SetWindowText(_T("距    离"));
	m_btnDistance.SetIcon(_T("9487584.png"));

	m_btnAngle.Create(IDC_BTN_ANGLE, CPoint(0, 0), this);
	m_btnAngle.SetToolTip(_T("角度\r\n"));
	//m_btnAngle.SetWindowText(_T("角    度"));
	m_btnAngle.SetIcon(_T("1138961.png"));//4395208

	//m_btnRadius.Create(IDC_BTN_RADIUS, CPoint(0, 0), this);
	//m_btnRadius.SetToolTip(_T("半径\r\n"));
	//m_btnRadius.SetWindowText(_T("半    径"));
	//m_btnRadius.SetIcon(_T("5967622.png"));

	m_btnCancel.Create(IDC_BTN_CANCEL, CPoint(0, 0), this);
	m_btnCancel.SetToolTip(_T("取消\r\n"));
	//m_btnCancel.SetWindowText(_T("取    消"));
	m_btnCancel.SetIcon(_T("5828249.png"));
}

void MeasureView::ReSize()
{
	if (!m_btnCancel.GetSafeHwnd())
	{
		return;
	}
	float amplify = 0.28;
	//ICON图标和文字同时缩小.
	m_btnDistance.SetAmplify(amplify);
	m_btnAngle.SetAmplify(amplify);
	//m_btnRadius.SetAmplify(amplify);
	m_btnCancel.SetAmplify(amplify);

	CRect rcBtn;
	m_btnDistance.GetWindowRect(rcBtn);
	int btnWidth = int(rcBtn.Width() * amplify);
	int btnHeight = int(rcBtn.Height() * amplify);
	CPoint start(0, 0);

	CRect rc;
	rc = CRect(start, CSize(btnWidth, btnHeight));
	m_btnDistance.MoveWindow(rc);

	int btnDist = btnWidth + 1;

	rc.OffsetRect(btnDist, 0);
	m_btnAngle.MoveWindow(rc);

	/*rc.OffsetRect(btnDist, 0);
	m_btnRadius.MoveWindow(rc);*/

	rc.OffsetRect(btnDist, 0);
	m_btnCancel.MoveWindow(rc);
}
//两点之间的距离，点击选项后再鼠标选点
void MeasureView::OnButtonDistance()
{
	CStl3DLasetView* pview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pview->SwitchSelectFunc(SelectState::Null); pview->ActiveSelect.m_distance = true; pview->ActiveSelect.SwitchSelectFuc(SelectState::line);
	CMainFrame* pFrame = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
	pFrame->SwitchFunction(0);
	pview->Invalidate();
	Attribute* m_view = (Attribute*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(2, 0);
	m_view->Invalidate();
}
//两条线特征的角度
void MeasureView::OnButtonAngle()
{
	CStl3DLasetView* pview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pview->SwitchSelectFunc(SelectState::Null); pview->ActiveSelect.m_angle = true;
	CMainFrame* pFrame = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
	pFrame->SwitchFunction(2);
	pview->Invalidate();
	Attribute* m_view = (Attribute*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(2, 0);
	m_view->Invalidate();
}

void MeasureView::OnButtonCancel()
{
	CStl3DLasetView* pview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pview->SwitchSelectFunc(SelectState::Null);
	pview->Invalidate();
}