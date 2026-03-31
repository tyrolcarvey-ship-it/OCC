// CoordinateXYZDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "CoordinateXYZDlg.h"



// CoordinateXYZDlg 对话框

IMPLEMENT_DYNAMIC(CoordinateXYZDlg, CDialogEx)

CoordinateXYZDlg::CoordinateXYZDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG3, pParent)
{

}

CoordinateXYZDlg::~CoordinateXYZDlg()
{
}

void CoordinateXYZDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CoordinateXYZDlg, CDialogEx)
	ON_WM_CREATE()
	ON_CBN_SELCHANGE(ID_COMBOXZ, OnComChangeZ)

	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)
	ON_BN_CLICKED(IDB_AXIS1RVS, OnBnRVSAxis1)
	ON_BN_CLICKED(IDB_AXIS2RVS, OnBnRVSAxis2)
	ON_BN_CLICKED(IDB_OK, &CoordinateXYZDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CoordinateXYZDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// CoordinateXYZDlg 消息处理程序
int CoordinateXYZDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(180, 252, 240, 277), this, IDB_PREVIEW);
	m_BtnOK.Create("添加/激活坐标系", WS_CHILD | WS_VISIBLE, CRect(249, 252, 369, 277), this, IDB_OK);
	// TODO:  在此添加您专用的创建代码
	m_point.Create("原点", WS_CHILD | WS_VISIBLE, CRect(50, 60, 110, 80), this);

	// 增加下拉框的高度，使其能够正常展开
	m_comboxZ.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(50, 90, 110, 200), this, ID_COMBOXZ);//1
	m_comboxY.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(50, 120, 110, 230), this, ID_COMBOXY);//1

	m_comboxVertex.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(120, 60, 220, 170), this, ID_COMBOXVERTEX);//1
	m_comboxAxis1.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(120, 90, 220, 200), this, ID_COMBOXAXIS1);//1
	m_comboxAxis2.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT | WS_VSCROLL, CRect(120, 120, 220, 230), this, ID_COMBOXAXIS2);//1

	CreateBtn(m_BtnAxis1RVS, IDB_AXIS1RVS, "", "轴向反转", _T("reverse.png"));
	CreateBtn(m_BtnAxis2RVS, IDB_AXIS2RVS, "", "轴向反转", _T("reverse.png"));
	m_BtnAxis1RVS.SetAmplify(0.1f); m_BtnAxis2RVS.SetAmplify(0.1f);
	CPoint start = CPoint(230, 90);
	CRect rc = CRect(start, CSize(20, 20)); m_BtnAxis1RVS.MoveWindow(rc); rc.OffsetRect(0, 30); m_BtnAxis2RVS.MoveWindow(rc);

	m_comboxZ.InsertString(0, _T("Z")); m_comboxZ.InsertString(1, _T("X")); m_comboxZ.InsertString(2, _T("Y"));
	m_comboxY.AddString("X"); m_comboxY.AddString("Y");
	m_comboxY.SetCurSel(0); m_comboxZ.SetCurSel(0);


	m_font.CreatePointFont(110, "宋体", NULL);
	m_comboxY.SetFont(&m_font); m_comboxZ.SetFont(&m_font); m_point.SetFont(&m_font);
	m_comboxAxis1.SetFont(&m_font, true); m_comboxAxis2.SetFont(&m_font, true); m_comboxVertex.SetFont(&m_font, true);
	m_BtnPreview.SetFont(&m_font, true); m_BtnOK.SetFont(&m_font, true);

	GetDlgItem(IDB_OK)->EnableWindow(FALSE);

	SetWindowPos(&wndTopMost, 110, 108, 480, 325, SWP_HIDEWINDOW);
	return 0;
}

void CoordinateXYZDlg::CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon)
{
	btn.Create(ctrlid, CPoint(0, 0), this);
	btn.SetToolTip(tooltip);
	btn.SetWindowText(text);
	btn.SetIcon(icon);
}

