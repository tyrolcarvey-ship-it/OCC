//#include "pch.h"
#include "stdafx.h"
#include"resource.h"
#include "TopView.h"
//裁剪选择
enum ETopID
{
	IDC_BTN_LASSO_SELECT = 701,
	IDC_BTN_RECTANGLE_SELECT,
	IDC_BTN_POLY_SELECT,
	IDC_BTN_INVERT_SELECT,
	IDC_BTN_DESELECT,
	IDC_BTN_DELETE,
	IDC_BTN_CIRCLE,
	IDC_BTN_ANNULAR
};

IMPLEMENT_DYNCREATE(TopView, CView)

BEGIN_MESSAGE_MAP(TopView, CView)
	ON_WM_CREATE()
	//ON_COMMAND(IDB_BTN1, OnButtonLasso)
	//ON_COMMAND(IDB_BTN2, OnButtonSquare)
	//ON_COMMAND(IDB_BTN3, OnButtonPolygon)
	//ON_COMMAND(IDB_BTN4, OnButtonCircle)
	//ON_COMMAND(IDB_BTN5, OnButtonAnnular)
	//ON_COMMAND(IDB_BTN6, OnButtonReverse)
	//ON_COMMAND(IDB_BTN7, OnButtonUncheck)

	ON_BN_CLICKED(IDC_BTN_LASSO_SELECT, OnButtonLasso)
	ON_BN_CLICKED(IDC_BTN_RECTANGLE_SELECT, OnButtonSquare)
	ON_BN_CLICKED(IDC_BTN_POLY_SELECT, OnButtonPolygon)
	ON_BN_CLICKED(IDC_BTN_INVERT_SELECT, OnButtonReverse)
	ON_BN_CLICKED(IDC_BTN_DESELECT, OnButtonUncheck)
	ON_BN_CLICKED(IDC_BTN_DELETE, OnButtonDelete)
	ON_BN_CLICKED(IDC_BTN_CIRCLE, OnButtonCircle)
	ON_BN_CLICKED(IDC_BTN_ANNULAR, OnButtonAnnular)
END_MESSAGE_MAP()


int TopView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	CMainFrame* pMain = (CMainFrame*)AfxGetApp()->m_pMainWnd;
	// TODO:  在此添加您专用的创建代码

	BtnCreate();
	ReSize();

	return 0;
}


void TopView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}

CStl3DLasetDoc* TopView::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStl3DLasetDoc)));
	return (CStl3DLasetDoc*)m_pDocument;
}
//拉索剪裁
void TopView::OnButtonLasso()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->ActiveCut.SetActiveFlag(STLCutType::LassoFlag);
}
//矩形剪裁
void TopView::OnButtonSquare()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->ActiveCut.SetActiveFlag(STLCutType::SquareFlag);
}
//多边形剪裁
void TopView::OnButtonPolygon()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	if(pView->ActiveCut.GetActiveFlag()==STLCutType::PolyFlag)
	{
		pView->ActiveCut.Polygoncut(pView->m_pDC);
		pView->SetUpdate(DrawType::cut);
	}
	else 
		pView->ActiveCut.SetActiveFlag(STLCutType::PolyFlag);
	pView->Invalidate();
}

//圆形剪裁
void TopView::OnButtonCircle()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->ActiveCut.SetActiveFlag(STLCutType::CircleFlag);
	pView->Invalidate();
}
//环形剪裁
void TopView::OnButtonAnnular()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->ActiveCut.SetActiveFlag(STLCutType::AnnularFlag);
	pView->Invalidate();
}
//剪裁取反，选中的部分设为不裁剪部分
void TopView::OnButtonReverse()
{
	// TODO: 在此处添加实现代码.
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	if (pView->ActiveCut.m_reverse)
		pView->ActiveCut.m_reverse = false;
	else
		pView->ActiveCut.m_reverse = true;
	//pView->ActiveCut.cuttriangle.clear();
	//pView->GetCutTri(pView->ActiveCut.cut_index);
	pView->SetUpdate(DrawType::cut);
}
//取消剪裁选中
void TopView::OnButtonUncheck()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->ActiveCut.SetActiveFlag(STLCutType::None); pView->m_pDC->UpdateMap(DrawType::cut, 0);
	pView->Invalidate();
}
//裁剪选中部分
void TopView::OnButtonDelete()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	Delete_CutArea();
}

