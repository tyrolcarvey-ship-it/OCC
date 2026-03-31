// Coordinate3PlaneDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "Coordinate3PlaneDlg.h"


// Coordinate3PlaneDlg 对话框


IMPLEMENT_DYNAMIC(Coordinate3PlaneDlg, CDialogEx)

Coordinate3PlaneDlg::Coordinate3PlaneDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_3PLANE, pParent)
{
}

Coordinate3PlaneDlg::~Coordinate3PlaneDlg()
{
}

void Coordinate3PlaneDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(Coordinate3PlaneDlg, CDialogEx)
	ON_WM_CREATE()
	ON_CBN_SELCHANGE(ID_COMBOXAXIS1, OnComChangeAxis1)

	ON_BN_CLICKED(IDB_AXIS1RVS, OnBnRVSAxis1)
	ON_BN_CLICKED(IDB_AXIS2RVS, OnBnRVSAxis2)
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)
	ON_BN_CLICKED(IDB_OK, &Coordinate3PlaneDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &Coordinate3PlaneDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// Coordinate3PlaneDlg 消息处理程序


int Coordinate3PlaneDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(180, 252, 240, 277), this, IDB_PREVIEW);
	m_BtnOK.Create("添加/激活坐标系", WS_CHILD | WS_VISIBLE, CRect(249, 252, 369, 277), this, IDB_OK);
	m_comboxAxis1.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(50, 60, 110, 220), this, ID_COMBOXAXIS1);
	m_comboxAxis2.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(50, 90, 110, 210), this, ID_COMBOXAXIS2);
	m_comboxAxis1.AddString("Z向"); m_comboxAxis1.AddString("X向"); m_comboxAxis1.AddString("Y向");
	m_comboxAxis2.AddString("X向"); m_comboxAxis2.AddString("Y向");
	m_comboxAxis1.SetCurSel(0); m_comboxAxis2.SetCurSel(0);

	m_comboxNormal1.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(120, 60, 220, 220), this, ID_COMBOXNORMAL1);
	m_comboxNormal2.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(120, 90, 220, 210), this, ID_COMBOXNORMAL2);
	m_comboxNormal3.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(120, 120, 220, 240), this, ID_COMBOXNORMAL3);

	CreateBtn(m_BtnAxis1RVS, IDB_AXIS1RVS, "", "轴向反转", _T("reverse.png"));
	CreateBtn(m_BtnAxis2RVS, IDB_AXIS2RVS, "", "轴向反转", _T("reverse.png"));
	m_BtnAxis1RVS.SetAmplify(0.1f); m_BtnAxis2RVS.SetAmplify(0.1f);
	CPoint start = CPoint(230, 60);
	CRect rc = CRect(start, CSize(20, 20)); m_BtnAxis1RVS.MoveWindow(rc); rc.OffsetRect(0, 30); m_BtnAxis2RVS.MoveWindow(rc);

	m_font.CreatePointFont(110, "宋体", NULL);
	m_comboxNormal1.SetFont(&m_font); m_comboxNormal2.SetFont(&m_font); m_comboxNormal3.SetFont(&m_font);
	m_comboxAxis1.SetFont(&m_font, true); m_comboxAxis2.SetFont(&m_font, true);
	m_BtnPreview.SetFont(&m_font, true); m_BtnOK.SetFont(&m_font, true);

	GetDlgItem(IDB_OK)->EnableWindow(FALSE);

	SetWindowPos(&wndTopMost, 110, 108, 480, 325, SWP_HIDEWINDOW);
	return 0;
}

