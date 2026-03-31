// BuildPlaneDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "BuildPlaneDlg.h"


// BuildPlaneDlg 对话框



IMPLEMENT_DYNAMIC(BuildPlaneDlg, CDialogEx)

BuildPlaneDlg::BuildPlaneDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_BUILDPLANE, pParent)
{

}

BuildPlaneDlg::~BuildPlaneDlg()
{
}

void BuildPlaneDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(BuildPlaneDlg, CDialogEx)
	ON_BN_CLICKED(IDB_OK, &BuildPlaneDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &BuildPlaneDlg::OnBnClickedCancel)
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)

	ON_CBN_SELCHANGE(ID_COMBOXCHOICE, OnChoiceChange)
	ON_WM_CREATE()
END_MESSAGE_MAP()


// BuildPlaneDlg 消息处理程序

int BuildPlaneDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(200, 252, 260, 277), this, IDB_PREVIEW);
	m_BtnOK.Create("添加元素", WS_CHILD | WS_VISIBLE, CRect(280, 252, 360, 277), this, IDB_OK);

	m_comboxChoice.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(20, 30, 170, 230), this, ID_COMBOXCHOICE);
	m_pointElement.Create("点", WS_CHILD | WS_VISIBLE, CRect(140, 60, 190, 200), this);
	m_comboxPoint.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(200, 60, 310, 230), this, ID_COMBOXPOINT);

	m_element1.Create("元素1", WS_CHILD | WS_VISIBLE, CRect(140, 100, 190, 220), this);

	m_comboxPlane1.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(200, 100, 310, 230), this, ID_COMBOXPLANE1);
	m_comboxLine.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(200, 100, 310, 230), this, ID_COMBOXLINE);
	m_comboxLine.ShowWindow(FALSE);
	m_element2.Create("元素2", WS_CHILD | WS_VISIBLE, CRect(140, 140, 190, 260), this);
	m_comboxPlane2.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(200, 140, 310, 260), this, ID_COMBOXPLANE2);
	m_comboxChoice.AddString("两面平均"); m_comboxChoice.AddString("过点平行于面"); m_comboxChoice.AddString("过点垂直于线");
	m_comboxChoice.SetCurSel(0);
	m_font.CreatePointFont(110, "宋体", NULL);
	m_BtnPreview.SetFont(&m_font); m_BtnOK.SetFont(&m_font, true);
	m_element1.SetFont(&m_font); m_element2.SetFont(&m_font); m_pointElement.SetFont(&m_font);
	m_comboxPlane1.SetFont(&m_font); m_comboxPlane2.SetFont(&m_font); m_comboxLine.SetFont(&m_font); m_comboxChoice.SetFont(&m_font); m_comboxPoint.SetFont(&m_font);
	m_comboxPoint.EnableWindow(FALSE);

	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	return 0;
}
//清除控件所有数据
void BuildPlaneDlg::ClearAllItems()
{
	m_comboxLine.ResetContent();
	m_comboxPoint.ResetContent();
	m_comboxPlane1.ResetContent();
	m_comboxPlane2.ResetContent();
}
//选中的两面平均
void BuildPlaneDlg::AveragePlane()
{
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str1, str2;
	int nItem = m_comboxPlane1.GetCurSel();
	m_comboxPlane1.GetLBText(nItem, str1);
	nItem = m_comboxPlane2.GetCurSel();
	m_comboxPlane2.GetLBText(nItem, str2);
	if (str1 == str2)
		return;
	int index1 = pView->map[str1.GetBuffer()];
	TopoDS_Face face1 = TopoDS::Face(OccView->GetShape(index1)); Handle(Geom_Surface) surface1 = BRep_Tool::Surface(face1);//Handle(Geom_Surface)::DownCast(

	Standard_Real umax, umin, vmax, vmin;
	BRepTools::UVBounds(face1, umin, umax, vmin, vmax);
	int index2 = pView->map[str2.GetBuffer()];
	gp_Pnt pt1; gp_Pnt pt2; gp_Dir dir1; gp_Dir dir2;
	OccView->GetPlaneParameter(index1, pt1, dir1); OccView->GetPlaneParameter(index2, pt2, dir2);
	Standard_Real center_x = (pt1.X() + pt2.X()) / 2; Standard_Real center_y = (pt1.Y() + pt2.Y()) / 2; Standard_Real center_z = (pt1.Z() + pt2.Z()) / 2;
	gp_Pnt point = gp_Pnt(center_x, center_y, center_z);
	if (dir1.Angle(dir2) > PI / 2)
		dir2.Reverse();
	Standard_Real direction_x = (dir1.X() + dir2.X()) / 2; Standard_Real direction_y = (dir1.Y() + dir2.Y()) / 2; Standard_Real direction_z = (dir1.Z() + dir2.Z()) / 2;
	gp_Dir direction = gp_Dir(direction_x, direction_y, direction_z);
	SetMaxSizeFace(point, direction);
	GetDlgItem(IDB_OK)->EnableWindow(TRUE);
}
//过点做面的平行面
void BuildPlaneDlg::ParallePlane()
{
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str1, str2;
	int nItem = m_comboxPoint.GetCurSel();
	m_comboxPoint.GetLBText(nItem, str1);
	nItem = m_comboxPlane1.GetCurSel();
	m_comboxPlane1.GetLBText(nItem, str2);
	int index1 = pView->map[str2.GetBuffer()]; int index2 = pView->map[str1.GetBuffer()];
	gp_Pnt point = OccView->GetPosition(index2);
	gp_Dir direction; gp_Pnt pt;
	OccView->GetPlaneParameter(index1, pt, direction);
	SetMaxSizeFace(point, direction);
	GetDlgItem(IDB_OK)->EnableWindow(TRUE);
}
//过点做面的垂直面
void BuildPlaneDlg::VerticalPlane()
{
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str1, str2;
	int nItem = m_comboxPoint.GetCurSel();
	m_comboxPoint.GetLBText(nItem, str1);
	nItem = m_comboxLine.GetCurSel();
	m_comboxLine.GetLBText(nItem, str2);
	int index1 = pView->map[str2.GetBuffer()]; int index2 = pView->map[str1.GetBuffer()];
	gp_Pnt point = OccView->GetPosition(index2);
	gp_Dir direction;
	direction = OccView->GetLineDir(index1);
	SetMaxSizeFace(point, direction);
	GetDlgItem(IDB_OK)->EnableWindow(TRUE);
}
//两个向量的锐角角度
Standard_Real GetAcuteAngle(gp_Dir dir, gp_Dir theOther)
{
	Standard_Real angle = dir.Angle(theOther);
	if (angle > PI / 2)
		angle = PI - angle;
	return angle;
}
//限制获取平面的大小
void BuildPlaneDlg::SetMaxSizeFace(gp_Pnt location, gp_Dir direction)
{
	gp_Pln newPlane(location, direction);
	Bnd_Box box = ((CMainFrame*)AfxGetMainWnd())->m_OccView->GetShapeBox();
	Standard_Real xmin, xmax, ymin, ymax, zmin, zmax;
	box.Get(xmin, ymin, zmin, xmax, ymax, zmax);
	Standard_Real xborder = (xmax - xmin) / 2; Standard_Real yborder = (ymax - ymin) / 2; Standard_Real zborder = (zmax - zmin) / 2;
	TopoDS_Face shape;
	Standard_Real gamma = GetAcuteAngle(direction, gp_Dir(1, 0, 0)); Standard_Real beta = GetAcuteAngle(direction, gp_Dir(0, 1, 0)); Standard_Real theta = GetAcuteAngle(direction, gp_Dir(0, 0, 1));
	shape = BRepBuilderAPI_MakeFace(newPlane, -xborder, xborder, -yborder, yborder);
	Handle(Geom_Surface) surface = BRep_Tool::Surface(shape);
	gp_Vec udir(surface->Value(0, 0), surface->Value(1, 0));
	Standard_Real ux = GetAcuteAngle(udir, gp_Dir(1, 0, 0)); Standard_Real uy = GetAcuteAngle(udir, gp_Dir(0, 1, 0)); Standard_Real uz = GetAcuteAngle(udir, gp_Dir(0, 0, 1));
	if (gamma < theta && gamma < beta)//x
	{
		if (uz < uy)
			shape = BRepBuilderAPI_MakeFace(newPlane, -zborder, zborder, -yborder, yborder);
		else
			shape = BRepBuilderAPI_MakeFace(newPlane, -yborder, yborder, -zborder, zborder);
	}
	else if (theta < gamma && theta < beta)//z
	{
		if (uy < ux)
			shape = BRepBuilderAPI_MakeFace(newPlane, -yborder, yborder, -xborder, xborder);
	}
	else//y
	{
		if (uz < ux)
			shape = BRepBuilderAPI_MakeFace(newPlane, -zborder, zborder, -xborder, xborder);
		else
			shape = BRepBuilderAPI_MakeFace(newPlane, -xborder, xborder, -zborder, zborder);
	}
	ShowFace(shape);
}
//显示平面
void BuildPlaneDlg::ShowFace(TopoDS_Shape shape)
{
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (m_updatePlane)
		OccView->RemoveShape(m_AisShape);
	else
		m_updatePlane = TRUE;
	m_AisShape = new AIS_Shape(shape);
	OccView->DisplayShape(m_AisShape);
	m_updatePlane = TRUE;
}