void TopView::Delete_CutArea()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	vector<int>& cut_index = pView->ActiveCut.cut_index;
	std::sort(cut_index.begin(), cut_index.end());
	int activenum = pView->activenum;
	CStl3DLasetDoc* pDoc = GetDocument();
	if (!pView->ActiveCut.m_reverse)
	{
		for (int i = cut_index.size() - 1; i >= 0; i--)
			pDoc->m_Part.GetEntity(activenum)->Del(cut_index[i]);
	}
	else
	{
		for (int j = pDoc->m_Part.GetEntity(activenum)->m_TriList.GetSize() - 1; j >= 0; j--)
		{
			if (find(cut_index.begin(), cut_index.end(), j) == cut_index.end())
				pDoc->m_Part.GetEntity(activenum)->Del(j);
		}
	}
	if (cut_index.empty())
		MessageBox("没有区域被选中删除");
	pView->ActiveCut.SetActiveFlag(STLCutType::None);//裁剪数据清空

	//pDoc->m_Part.GetEntity(activenum)->MoveToCenter();
	pView->SetUpdate(DrawType::stl); pView->m_pDC->UpdateMap(DrawType::cut, 0);
	pView->Invalidate();
}

void TopView::BtnCreate()
{
	m_btnLasso.Create(IDC_BTN_LASSO_SELECT, CPoint(0, 0), this);
	m_btnLasso.SetToolTip(_T("套索选择\r\n"));
	//m_btnLasso.SetWindowText(_T("套索选择"));
	m_btnLasso.SetIcon(_T("套索.png"));

	m_btnRectangle.Create(IDC_BTN_RECTANGLE_SELECT, CPoint(0, 0), this);
	m_btnRectangle.SetToolTip(_T("矩形选择\r\n"));
	//m_btnRectangle.SetWindowText(_T("矩形选择"));
	m_btnRectangle.SetIcon(_T("矩形.png"));

	m_btnPolygon.Create(IDC_BTN_POLY_SELECT, CPoint(0, 0), this);
	m_btnPolygon.SetToolTip(_T("多边形选择\r\n"));
	//m_btnPolygon.SetWindowText(_T("多边形选择"));
	m_btnPolygon.SetIcon(_T("多边形.png"));

	m_btnInvert.Create(IDC_BTN_INVERT_SELECT, CPoint(0, 0), this);
	m_btnInvert.SetToolTip(_T("反选\r\n"));
	//m_btnInvert.SetWindowText(_T("反    选"));
	m_btnInvert.SetIcon(_T("反选.png"));

	m_btnDeselect.Create(IDC_BTN_DESELECT, CPoint(0, 0), this);
	m_btnDeselect.SetToolTip(_T("取消选择\r\n"));
	//m_btnDeselect.SetWindowText(_T("取消选择"));
	m_btnDeselect.SetIcon(_T("cancel-test.png"));

	m_btnDelete.Create(IDC_BTN_DELETE, CPoint(0, 0), this);
	m_btnDelete.SetToolTip(_T("剪裁\r\n"));
	//m_btnDelete.SetWindowText(_T("删    除"));
	m_btnDelete.SetIcon(_T("剪裁.png"));

	m_btnCircle.Create(IDC_BTN_CIRCLE, CPoint(0, 0), this);
	m_btnCircle.SetToolTip(_T("圆形选择\r\n"));
	//m_btnCircle.SetWindowText(_T("圆形选择"));
	m_btnCircle.SetIcon(_T("圆形.png"));

	m_btnAnnular.Create(IDC_BTN_ANNULAR, CPoint(0, 0), this);
	m_btnAnnular.SetToolTip(_T("环形选择\r\n"));
	//m_btnAnnular.SetWindowText(_T("环形选择"));
	m_btnAnnular.SetIcon(_T("环形图.png"));
}

void TopView::ReSize()
{
	if (!m_btnCircle.GetSafeHwnd())
	{
		return;
	}

	float amplify = 0.28;
	//ICON图标和文字同时缩小.
	m_btnLasso.SetAmplify(amplify);
	m_btnRectangle.SetAmplify(amplify);
	m_btnPolygon.SetAmplify(amplify);
	m_btnInvert.SetAmplify(amplify);
	m_btnDeselect.SetAmplify(amplify);
	m_btnDelete.SetAmplify(amplify);
	m_btnCircle.SetAmplify(amplify);
	m_btnAnnular.SetAmplify(amplify);

	CRect rcBtn;
	m_btnLasso.GetWindowRect(rcBtn);
	int btnWidth = int(rcBtn.Width() * amplify);
	int btnHeight = int(rcBtn.Height() * amplify);
	CPoint start(0, 0);

	CRect rc;
	rc = CRect(start, CSize(btnWidth, btnHeight));
	m_btnLasso.MoveWindow(rc);

	int btnDist = btnWidth + 1;

	rc.OffsetRect(btnDist, 0);
	m_btnRectangle.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnPolygon.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnCircle.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnAnnular.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnInvert.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnDeselect.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnDelete.MoveWindow(rc);

}