// CoordinateDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "CoordinateDlg.h"
// CoordinateDlg 对话框


IMPLEMENT_DYNAMIC(CoordinateDlg, CDialogEx)

CoordinateDlg::CoordinateDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG2, pParent)
{

}

CoordinateDlg::~CoordinateDlg()
{
}

void CoordinateDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CoordinateDlg, CDialogEx)
	ON_WM_CREATE()
	ON_CBN_SELCHANGE(ID_COMBOXZ, OnComChangeZ)

	ON_BN_CLICKED(IDB_AXIS1RVS, OnBnRVSAxis1)
	ON_BN_CLICKED(IDB_AXIS2RVS, OnBnRVSAxis2)
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)
	ON_BN_CLICKED(IDB_OK, &CoordinateDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CoordinateDlg::OnBnClickedCancel)

END_MESSAGE_MAP()


// CoordinateDlg 消息处理程序

int CoordinateDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(180, 252, 240, 277), this, IDB_PREVIEW);
	m_BtnOK.Create("添加/激活坐标系", WS_CHILD | WS_VISIBLE, CRect(249, 252, 369, 277), this, IDB_OK);

	// TODO:  在此添加您专用的创建代码
	m_comboxZ.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(120, 60, 180, 220), this, ID_COMBOXZ);
	m_comboxX.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(120, 90, 180, 230), this, ID_COMBOXX);

	m_comboxPlane.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(190, 60, 270, 230), this, ID_COMBOXPLANE);
	m_comboxLine.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(190, 90, 270, 210), this, ID_COMBOXLINE);
	m_comboxVertex.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(190, 120, 270, 240), this, ID_COMBOXVERTEX);

	m_comboxZ.AddString("Z"); m_comboxZ.AddString("X"); m_comboxZ.AddString("Y");
	m_comboxX.AddString("X"); m_comboxX.AddString("Y");
	m_comboxX.SetCurSel(0); m_comboxZ.SetCurSel(0);

	m_plane.Create("面", WS_CHILD | WS_VISIBLE, CRect(50, 65, 110, 85), this);
	m_line.Create("线", WS_CHILD | WS_VISIBLE, CRect(50, 95, 110, 115), this);
	m_point.Create("点", WS_CHILD | WS_VISIBLE, CRect(50, 125, 110, 145), this);

	CreateBtn(m_BtnAxis1RVS, IDB_AXIS1RVS, "", "轴向反转", _T("reverse.png"));
	CreateBtn(m_BtnAxis2RVS, IDB_AXIS2RVS, "", "轴向反转", _T("reverse.png"));
	m_BtnAxis1RVS.SetAmplify(0.1f); m_BtnAxis2RVS.SetAmplify(0.1f);
	CPoint start = CPoint(280, 60);
	CRect rc = CRect(start, CSize(20, 20)); m_BtnAxis1RVS.MoveWindow(rc); rc.OffsetRect(0, 30); m_BtnAxis2RVS.MoveWindow(rc);

	m_font.CreatePointFont(110, "宋体", NULL);
	m_comboxX.SetFont(&m_font); m_comboxZ.SetFont(&m_font);
	m_comboxPlane.SetFont(&m_font, true); m_comboxLine.SetFont(&m_font, true); m_comboxVertex.SetFont(&m_font, true);
	m_plane.SetFont(&m_font, true); m_line.SetFont(&m_font, true); m_point.SetFont(&m_font, true);
	m_BtnPreview.SetFont(&m_font, true); m_BtnOK.SetFont(&m_font, true);

	GetDlgItem(IDB_OK)->EnableWindow(FALSE);

	SetWindowPos(&wndTopMost, 110, 108, 480, 325, SWP_HIDEWINDOW);
	return 0;
}
//轴向更改响应函数
void CoordinateDlg::OnComChangeZ()
{
	int nItem = m_comboxZ.GetCurSel();
	m_comboxX.ResetContent();
	switch (nItem)
	{
	case 0:
		m_comboxX.AddString("X"); m_comboxX.AddString("Y");
		break;
	case 1:
		m_comboxX.AddString("Y"); m_comboxX.AddString("Z");
		break;
	case 2:
		m_comboxX.AddString("Z"); m_comboxX.AddString("X");
		break;
	default:
		break;
	}
	m_comboxX.SetCurSel(0);
}

