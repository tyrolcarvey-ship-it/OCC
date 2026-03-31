// BuildLineDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "BuildLineDlg.h"


// BuildLineDlg 对话框



IMPLEMENT_DYNAMIC(BuildLineDlg, CDialogEx)

BuildLineDlg::BuildLineDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_BUILDLINE, pParent)
{

}

BuildLineDlg::~BuildLineDlg()
{
}

void BuildLineDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(BuildLineDlg, CDialogEx)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDB_OK, &BuildLineDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &BuildLineDlg::OnBnClickedCancel)
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)
	ON_CBN_SELCHANGE(ID_COMBOXCHOICE, OnChoiceChange)
END_MESSAGE_MAP()


// BuildLineDlg 消息处理程序

//控件初始化
int BuildLineDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	// TODO:  在此添加您专用的创建代码
	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(200, 252, 260, 277), this, IDB_PREVIEW);
	m_BtnOK.Create("添加元素", WS_CHILD | WS_VISIBLE, CRect(280, 252, 360, 277), this, IDB_OK);

	m_comboxChoice.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(20, 60, 120, 200), this, ID_COMBOXCHOICE);
	m_element1.Create("元素1", WS_CHILD | WS_VISIBLE, CRect(140, 60, 190, 230), this);
	m_comboxElement1.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(190, 60, 290, 260), this, ID_COMBOXELEMENT1);

	m_element2.Create("元素2", WS_CHILD | WS_VISIBLE, CRect(140, 100, 190, 230), this);
	m_comboxElement2.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(190, 100, 290, 220), this, ID_COMBOXELEMENT2);

	m_comboxChoice.AddString("相交"); m_comboxChoice.AddString("提取"); m_comboxChoice.SetCurSel(0);

	m_font.CreatePointFont(110, "宋体", NULL);
	m_BtnPreview.SetFont(&m_font); m_BtnOK.SetFont(&m_font, true);
	m_element1.SetFont(&m_font); m_element2.SetFont(&m_font);

	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	m_comboxElement1.SetFont(&m_font); m_comboxElement2.SetFont(&m_font); m_comboxChoice.SetFont(&m_font);
	return 0;
}

