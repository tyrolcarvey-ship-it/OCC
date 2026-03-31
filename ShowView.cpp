//#include "pch.h"
#include "stdafx.h"
#include "ShowView.h"
//模型视图


IMPLEMENT_DYNCREATE(ShowView, CView)

BEGIN_MESSAGE_MAP(ShowView, CView)
	ON_WM_CREATE()

	ON_BN_CLICKED(IDC_BTN_FRONT_VIEW, OnButtonFront)
	ON_BN_CLICKED(IDC_BTN_SIDE_VIEW, OnButtonSide)
	ON_BN_CLICKED(IDC_BTN_VERTICAL_VIEW, OnButtonUp)
	ON_BN_CLICKED(IDC_BTN_REFRESH_VIEW, OnButtonRefresh)
END_MESSAGE_MAP()

CStl3DLasetDoc* ShowView::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStl3DLasetDoc)));
	return (CStl3DLasetDoc*)m_pDocument;
}

int ShowView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码

	BtnCreate();
	ReSize();
	return 0;
}


void ShowView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}

void ShowView::BtnCreate()
{
	m_btnFrontView.Create(IDC_BTN_FRONT_VIEW, CPoint(0, 0), this);
	m_btnFrontView.SetToolTip(_T("正视图\r\n"));
	//m_btnFrontView.SetWindowText(_T("正视图"));
	m_btnFrontView.SetIcon(_T("正视图.png"));

	m_btnSideView.Create(IDC_BTN_SIDE_VIEW, CPoint(0, 0), this);
	m_btnSideView.SetToolTip(_T("侧视图\r\n"));
	//m_btnSideView.SetWindowText(_T("侧视图"));
	m_btnSideView.SetIcon(_T("侧视图.png"));

	m_btnVerticalView.Create(IDC_BTN_VERTICAL_VIEW, CPoint(0, 0), this);
	m_btnVerticalView.SetToolTip(_T("俯视图\r\n"));
	//m_btnVerticalView.SetWindowText(_T("俯视图"));
	m_btnVerticalView.SetIcon(_T("俯视图.png"));

}

void ShowView::ReSize()
{
	//if (!m_btnZAxial.GetSafeHwnd())
	//{
	//	return;
	//}

	float amplify = 0.27;
	//ICON图标和文字同时缩小.
	m_btnFrontView.SetAmplify(amplify);
	m_btnSideView.SetAmplify(amplify);
	m_btnVerticalView.SetAmplify(amplify);

	CRect rcBtn;
	m_btnFrontView.GetWindowRect(rcBtn);
	int btnWidth = int(rcBtn.Width() * amplify);
	int btnHeight = int(rcBtn.Height() * amplify);
	CPoint start(0, 0);

	CRect rc;
	rc = CRect(start, CSize(btnWidth, btnHeight));
	m_btnFrontView.MoveWindow(rc);

	int btnDist = btnWidth + 1;

	rc.OffsetRect(btnDist, 0);
	m_btnSideView.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnVerticalView.MoveWindow(rc);

}
//正视图
void ShowView::OnButtonFront()
{
	CStl3DLasetView* stlview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_MainView);
	COccView* occview = (COccView*)(((CMainFrame*)AfxGetMainWnd())->m_OccView);
	switch (((CMainFrame*)AfxGetMainWnd())->GetActiveView())
	{
	case OccView:
		occview->SetFrontView();
		break;
	case StlView:
		float zoomratio = (float)stlview->m_pDC->m_Camera.m_width / stlview->glnWidth;
		stlview->m_pDC->m_Camera.m_eye = CPoint3D(0.0, 0.0, 1000.0 * zoomratio);
		stlview->m_pDC->m_Camera.m_vecUp = CVector3D(0.0, 1.0, 0.0);
		stlview->Invalidate(FALSE);
		break;
	}
}
//侧视图
void ShowView::OnButtonSide()
{
	CStl3DLasetView* stlview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_MainView);
	COccView* occview = (COccView*)(((CMainFrame*)AfxGetMainWnd())->m_OccView);
	switch (((CMainFrame*)AfxGetMainWnd())->GetActiveView())
	{
	case OccView:
		occview->SetSideView();
		break;
	case StlView:
		float zoomratio = (float)stlview->m_pDC->m_Camera.m_width / stlview->glnWidth;
		stlview->m_pDC->m_Camera.m_eye = CPoint3D(-1000.0 * zoomratio, 0.0, 0.0);
		stlview->m_pDC->m_Camera.m_vecUp = CVector3D(0.0, 1.0, 0.0);
		stlview->Invalidate(FALSE);
		break;
	}
}
//俯视图
void ShowView::OnButtonUp()
{
	CStl3DLasetView* stlview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_MainView);
	COccView* occview = (COccView*)(((CMainFrame*)AfxGetMainWnd())->m_OccView);
	switch (((CMainFrame*)AfxGetMainWnd())->GetActiveView())
	{
	case OccView:
		occview->SetTopView();
		break;
	case StlView:
		float zoomratio = (float)stlview->m_pDC->m_Camera.m_width / stlview->glnWidth;
		stlview->m_pDC->m_Camera.m_eye = CPoint3D(0.0, 1000.0 * zoomratio, 0.0);
		stlview->m_pDC->m_Camera.m_vecUp = CVector3D(0.0, 0.0, 1.0);
		stlview->Invalidate(FALSE);
		break;
	}
}
//已停用
//void ShowView::RotateAction(glm::vec3 axis)
//{
//	CStl3DLasetView* pview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
//	CStl3DLasetDoc* pDoc = GetDocument();
//	CSelectType& ActiveSelect = pview->ActiveSelect;
//	glm::mat4 trans = CSelectType::manualtrans(lasttype, axis, ActiveSelect.planesum[0]);
//	ActiveSelect.SwitchSelectFuc(SelectState::Null);
//	lasttype = axis;
//	pDoc->m_Part.GetEntity(pDoc->activeNum)->rotate(trans);
//	pview->Invalidate();
//}

void ShowView::OnButtonRefresh()
{
    CStl3DLasetView* stlview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_MainView);
    COccView* occview = (COccView*)(((CMainFrame*)AfxGetMainWnd())->m_OccView);

    switch (((CMainFrame*)AfxGetMainWnd())->GetActiveView())
    {
    case OccView:
        occview->SetRefreshView();
        break;
    case StlView:
        break;
    }
}