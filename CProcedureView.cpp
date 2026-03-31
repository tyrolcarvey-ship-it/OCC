//#include "pch.h"
#include "stdafx.h"
#include "CProcedureView.h"

enum EProcedureView {
	ID_TREECTRL = 1201,

};

IMPLEMENT_DYNCREATE(CProcedureView, CView)

BEGIN_MESSAGE_MAP(CProcedureView, CView)
	ON_WM_CREATE()
	ON_NOTIFY(NM_RCLICK, ID_TREECTRL, OnListCtrlRClick)
	ON_NOTIFY(NM_CLICK, ID_TREECTRL, OnListCtrlClick)
	//ON_COMMAND(ID_MENUSAMPLING, ONMenuSampling)
	ON_COMMAND(ID_MENUHIDE, ONMenuHide)
	ON_COMMAND(ID_MENUSHOW, ONMenuShow)
	ON_COMMAND(ID_MENUDELETE, ONMenuDelete)
END_MESSAGE_MAP()

//void AddItemBack(FeatureType type, CString& str)
//{
//	CProcedureView* pTreeList = (CProcedureView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(1, 0);
//	pTreeList->AddItem(type, str);
//}

int CProcedureView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	// TODO:  在此添加您专用的创建代码
	m_treeCtrl.Create(TVS_HASLINES | TVS_HASBUTTONS | TVS_SINGLEEXPAND, CRect(0, 0, 0, 0), this, ID_TREECTRL);
	m_treeCtrl.MoveWindow(20, 20, 200, 300);
	m_treeCtrl.ShowWindow(SW_SHOW);

	m_parentMap[childType::Root] = m_treeCtrl.InsertItem("测量项目", 0, 0);
	m_parentMap[childType::Feature] = m_treeCtrl.InsertItem("特征", 1, 1, m_parentMap[childType::Root]);
	m_parentMap[childType::Probe] = m_treeCtrl.InsertItem("探头", 1, 1, m_parentMap[childType::Root]);
	m_treeCtrl.Expand(m_parentMap[childType::Root], TVE_EXPAND);
	m_treeCtrl.Expand(m_parentMap[childType::Feature], TVE_EXPAND);
	m_treeCtrl.Expand(m_parentMap[childType::Probe], TVE_EXPAND);
	m_treeMenu.CreatePopupMenu();
	//m_treeMenu.AppendMenuA(MF_STRING, ID_MENUMEASURE, _T("测量"));
	m_treeMenu.AppendMenuA(MF_STRING, ID_MENUHIDE, _T("隐藏"));
	m_treeMenu.AppendMenuA(MF_STRING, ID_MENUSHOW, _T("显示"));
	m_treeMenu.AppendMenuA(MF_STRING, ID_MENUDELETE, _T("删除"));
	return 0;
}

void CProcedureView::OnListCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	CPoint pt; GetCursorPos(&pt);
	m_treeCtrl.ScreenToClient(&pt);
	UINT flags = 0;
	m_activeItem = m_treeCtrl.HitTest(pt, &flags);
	if (flags & LVHT_ONITEM)//鼠标在列表项上
	{
		m_treeCtrl.ClientToScreen(&pt);
		m_treeMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, this);
	}
}

void CProcedureView::OnListCtrlClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	CPoint pt; GetCursorPos(&pt);
	m_treeCtrl.ScreenToClient(&pt);
	UINT flags = 0;
	m_activeItem = m_treeCtrl.HitTest(pt, &flags);
	string str = m_treeCtrl.GetItemText(m_activeItem);
	if (m_indexMap.find(str) == m_indexMap.end())
		return;
	if (flags & LVHT_ONITEM)
		((CMainFrame*)AfxGetMainWnd())->m_OccView->HighLight(m_indexMap[str] + 1);
}

childType CProcedureView::GetItemType(string str)
{
	
	if (str.find("PLN") != -1)
		return childType::Pln;
	if (str.find("LN") != -1)
		return childType::Line;
	if (str.find("PT") != -1)
		return childType::Vertex;
	return childType::Feature;
}

void CProcedureView::ONMenuHide()
{
	std::string str = m_treeCtrl.GetItemText(m_activeItem);
	if (m_indexMap.find(str) == m_indexMap.end())
		return;
	((CMainFrame*)AfxGetMainWnd())->m_OccView->Hide(m_indexMap[str]);
}