void Coordinate3PlaneDlg::CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon)
{
	btn.Create(ctrlid, CPoint(0, 0), this);
	btn.SetToolTip(tooltip);
	btn.SetWindowText(text);
	btn.SetIcon(icon);
}
//选择轴向更改
void Coordinate3PlaneDlg::OnComChangeAxis1()
{
	m_comboxAxis2.ResetContent();
	switch (m_comboxAxis1.GetCurSel())
	{
	case 0:
		m_comboxAxis2.AddString("X向"); m_comboxAxis2.AddString("Y向");
		break;
	case 1:
		m_comboxAxis2.AddString("Y向"); m_comboxAxis2.AddString("Z向");
		break;
	case 2:
		m_comboxAxis2.AddString("Z向"); m_comboxAxis2.AddString("X向");
		break;
	default:
		break;
	}
	m_comboxAxis2.SetCurSel(0);
}

void Coordinate3PlaneDlg::OnComChangeAxis2()
{
}
//根据控件所选数据，计算预览新坐标系
void Coordinate3PlaneDlg::OnBnPreview()
{
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	gp_Dir xray, yray, zray;
	//z,y,x
	if (m_comboxNormal1.GetCurSel() != -1 && m_comboxNormal2.GetCurSel() != -1 && m_comboxNormal3.GetCurSel() != -1)
	{
		gp_Dir plane1Normal;  gp_Pnt point1;
		gp_Dir plane2Normal;  gp_Pnt point2;
		gp_Dir plane3Normal;  gp_Pnt point3;
		GetPlaneNormal(1, point1, plane1Normal); GetPlaneNormal(2, point2, plane2Normal); GetPlaneNormal(3, point3, plane3Normal);
		float w1 = -plane1Normal.X() * point1.X() - plane1Normal.Y() * point1.Y() - plane1Normal.Z() * point1.Z();
		float w2 = -plane2Normal.X() * point2.X() - plane2Normal.Y() * point2.Y() - plane2Normal.Z() * point2.Z();
		float w3 = -plane3Normal.X() * point3.X() - plane3Normal.Y() * point3.Y() - plane3Normal.Z() * point3.Z();

		Eigen::Matrix3f matrix;
		matrix << plane1Normal.X(), plane2Normal.X(), plane3Normal.X(), plane1Normal.Y(), plane2Normal.Y(), plane3Normal.Y(), plane1Normal.Z(), plane2Normal.Z(), plane3Normal.Z();
		Eigen::Vector3f c = { -w1,-w2, -w3 };
		Eigen::Matrix3f matrix1 = matrix.inverse();
		Eigen::Vector3f p = c.transpose() * matrix.inverse();
		if (plane1Normal.IsParallel(plane2Normal, 0.1) || plane1Normal.IsParallel(plane3Normal, 0.1) || plane3Normal.IsParallel(plane2Normal, 0.1))
		{
			MessageBox("请检查所选元素！");
			return;
		}
		gp_Pnt pos = gp_Pnt(p(0), p(1), p(2));
		switch (m_comboxAxis1.GetCurSel())
		{
		case 0:
			zray = plane1Normal;
			if (m_comboxAxis2.GetCurSel() == 0)
				xray = plane1Normal ^ (plane2Normal ^ plane1Normal);
			else
			{
				yray = plane1Normal ^ (plane2Normal ^ plane1Normal);
				xray = yray ^ zray;
			}
			break;
		case 1:
			xray = plane1Normal;
			if (m_comboxAxis2.GetCurSel() == 0)
			{
				yray = plane1Normal ^ (plane2Normal ^ plane1Normal);
				zray = xray ^ yray;
			}
			else
				zray = plane2Normal;
			break;
		case 2:
			yray = plane1Normal;
			if (m_comboxAxis2.GetCurSel() == 0)
			{
				zray = plane1Normal ^ (plane2Normal ^ plane1Normal);
				xray = yray ^ zray;
			}
			else
			{
				xray = plane1Normal ^ (plane2Normal ^ plane1Normal);
				zray = xray ^ yray;
			}
			break;
		default:
			break;
		}
		m_coordaxis = gp_Ax2(pos, zray, xray);
		//g_activeAxis = gp_Ax2(pos, zray, xray);
		OccView->CreateCoordinate(m_coordaxis);
		GetDlgItem(IDB_OK)->EnableWindow(TRUE);
	}
}
//激活预览坐标系，更新模型数据
void Coordinate3PlaneDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	pView->CoordConversion(m_coordaxis);
    pView->m_originalAxis = gp_Ax2();
	((CMainFrame*)AfxGetMainWnd())->m_FeatureView->ClearList();
	m_comboxNormal1.ResetContent(); m_comboxNormal2.ResetContent(); m_comboxNormal3.ResetContent();
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	CDialogEx::OnOK();
}

