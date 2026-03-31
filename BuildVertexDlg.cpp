// BuildVertexDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "BuildVertexDlg.h"


// BuildVertexDlg 对话框


IMPLEMENT_DYNAMIC(BuildVertexDlg, CDialogEx)

BuildVertexDlg::BuildVertexDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_BUILDVERTEX, pParent)
{

}

BuildVertexDlg::~BuildVertexDlg()
{
}

void BuildVertexDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(BuildVertexDlg, CDialogEx)
	ON_BN_CLICKED(IDB_OK, &BuildVertexDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &BuildVertexDlg::OnBnClickedCancel)
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)

	ON_CBN_SELCHANGE(ID_COMBOXCHOICE, OnChoiceChange)
	ON_WM_CREATE()
END_MESSAGE_MAP()


// BuildVertexDlg 消息处理程序

int BuildVertexDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	// TODO:  在此添加您专用的创建代码

	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(200, 252, 260, 277), this, IDB_PREVIEW);
	m_BtnOK.Create("添加元素", WS_CHILD | WS_VISIBLE, CRect(280, 252, 360, 277), this, IDB_OK);

	m_comboxChoice.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(20, 60, 120, 220), this, ID_COMBOXCHOICE);
	m_element1.Create("元素1", WS_CHILD | WS_VISIBLE, CRect(140, 60, 190, 230), this);
	m_comboxElement1.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(190, 60, 290, 220), this, ID_COMBOXELEMENT1);

	m_element2.Create("元素2", WS_CHILD | WS_VISIBLE, CRect(140, 100, 190, 220), this);
	m_comboxElement2.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(190, 100, 290, 220), this, ID_COMBOXELEMENT2);

	m_comboxChoice.AddString("相交"); m_comboxChoice.AddString("中分"); m_comboxChoice.AddString("提取"); m_comboxChoice.SetCurSel(0);

	m_font.CreatePointFont(110, "宋体", NULL);
	m_BtnPreview.SetFont(&m_font); m_BtnOK.SetFont(&m_font, true);
	m_element1.SetFont(&m_font); m_element2.SetFont(&m_font);
	m_comboxElement1.SetFont(&m_font); m_comboxElement2.SetFont(&m_font); m_comboxChoice.SetFont(&m_font);

	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	return 0;
}

void BuildVertexDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	if (m_updatePoint)
	{
		COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
		OccView->PreventMousePicking();
		OccView->RemoveShape(m_AisShape);
		OccView->Add(m_AisShape, FeatureType::VERTEX);
		m_updatePoint = false;
	}
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	//CDialogEx::OnOK();
}


void BuildVertexDlg::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (m_updatePoint)
	{
		OccView->RemoveShape(m_AisShape);
		m_updatePoint = false;
	}
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	OccView->PreventMousePicking();;
	CDialogEx::OnCancel();
}

void BuildVertexDlg::OnBnPreview()
{
	switch (m_comboxChoice.GetCurSel())
	{
	case 0:
		IntersectionCC();
		break;
	case 1:
		MiddleOfLine();
		break;
	case 2:
		break;
	default:
		break;
	}

}