void CProcedureView::ONMenuDelete()
{
	int activeselect = -1; 
	std::string str = m_treeCtrl.GetItemText(m_activeItem);
	//map[str.GetBuffer()] -= deleteCount;
	//activeselect = i;
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (m_indexMap.find(str) == m_indexMap.end())
		return;
	pView->Delete(m_indexMap[str]);
	CString cstr = str.c_str();
	
	switch (GetItemType(str))
	{
	case childType::Pln:
		((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->DeletePlane(cstr);
		break;
	case childType::Line:
		((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->DeleteLine(cstr);
		break;
	case childType::Vertex:
		((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->DeleteVertex(cstr);
		break;
	default:
		break;
	}
	m_treeCtrl.DeleteItem(m_activeItem);
	m_indexMap.erase(str);
}

void CProcedureView::ONMenuShow()
{
	std::string str = m_treeCtrl.GetItemText(m_activeItem);
	if (m_indexMap.find(str) == m_indexMap.end())
		return;
	((CMainFrame*)AfxGetMainWnd())->m_OccView->Show(m_indexMap[str]);
}


void CProcedureView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}

void CProcedureView::AddItem(FeatureType type, CString& str)
{
	HTREEITEM feature = m_parentMap[childType::Feature];
	HTREEITEM activeItem;
	if (((CMainFrame*)AfxGetMainWnd())->GetActiveView() == OccView)
	{
		CString columnTitle;
		static int planenum, conenum, cylindernum, surfacenum, linenum, circlenum, arcnum, ellipsenum, curvenum, vertexnum;
		if (!m_treeCtrl.ItemHasChildren(feature))
		{
			planenum = 0, conenum = 0, cylindernum = 0, surfacenum = 0,
				linenum = 0, circlenum = 0, arcnum = 0, ellipsenum = 0, curvenum = 0, vertexnum = 0;

		}
		switch (type)
		{
		case FeatureType::PLANE:
			if (m_parentMap.find(childType::Pln) == m_parentMap.end())
				m_parentMap[childType::Pln] = m_treeCtrl.InsertItem("平面", 1, 1, feature);
			columnTitle.Format(_T("PLN%d"), ++planenum); activeItem = m_parentMap[childType::Pln];
			((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->AddPlane(planenum);
			break;
		case FeatureType::CONE:
			if (m_parentMap.find(childType::Cone) == m_parentMap.end())
				m_parentMap[childType::Cone] = m_treeCtrl.InsertItem("圆锥", 1, 1, feature);
			columnTitle.Format(_T("CON%d"), ++conenum);
			activeItem = m_parentMap[childType::Cone];
			break;
		case FeatureType::CYLINDER:
			if (m_parentMap.find(childType::Cyl) == m_parentMap.end())
				m_parentMap[childType::Cyl] = m_treeCtrl.InsertItem("圆柱", 1, 1, feature);
			columnTitle.Format(_T("CYL%d"), ++cylindernum);
			activeItem = m_parentMap[childType::Cyl];
			break;
		case FeatureType::CURVED_SURFACE:
			if (m_parentMap.find(childType::Curvedface) == m_parentMap.end())
				m_parentMap[childType::Curvedface] = m_treeCtrl.InsertItem("曲面", 1, 1, feature);
			columnTitle.Format(_T("曲面%d"), ++surfacenum);
			activeItem = m_parentMap[childType::Curvedface];
			break;
		case FeatureType::LINE:
			if (m_parentMap.find(childType::Line) == m_parentMap.end())
				m_parentMap[childType::Line] = m_treeCtrl.InsertItem("直线", 1, 1, feature);
			columnTitle.Format(_T("LN%d"), ++linenum);
			activeItem = m_parentMap[childType::Line];
			((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->AddLine(linenum);
			break;
		case FeatureType::CIRCLE:
			if (m_parentMap.find(childType::Cir) == m_parentMap.end())
				m_parentMap[childType::Cir] = m_treeCtrl.InsertItem("圆", 1, 1, feature);
			columnTitle.Format(_T("CIR%d"), ++circlenum);
			activeItem = m_parentMap[childType::Cir];
			//m_PlnDlg.m_comboStartDir.AddString(columnTitle);
			break;
		case FeatureType::ARC:
			if (m_parentMap.find(childType::Arc) == m_parentMap.end())
				m_parentMap[childType::Arc] = m_treeCtrl.InsertItem("圆弧", 1, 1, feature);
			columnTitle.Format(_T("ARC%d"), ++arcnum);
			activeItem = m_parentMap[childType::Arc];
			break;
		case FeatureType::ELLIPSE:
			if (m_parentMap.find(childType::Elli) == m_parentMap.end())
				m_parentMap[childType::Elli] = m_treeCtrl.InsertItem("椭圆", 1, 1, feature);
			columnTitle.Format(_T("ELLI%d"), ++ellipsenum);
			activeItem = m_parentMap[childType::Elli];
			break;
		case FeatureType::CURVE:
			if (m_parentMap.find(childType::Curve) != m_parentMap.end())
				m_parentMap[childType::Curve] = m_treeCtrl.InsertItem("其他曲线", 1, 1, feature);
			columnTitle.Format(_T("曲线%d"), ++curvenum);
			activeItem = m_parentMap[childType::Curve];
			break;
		case FeatureType::VERTEX:
			if (m_parentMap.find(childType::Vertex) == m_parentMap.end())
				m_parentMap[childType::Vertex] = m_treeCtrl.InsertItem("点", 1, 1, feature);
			columnTitle.Format(_T("PT%d"), ++vertexnum);
			activeItem = m_parentMap[childType::Vertex];
			((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->AddVertex(vertexnum);
			break;
		default:
			break;
		}
		if (activeItem != NULL)
		{
			m_treeCtrl.InsertItem(columnTitle, 2, 2, activeItem);
			m_treeCtrl.Expand(activeItem, TVE_EXPAND);
		}
	}
	else if (((CMainFrame*)AfxGetMainWnd())->GetActiveView() == StlView)
	{

	}
}

void CProcedureView::ClearList()
{
	m_treeCtrl.DeleteAllItems();
	m_indexMap.clear();
	((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->ClearDialog();
}


void CProcedureView::OnInitialUpdate()
{
	CView::OnInitialUpdate();
	COccView* occview = (COccView*)(((CMainFrame*)AfxGetMainWnd())->m_OccView);
	//occview->SetAddItemCallBack(AddItemBack);
	// TODO: 在此添加专用代码和/或调用基类
}