void CoordinateXYZDlg::OnComChangeZ()
{
	int nItem = m_comboxZ.GetCurSel();
	m_comboxY.ResetContent();
	switch (nItem)
	{
	case 0:
		m_comboxY.AddString("X"); m_comboxY.AddString("Y");
		break;
	case 1:
		m_comboxY.AddString("Y"); m_comboxY.AddString("Z");
		break;
	case 2:
		m_comboxY.AddString("Z"); m_comboxY.AddString("X");
		break;
	default:
		break;
	}
	m_comboxY.SetCurSel(0);
}
//根据选中的线特征的索引获取特征方向
gp_Dir CoordinateXYZDlg::GetLineDir(int Lineindex)
{
	int nItem; CString str;
	SelectedFeature* pList = (SelectedFeature*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(1, 0);
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	switch (Lineindex)
	{
	case 1:
		nItem = m_comboxAxis1.GetCurSel();
		m_comboxAxis1.GetLBText(nItem, str);
		break;
	case 2:
		nItem = m_comboxAxis2.GetCurSel();
		m_comboxAxis2.GetLBText(nItem, str);
		break;
	default:
		break;
	}
	int index = pList->map[str.GetBuffer()];
	gp_Dir dir = pView->GetLineDir(index);
	return dir;
}
//根据选中的点特征的索引获取位置
gp_Pnt CoordinateXYZDlg::GetPosition()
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
//控件数据清空
void CoordinateXYZDlg::ClearAllItem()
{
	m_comboxVertex.ResetContent();
	m_comboxAxis1.ResetContent();
	m_comboxAxis2.ResetContent();
}
//预览响应函数，预览坐标系
void CoordinateXYZDlg::OnBnPreview()
{
	gp_Dir zray, yray, xray; gp_Pnt pos = GetPosition();
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	//已选两轴
	if (m_comboxAxis1.GetCurSel() > -1 && m_comboxAxis2.GetCurSel() > -1)
	{
		if (GetLineDir(1).IsParallel(GetLineDir(2), 0.1))
		{
			MessageBox("请检查所选元素方向！");
			return;
		}
		gp_Dir firstray = GetLineDir(1);
		gp_Dir secondray = firstray ^ (GetLineDir(2) ^ firstray);
		switch (m_comboxZ.GetCurSel())
		{
		case 0:
			zray = firstray;
			if (m_comboxY.GetCurSel() == 0)
				xray = secondray;
			else
			{
				yray = secondray; xray = yray ^ zray;
			}
			break;
		case 1:
			xray = firstray;
			if (m_comboxY.GetCurSel() == 0)
			{
				yray = secondray; zray = xray ^ yray;
			}
			else
				zray = secondray;
			break;
		case 2:
			yray = firstray;
			if (m_comboxY.GetCurSel() == 0)
			{
				zray = secondray; xray = yray ^ zray;
			}
			else
			{
				xray = secondray; zray = xray ^ yray;
			}
			break;
		default:
			break;
		}
	}
	else
	{
		MessageBoxA("未选必选项");
		return;
	}
	m_coordaxis = gp_Ax2(pos, zray, xray);
	pView->CreateCoordinate(m_coordaxis);
	GetDlgItem(IDB_OK)->EnableWindow(TRUE);
}
//激活预览坐标系
void CoordinateXYZDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	pView->CoordConversion(m_coordaxis);
    pView->m_originalAxis = gp_Ax2();
    ((CMainFrame*)AfxGetMainWnd())->m_FeatureView->ClearList();
	m_comboxAxis1.ResetContent(); m_comboxAxis2.ResetContent(); m_comboxVertex.ResetContent();
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	CDialogEx::OnOK();
}
//取消预览，并删除预览坐标系
void CoordinateXYZDlg::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
//	pView->DeleteCoordinate();
    pView->CreateCoordinate(pView->m_originalAxis);
	GetDlgItem(IDB_OK)->EnableWindow(FALSE);
	CDialogEx::OnCancel();
}
//轴向反转，并更新坐标系显示
void CoordinateXYZDlg::OnBnRVSAxis1()
{
    COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
    gp_Dir xray = m_coordaxis.XDirection(); gp_Dir yray = m_coordaxis.YDirection(); gp_Dir zray = m_coordaxis.Direction();
    int cursel1 = m_comboxZ.GetCurSel(); int cursel2 = m_comboxY.GetCurSel();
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

        m_coordaxis.SetDirection(zray);
        m_coordaxis.SetXDirection(xray);
        pView->CreateCoordinate(m_coordaxis);
    }
}
void CoordinateXYZDlg::OnBnRVSAxis2()
{
	COccView* pView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	gp_Dir xray = m_coordaxis.XDirection(); gp_Dir yray = m_coordaxis.YDirection(); gp_Dir zray = m_coordaxis.Direction();
	int cursel1 = m_comboxZ.GetCurSel(); int cursel2 = m_comboxY.GetCurSel();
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