void PointPicking(gp_Pnt point)
{
	feature* pView = (feature*)((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu;
	pView->m_buildVertexDlg.ShowPoint(point);
	pView->m_buildVertexDlg.m_BtnOK.EnableWindow(TRUE);
}

void BuildVertexDlg::OnChoiceChange()
{
	m_comboxElement1.EnableWindow(TRUE);
	m_comboxElement2.EnableWindow(TRUE);
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	switch (m_comboxChoice.GetCurSel())
	{
	case 0://insection
		pView->PreventMousePicking();
		break;
	case 1://middle
		pView->PreventMousePicking();
		m_comboxElement2.EnableWindow(False);
		break;
	case 2://extract
		m_comboxElement1.EnableWindow(False);
		m_comboxElement2.EnableWindow(False);
		pView->SwitchToMousePicking();
		pView->SetMouseCallBack(PointPicking);
		break;
	default:
		break;
	}
}
//线线求交点
void BuildVertexDlg::IntersectionCC()
{
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str1, str2; gp_Pnt pt1, pt2; Standard_Real first, last;
	int nItem = m_comboxElement1.GetCurSel();
	m_comboxElement1.GetLBText(nItem, str1);
	nItem = m_comboxElement2.GetCurSel();
	m_comboxElement2.GetLBText(nItem, str2);
	int index = pView->map[str1.GetBuffer()];
	TopoDS_Edge edge1 = TopoDS::Edge(OccView->GetShape(index)); Handle(Geom_Curve) curve1 = BRep_Tool::Curve(edge1, first, last);
	index = pView->map[str2.GetBuffer()];
	TopoDS_Edge edge2 = TopoDS::Edge(OccView->GetShape(index)); Handle(Geom_Curve) curve2 = BRep_Tool::Curve(edge2, first, last);
	GeomAPI_ExtremaCurveCurve intcc(curve1, curve2);
	if (intcc.IsParallel())
	{
		MessageBox("请选择合适对象！");
		return;
	}
	intcc.NearestPoints(pt1, pt2);
	if (pt1.IsEqual(pt2, 0.1))
	{
		ShowPoint(pt1);
	}
	GetDlgItem(IDB_OK)->EnableWindow(TRUE);
}
//线面求交点
void BuildVertexDlg::IntersectionCS()
{
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str1, str2; Standard_Real first, last;
	int nItem = m_comboxElement1.GetCurSel();
	m_comboxElement1.GetLBText(nItem, str1);
	nItem = m_comboxElement2.GetCurSel();
	m_comboxElement2.GetLBText(nItem, str2);
	int index1 = pView->map[str1.GetBuffer()]; int index2 = pView->map[str2.GetBuffer()];
	TopoDS_Face face; TopoDS_Edge edge;
	if (str1.Find("PLN") != -1)
	{
		face = TopoDS::Face(OccView->GetShape(index1));
		edge = TopoDS::Edge(OccView->GetShape(index2));
	}
	else
	{
		edge = TopoDS::Edge(OccView->GetShape(index1));
		face = TopoDS::Face(OccView->GetShape(index2));
	}
	Handle(Geom_Surface) surface = BRep_Tool::Surface(face);
	Handle(Geom_Curve) curve = BRep_Tool::Curve(edge, first, last);
	GeomAPI_IntCS intcs(curve, surface);
	if (intcs.IsDone())
	{
		ShowPoint(intcs.Point(0));
	}
}
//线中点
void BuildVertexDlg::MiddleOfLine()
{
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str;
	if (m_comboxElement1.GetCurSel() > -1)
	{
		int nItem = m_comboxElement1.GetCurSel();
		m_comboxElement1.GetLBText(nItem, str);

		int index = pView->map[str.GetBuffer()];
		TopoDS_Edge edge = TopoDS::Edge(OccView->GetShape(index));
		gp_Pnt v1 = BRep_Tool::Pnt(TopExp::FirstVertex(edge)); gp_Pnt v2 = BRep_Tool::Pnt(TopExp::LastVertex(edge));
		gp_Pnt point = gp_Pnt((v1.X() + v2.X()) / 2, (v1.Y() + v2.Y()) / 2, (v1.Z() + v2.Z()) / 2);
		ShowPoint(point);
		GetDlgItem(IDB_OK)->EnableWindow(TRUE);
	}
}
//控件数据清空
void BuildVertexDlg::ClearAllItems()
{
	m_comboxElement1.ResetContent();
	m_comboxElement2.ResetContent();
}
//控件重置
void BuildVertexDlg::Reset()
{
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	m_comboxChoice.SetCurSel(0);
	m_comboxElement1.EnableWindow(TRUE);
	m_comboxElement2.EnableWindow(TRUE);
}
//点更新至屏幕
void BuildVertexDlg::ShowPoint(gp_Pnt point)
{
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (m_updatePoint)
		OccView->RemoveShape(m_AisShape);
	else
		m_updatePoint = TRUE;
	TopoDS_Shape vertex = BRepBuilderAPI_MakeVertex(point);
	m_AisShape = new AIS_Shape(vertex);
	OccView->DisplayShape(m_AisShape);
}