void CoordinateDlg::CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon)
{
	btn.Create(ctrlid, CPoint(0, 0), this);
	btn.SetToolTip(tooltip);
	btn.SetWindowText(text);
	btn.SetIcon(icon);
}
//根据控件所选数据，计算预览新坐标系
void CoordinateDlg::OnBnPreview()
{
	CString str1, str2; gp_Dir xray, yray, zray;
	m_comboxX.GetLBText(m_comboxX.GetCurSel(), str2);
	m_comboxZ.GetLBText(m_comboxZ.GetCurSel(), str1);
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (m_comboxPlane.GetCurSel() < 0 || m_comboxLine.GetCurSel() < 0 || m_comboxVertex.GetCurSel() < 0)
	{
		MessageBox("必选项未选中！");
	}
	else if (str1 != str2)
	{
		if (GetLineDir().IsParallel(GetPlaneNomal(), 0.1))
		{
			MessageBox("请检查所选元素方向！");
			return;
		}
		gp_Dir planeNormal = GetPlaneNomal(); gp_Dir lineDir = planeNormal ^ (GetLineDir() ^ planeNormal); gp_Pnt pos = GetPosition();
		if (str1 == "Z")
		{
			zray = planeNormal;
			if (str2 == "X")
				xray = lineDir;
			else
			{
				yray = lineDir; xray = yray ^ zray;
			}
		}
		else if (str1 == "X")
		{
			xray = planeNormal;
			if (str2 == "Z")
				zray = lineDir;
			else {
				yray = lineDir; zray = xray ^ yray;
			}
		}
		else
		{
			yray = planeNormal;
			if (str2 == "X")
			{
				xray = lineDir; zray = xray ^ yray;
			}
			else
			{
				zray = lineDir; xray = yray ^ zray;
			}
		}
		m_coordaxis = gp_Ax2(pos, zray, xray);
		pView->CreateCoordinate(m_coordaxis);
		GetDlgItem(IDB_OK)->EnableWindow(TRUE);
	}

}

void CoordinateDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	pView->CoordConversion(m_coordaxis);
    pView->m_originalAxis = gp_Ax2();
	((CMainFrame*)AfxGetMainWnd())->m_FeatureView->ClearList();
	m_comboxPlane.ResetContent(); m_comboxLine.ResetContent(); m_comboxVertex.ResetContent();
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	CDialogEx::OnOK();
}

void CoordinateDlg::OnBnClickedCancel()
{ 
	// TODO: 在此添加控件通知处理程序代码
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
//	pView->DeleteCoordinate();
    pView->CreateCoordinate(pView->m_originalAxis);
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	CDialogEx::OnCancel();
}
//获取控件所选面的direction
gp_Dir CoordinateDlg::GetPlaneNomal()
{
	int nItem = m_comboxPlane.GetCurSel();
	CString str;
	m_comboxPlane.GetLBText(nItem, str);
	SelectedFeature* pList = (SelectedFeature*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(1, 0);
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	int index = pList->map[str.GetBuffer()];
	gp_Dir dir; gp_Pnt pt;
	pView->GetPlaneParameter(index, pt, dir);
	return dir;
}
//获取控件所选线的direction
gp_Dir CoordinateDlg::GetLineDir()
{
	int nItem = m_comboxLine.GetCurSel();
	CString str;
	m_comboxLine.GetLBText(nItem, str);
	SelectedFeature* pList = (SelectedFeature*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(1, 0);
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	int index = pList->map[str.GetBuffer()];
	gp_Dir dir = pView->GetLineDir(index);
	return dir;
}
//获取控件选点的位置
gp_Pnt CoordinateDlg::GetPosition()
{
	int nItem = m_comboxVertex.GetCurSel();
	CString str;
	m_comboxVertex.GetLBText(nItem, str);
	SelectedFeature* pList = (SelectedFeature*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(1, 0);
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	int index = pList->map[str.GetBuffer()];
	gp_Pnt pos = pView->GetPosition(index);
	return pos;
}

void CoordinateDlg::ClearAllItems()
{
	m_comboxPlane.ResetContent();
	m_comboxLine.ResetContent();
	m_comboxVertex.ResetContent();
}
//轴向反向，并更新坐标系显示
void CoordinateDlg::OnBnRVSAxis1()
{
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	gp_Dir xray = m_coordaxis.XDirection(); gp_Dir yray = m_coordaxis.YDirection(); gp_Dir zray = m_coordaxis.Direction();
	int cursel1 = m_comboxZ.GetCurSel(); int cursel2 = m_comboxX.GetCurSel();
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
	//pView->DeleteCoordinate();
	pView->CreateCoordinate(m_coordaxis);
}

void CoordinateDlg::OnBnRVSAxis2()
{
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	gp_Dir xray = m_coordaxis.XDirection(); gp_Dir yray = m_coordaxis.YDirection(); gp_Dir zray = m_coordaxis.Direction();
	int cursel1 = m_comboxZ.GetCurSel(); int cursel2 = m_comboxX.GetCurSel();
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