//确定预览构造的面，更新添加新特征
void BuildPlaneDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	if (m_updatePlane)
	{
		COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
		OccView->RemoveShape(m_AisShape);
		OccView->Add(m_AisShape, FeatureType::PLANE);
		m_updatePlane = false;
	}
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	//CDialogEx::OnOK();
}


void BuildPlaneDlg::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	if (m_updatePlane)
	{
		COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
		OccView->RemoveShape(m_AisShape);
		m_updatePlane = false;
	}
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	CDialogEx::OnCancel();
}
//选项更改
void BuildPlaneDlg::OnChoiceChange()
{
	m_comboxPoint.EnableWindow(TRUE);
	m_comboxPlane1.EnableWindow(TRUE);
	m_comboxPlane2.EnableWindow(TRUE);
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	switch (m_comboxChoice.GetCurSel())
	{
	case 0:;
		m_comboxPoint.EnableWindow(FALSE);
		m_comboxLine.ShowWindow(FALSE);
		m_comboxPlane1.ShowWindow(SW_SHOW);
		break;
	case 1:
		m_comboxLine.ShowWindow(FALSE);
		m_comboxPlane1.ShowWindow(SW_SHOW);
		m_comboxPlane2.EnableWindow(FALSE);
		break;
	case 2:
		m_comboxPlane1.ShowWindow(FALSE);
		m_comboxLine.ShowWindow(SW_SHOW);
		m_comboxPlane2.EnableWindow(FALSE);
		break;
	default:
		break;
	}
}

void BuildPlaneDlg::OnBnPreview()
{
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	switch (m_comboxChoice.GetCurSel())
	{
	case 0:
		AveragePlane();
		break;
	case 1:
		ParallePlane();
		break;
	case 2:
		VerticalPlane();
		break;
	default:
		break;
	}
}