//鼠标选点作为输入，两个点成线
void LinePicking(gp_Pnt point)
{
	static int cnt = 0;
	((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->m_buildLineDlg.ShowLine(point);
	if (cnt == 0)
		cnt++;
	else
	{
		((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->m_buildLineDlg.m_BtnOK.EnableWindow(TRUE);
		cnt = 0;
	}
}
//构造线方式
void BuildLineDlg::OnChoiceChange()
{
	m_comboxElement1.EnableWindow(TRUE);
	m_comboxElement2.EnableWindow(TRUE);
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	switch (m_comboxChoice.GetCurSel())
	{
	case 0:
		pView->PreventMousePicking();
		break;
	case 1:
		m_comboxElement1.EnableWindow(False);
		m_comboxElement2.EnableWindow(False);
		pView->SwitchToMousePicking();
		pView->SetMouseCallBack(LinePicking);
		break;
	default:
		break;
	}
}
//预览响应函数
void BuildLineDlg::OnBnPreview()
{
	switch (m_comboxChoice.GetCurSel())
	{
	case 0:
		IntersectionSS();
		break;
	case 1:
		break;
	default:
		break;
	}
}

//确定预览构造的线，更新添加新特征
void BuildLineDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (m_updateLine)
	{
		OccView->PreventMousePicking();
		OccView->RemoveShape(m_AisShape);
		OccView->Add(m_AisShape, FeatureType::LINE);
		m_updateLine = false;
	}
	for (auto aisshape : m_edgePoint)
	{
		OccView->RemoveShape(aisshape);
	}
	m_edgePoint.clear();
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	//CDialogEx::OnOK();
}


void BuildLineDlg::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (m_updateLine)
	{
		OccView->RemoveShape(m_AisShape);
		m_updateLine = false;
	}
	for (auto aisshape : m_edgePoint)
	{
		OccView->RemoveShape(aisshape);
	}
	m_edgePoint.clear();
	OccView->PreventMousePicking();
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	CDialogEx::OnCancel();
}

void BuildLineDlg::IntersectionSS()
{
	SelectedFeature* pList = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str1, str2; gp_Pnt pt1, pt2;
	int nItem = m_comboxElement1.GetCurSel();
	m_comboxElement1.GetLBText(nItem, str1);
	nItem = m_comboxElement2.GetCurSel();
	m_comboxElement2.GetLBText(nItem, str2);
	int index = pList->map[str1.GetBuffer()];
	TopoDS_Face face1 = TopoDS::Face(OccView->GetShape(index)); Handle(Geom_Surface) surface1 = BRep_Tool::Surface(face1);
	index = pList->map[str2.GetBuffer()];
	TopoDS_Face face2 = TopoDS::Face(OccView->GetShape(index)); Handle(Geom_Surface) surface2 = BRep_Tool::Surface(face2);

	GeomInt_IntSS intss(surface1, surface2, 0.0000001);
	//IntAna_QuadQuadGeo intersect; intersect.Perform(surface1->Pln(), surface2->Pln(), 0.0000001, 0.0000001);
	if (intss.IsDone() && intss.NbLines())
	{
		Handle(Geom_Curve) curve = intss.Line(1);


		Bnd_Box box = OccView->GetShapeBox();
		gp_Pnt start, end;
		curve->D0(curve->FirstParameter(), start); curve->D0(curve->LastParameter(), end);
		if (IsInsideBox(start, box) && IsInsideBox(end, box))
		{
			TopoDS_Edge edge = BRepBuilderAPI_MakeEdge(curve);
			ShowLine(edge);
		}
		else
			SetMaxLengthLine(curve, box);
		GetDlgItem(IDB_OK)->EnableWindow(TRUE);
		/*Geom_TrimmedCurve trim(curve, umin1, umax1);
		Handle(Geom_Curve) line1 = Handle(Geom_Curve)::DownCast(trim.Copy());*/
	}
	else
		MessageBox("请选择合适对象！");
}

void BuildLineDlg::SetMaxLengthLine(Handle(Geom_Curve) curve, Bnd_Box box)
{
	Handle(Geom_Line) line = Handle(Geom_Line)::DownCast(curve);
	gp_Dir direction = line->Lin().Direction();
	Standard_Real xmin, xmax, ymin, ymax, zmin, zmax;
	box.Get(xmin, ymin, zmin, xmax, ymax, zmax);
	Standard_Real xborder = xmax - xmin; Standard_Real yborder = ymax - ymin; Standard_Real zborder = zmax - zmin;
	TopoDS_Edge shape;
	Standard_Real gamma = direction.Angle(gp_Dir(1, 0, 0)); Standard_Real beta = direction.Angle(gp_Dir(0, 1, 0)); Standard_Real theta = direction.Angle(gp_Dir(0, 0, 1));
	Standard_Real umin, umax;
	if (gamma > PI / 2)
		gamma = PI - gamma;
	if (theta > PI / 2)
		theta = PI - theta;
	if (beta > PI / 2)
		beta = PI - beta;
	if (gamma < theta && gamma < beta)//x
	{
		for (Standard_Real i = -xborder; i < xborder; i += xborder / 10)
		{
			gp_Pnt point;
			curve->D0(i, point);
			if (IsInsideBox(point, box))
			{
				umin = i - xborder / 10; break;
			}
		}
		for (Standard_Real i = xborder; i > -xborder; i -= xborder / 10)
		{
			gp_Pnt point;
			curve->D0(i, point);
			if (IsInsideBox(point, box))
			{
				umax = i + xborder / 10; break;
			}
		}
	}
	else if (theta < gamma && theta < beta)//z
	{
		for (Standard_Real i = -zborder; i < zborder; i += zborder / 10)
		{
			gp_Pnt point;
			curve->D0(i, point);
			if (IsInsideBox(point, box))
			{
				umin = i - zborder / 10; break;
			}
		}
		for (Standard_Real i = zborder; i > -zborder; i -= zborder / 10)
		{
			gp_Pnt point;
			curve->D0(i, point);
			if (IsInsideBox(point, box))
			{
				umax = i + zborder / 10; break;
			}
		}
	}
	else//y
	{
		for (Standard_Real i = -yborder; i < yborder; i += yborder / 10)
		{
			gp_Pnt point;
			curve->D0(i, point);
			if (IsInsideBox(point, box))
			{
				umin = i - yborder / 10; break;
			}
		}
		for (Standard_Real i = yborder; i > -yborder; i -= yborder / 10)
		{
			gp_Pnt point;
			curve->D0(i, point);
			if (IsInsideBox(point, box))
			{
				umax = i + yborder / 10; break;
			}
		}
	}
	shape = BRepBuilderAPI_MakeEdge(curve, umin, umax);
	ShowLine(shape);
}

BOOL BuildLineDlg::IsInsideBox(gp_Pnt point, Bnd_Box box)
{
	Standard_Real xmin, xmax, ymin, ymax, zmin, zmax;
	box.Get(xmin, ymin, zmin, xmax, ymax, zmax);
	Standard_Real pointx = point.X(); Standard_Real pointy = point.Y(); Standard_Real pointz = point.Z();
	if (pointx < xmax && pointx > xmin && pointy < ymax && pointy > ymin && pointz < zmax && pointz > zmin)
		return TRUE;
	return FALSE;
}

void BuildLineDlg::ShowLine(gp_Pnt pt)
{
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	static vector<gp_Pnt> extractPnt;
	extractPnt.push_back(pt);
	if (extractPnt.size() == 2)
	{
		TopoDS_Shape Line = BRepBuilderAPI_MakeEdge(extractPnt[0], extractPnt[1]);
		ShowLine(Line);
		extractPnt.clear();
	}
	else if (m_edgePoint.size())
	{
		OccView->RemoveShape(m_edgePoint[0]);
		OccView->RemoveShape(m_edgePoint[1]);
		m_edgePoint.clear();
	}
	TopoDS_Shape Vertex = BRepBuilderAPI_MakeVertex(pt);
	m_edgePoint.push_back(new AIS_Shape(Vertex));
	OccView->DisplayShape(m_edgePoint.back());
}

void BuildLineDlg::ShowLine(TopoDS_Shape Line)
{
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (m_updateLine)
	{
		OccView->RemoveShape(m_AisShape);
	}
	else
		m_updateLine = TRUE;
	m_AisShape = new AIS_Shape(Line);
	OccView->DisplayShape(m_AisShape);
}

void BuildLineDlg::ClearAllItems()
{
	m_comboxElement1.ResetContent();
	m_comboxElement2.ResetContent();
}

void BuildLineDlg::Reset()
{
	m_comboxChoice.SetCurSel(0);
	m_comboxElement1.EnableWindow(TRUE);
	m_comboxElement2.EnableWindow(TRUE);
}