//取消预览，删除预览坐标系
void Coordinate3PlaneDlg::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
//	pView->DeleteCoordinate();
    pView->CreateCoordinate(pView->m_originalAxis);
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	CDialogEx::OnCancel();
}
//根据控件所选的面索引，获取面的loc和法向量
void Coordinate3PlaneDlg::GetPlaneNormal(int index, gp_Pnt& location, gp_Dir& direction)
{
	SelectedFeature* pList = (SelectedFeature*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(1, 0);
	COccView* OccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str;
	switch (index)
	{
	case 1:
		m_comboxNormal1.GetLBText(m_comboxNormal1.GetCurSel(), str);
		break;
	case 2:
		m_comboxNormal2.GetLBText(m_comboxNormal2.GetCurSel(), str);
		break;
	case 3:
		m_comboxNormal3.GetLBText(m_comboxNormal3.GetCurSel(), str);
		break;
	default:
		break;
	}
	int mapindex = pList->map[str.GetBuffer()];
	OccView->GetPlaneParameter(mapindex, location, direction);
}
//清除控件数据
void Coordinate3PlaneDlg::ClearAllItems()
{
	m_comboxNormal1.ResetContent();
	m_comboxNormal2.ResetContent();
	m_comboxNormal3.ResetContent();
}
//RVS即轴向反转
void Coordinate3PlaneDlg::OnBnRVSAxis1()
{
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	gp_Dir xray = m_coordaxis.XDirection(); gp_Dir yray = m_coordaxis.YDirection(); gp_Dir zray = m_coordaxis.Direction();
	int cursel1 = m_comboxAxis1.GetCurSel(); int cursel2 = m_comboxAxis2.GetCurSel();
	switch (cursel1)
	{
	case 0:
		zray.Reverse();
		if (cursel2 == 1)
			xray = yray ^ zray;
		break;
	case 1:
		xray.Reverse();
		if (cursel2 == 0)
			zray = xray ^ yray;
		break;
	case 2:
		yray.Reverse();
		if (cursel2 == 0)
			xray = yray ^ zray;
		else
			zray = xray ^ yray;
		break;
	default:
		break;
	}
	m_coordaxis.SetDirection(zray);
	m_coordaxis.SetXDirection(xray);
	pView->CreateCoordinate(m_coordaxis);
}

void Coordinate3PlaneDlg::OnBnRVSAxis2()
{
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	gp_Dir xray = m_coordaxis.XDirection(); gp_Dir yray = m_coordaxis.YDirection(); gp_Dir zray = m_coordaxis.Direction();
	int cursel1 = m_comboxAxis1.GetCurSel(); int cursel2 = m_comboxAxis2.GetCurSel();
	switch (cursel1)
	{
	case 0:
		if (cursel2 == 1)
			xray.Reverse();
		else
		{
			yray.Reverse();
			xray = yray ^ zray;
		}
		break;
	case 1:
		if (cursel2 == 0)
		{
			yray.Reverse();
			zray = xray ^ yray;
		}
		else
			zray.Reverse();
		break;
	case 2:
		if (cursel2 == 0)
		{
			zray.Reverse();
			xray = yray ^ zray;
		}
		else
		{
			xray.Reverse();
			zray = xray ^ yray;
		}
		break;
	default:
		break;
	}
	m_coordaxis.SetDirection(zray);
	m_coordaxis.SetXDirection(xray);
	pView->CreateCoordinate(m_coordaxis);
}
