#include "pch.h"
#include "stdafx.h"
#include "build3plane.h"
#include "Resource.h"

enum EBuild3planeId
{
	IDC_BTN_3PLANE = 1201,
	IDC_BTN_321,
	IDC_BTN_XYZ,
	IDC_BTN_OK,
	IDC_BTN_PLANE_YZ,
	IDC_BTN_PLANE_XZ,
	IDC_BTN_PLANE_XY,
	IDC_BTN_RESET_YZ,
	IDC_BTN_RESET_XZ,
	IDC_BTN_RESET_XY,
	IDC_BTN_REVERSE_YZ,
	IDC_BTN_REVERSE_XZ,
	IDC_BTN_REVERSE_XY,

	IDC_BTN_321_PLANE,
	IDC_BTN_321_LINE,
	IDC_BTN_321_POS,
	IDC_BTN_321_PLANE_RESET,
	IDC_BTN_321_LINE_RESET,
	IDC_BTN_321_POS_RESET,
	IDC_BTN_321_PLANE_REVERSE,
	IDC_BTN_321_LINE_REVERSE,

	IDC_BTN_POS,
	IDC_BTN_AXIS_X,
	IDC_BTN_AXIS_Y,
	IDC_BTN_AXIS_Z,
	IDC_BTN_XYZ_POS_RESET,
	IDC_BTN_AXIS_X_RESET,
	IDC_BTN_AXIS_Y_RESET,
	IDC_BTN_AXIS_Z_RESET,
	IDC_BTN_AXIS_X_REVERSE,
	IDC_BTN_AXIS_Y_REVERSE,
	IDC_BTN_AXIS_Z_REVERSE,

	ID_List1,
	ID_MENU1,
	ID_MENU2,
	ID_MENU3,
	ID_MENU4,
	ID_MENU5,
	ID_MENU6,
	ID_MENU7,
	ID_MENU8,
	ID_MENU9,
	ID_MENU10,
	ID_MENU11,
	ID_COMBOX1,
	ID_COMBOX2,
	ID_COMBOX3,
	ID_Static1,
	ID_Static2,
	ID_Static3

};

IMPLEMENT_DYNCREATE(build3plane, CView)

BEGIN_MESSAGE_MAP(build3plane, CView)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDC_BTN_3PLANE, OnButton3plane)
	ON_BN_CLICKED(IDC_BTN_321, OnButton321)
	ON_BN_CLICKED(IDC_BTN_XYZ, OnButtonXYZ)
	ON_BN_CLICKED(IDC_BTN_OK, OnDone)

	ON_BN_CLICKED(IDC_BTN_PLANE_YZ, OnButtonFirstplane)
	ON_BN_CLICKED(IDC_BTN_PLANE_XZ, OnButtonSecondplane)
	ON_BN_CLICKED(IDC_BTN_PLANE_XY, OnButtonThirdplane)
	ON_BN_CLICKED(IDC_BTN_RESET_YZ, OnResetFirstplane)
	ON_BN_CLICKED(IDC_BTN_RESET_XZ, OnResetSecondplane)
	ON_BN_CLICKED(IDC_BTN_RESET_XY, OnResetThirdplane)
	ON_BN_CLICKED(IDC_BTN_REVERSE_YZ, OnReverseFirstplane)
	ON_BN_CLICKED(IDC_BTN_REVERSE_XZ, OnReverseSecondplane)
	ON_BN_CLICKED(IDC_BTN_REVERSE_XY, OnReverseThirdplane)

	ON_BN_CLICKED(IDC_BTN_321_PLANE, OnButton321plane)
	ON_BN_CLICKED(IDC_BTN_321_LINE, OnButton321line)
	ON_BN_CLICKED(IDC_BTN_321_POS, OnButton321pos)
	ON_BN_CLICKED(IDC_BTN_321_PLANE_RESET, OnResetPlane)
	ON_BN_CLICKED(IDC_BTN_321_LINE_RESET, OnResetLine)
	ON_BN_CLICKED(IDC_BTN_321_POS_RESET, OnResetPos)
	ON_BN_CLICKED(IDC_BTN_321_PLANE_REVERSE, OnReversePlane)
	ON_BN_CLICKED(IDC_BTN_321_LINE_REVERSE, OnReverseLine)

	ON_BN_CLICKED(IDC_BTN_POS, OnButtonpos)
	ON_BN_CLICKED(IDC_BTN_AXIS_X, OnButtonX)
	ON_BN_CLICKED(IDC_BTN_AXIS_Y, OnButtonY)
	ON_BN_CLICKED(IDC_BTN_AXIS_Z, OnButtonZ)
	ON_BN_CLICKED(IDC_BTN_XYZ_POS_RESET, OnResetXYZPos)
	ON_BN_CLICKED(IDC_BTN_AXIS_X_RESET, OnResetX)
	ON_BN_CLICKED(IDC_BTN_AXIS_Y_RESET, OnResetY)
	ON_BN_CLICKED(IDC_BTN_AXIS_Z_RESET, OnResetZ)
	ON_BN_CLICKED(IDC_BTN_AXIS_X_REVERSE, OnReverseX)
	ON_BN_CLICKED(IDC_BTN_AXIS_Y_REVERSE, OnReverseY)
	ON_BN_CLICKED(IDC_BTN_AXIS_Z_REVERSE, OnReverseZ)

	ON_NOTIFY(NM_RCLICK, ID_List1, OnListCtrlRClick)
	//ON_COMMAND(ID_deleteButton, OnDeleteButton)
	ON_COMMAND(ID_MENU1, ONMenuHide)
	ON_COMMAND(ID_MENU2, ONMenuShow)
	ON_COMMAND(ID_MENU3, ONMenuDelete)
	ON_COMMAND(ID_MENU4, ONParallePlane)
	ON_COMMAND(ID_MENU5, ONVerticalPlane)
	ON_COMMAND(ID_MENU6, ONAveragePlane)
	ON_COMMAND(ID_MENU7, ONVerticalline)

	ON_COMMAND(ID_MENU9, ONRotateX)
	ON_COMMAND(ID_MENU10, ONRotateY)
	ON_COMMAND(ID_MENU11, ONRotateZ)


	ON_CBN_SELCHANGE(ID_COMBOX1, OnComChangeX)
	ON_CBN_SELCHANGE(ID_COMBOX2, OnComChangeY)
	ON_CBN_SELCHANGE(ID_COMBOX3, OnComChangeZ)

END_MESSAGE_MAP()

build3plane::build3plane()
{
	//m_popmenu.LoadMenuA(IDR_MENU1);

}

CStl3DLasetDoc* build3plane::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStl3DLasetDoc)));
	return (CStl3DLasetDoc*)m_pDocument;
}

int build3plane::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码

	//m_BtnFunction.Create("三面", BS_OWNERDRAW| BS_AUTORADIOBUTTON, CRect(0,0,100, 50), this, IDC_BTN_3PLANE);
	BtnCreate();
	ReSize();

	Show3PlaneCtrl(SW_SHOWNORMAL);
	Show321Ctrl(SW_HIDE);
	ShowXyzCtrl(SW_HIDE);
	
	m_BtnResetYZ.EnableWindow(FALSE);
	m_BtnResetXZ.EnableWindow(FALSE);
	m_BtnResetXY.EnableWindow(FALSE);
	m_BtnReverseYZ.EnableWindow(FALSE);
	m_BtnReverseXZ.EnableWindow(FALSE);
	m_BtnReverseXY.EnableWindow(FALSE);
	/*Enable3PlaneCtrl(FALSE);
	Enable321Ctrl(FALSE);
	EnableXyzCtrl(FALSE);*/

	return 0;
}

void build3plane::CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon)
{
	btn.Create(ctrlid, CPoint(0, 0), this);
	btn.SetToolTip(tooltip);
	btn.SetWindowText(text);
	btn.SetIcon(icon);
}

void build3plane::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	if (pView->m_Benchmark)
	{
		PageSwitch();
		Enable3PlaneCtrl(TRUE);
		Enable321Ctrl(TRUE);
		EnableXyzCtrl(TRUE); m_BtnOk.EnableWindow(TRUE);
		m_combox1.EnableWindow(TRUE); m_combox2.EnableWindow(TRUE); m_combox3.EnableWindow(TRUE);
	}
	else
	{
		Enable3PlaneCtrl(FALSE);
		Enable321Ctrl(FALSE);
		EnableXyzCtrl(FALSE); m_BtnOk.EnableWindow(FALSE);
		m_combox1.EnableWindow(FALSE); m_combox2.EnableWindow(FALSE); m_combox3.EnableWindow(FALSE);
	}
	CString columnTitle;
	//static int planenum = 0; static int linenum = 0;
	CStl3DLasetDoc* pDoc = GetDocument();
	int planenum = pView->ActiveSelect.planenum; int linenum = pView->ActiveSelect.linenum;
	if (pView->m_listupdate && (!pDoc->switchflag) && pView->GetActiveMenu() == MenuType::Feature)
	{
		if (pView->ActiveSelect.planesum.size() != PlaneIndex.size())
		{
			columnTitle.Format(_T("平面Plane%d"), planenum);
			m_List.InsertItem(m_List.GetItemCount(), columnTitle);
			PlaneIndex.emplace_back(std::move(m_List.GetItemCount() - 1));
			//planenum++;
		}
		if (pView->ActiveSelect.line.size() / 2 != LineIndex.size())
		{
			columnTitle.Format(_T("直线Line%d"), linenum);
			m_List.InsertItem(m_List.GetItemCount(), columnTitle);
			LineIndex.emplace_back(std::move(m_List.GetItemCount() - 1));
			//linenum++;
		}
	}
	else
	{
		m_List.DeleteAllItems();
		PlaneIndex.clear(); LineIndex.clear();
		//planenum = 0; linenum = 0;
	}
}

void build3plane::OnButton3plane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->SwitchCoord(CoordMethod::method_3plane);
	
	Show3PlaneCtrl(SW_SHOWNORMAL);
	Show321Ctrl(SW_HIDE);
	ShowXyzCtrl(SW_HIDE);
}

void build3plane::OnButton321()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->SwitchCoord(CoordMethod::method_321);
	
	Show3PlaneCtrl(SW_HIDE);
	Show321Ctrl(SW_SHOWNORMAL);
	ShowXyzCtrl(SW_HIDE);
}

void build3plane::OnButtonXYZ()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->SwitchCoord(CoordMethod::method_xyz);
	
	Show3PlaneCtrl(SW_HIDE);
	Show321Ctrl(SW_HIDE);
	ShowXyzCtrl(SW_SHOWNORMAL);	
}

void build3plane::OnButtonFirstplane()//按两次重置
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_3plane.SetActive(0); 
}

void build3plane::OnButtonSecondplane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_3plane.SetActive(1);
}

void build3plane::OnButtonThirdplane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_3plane.SetActive(2);
}
void build3plane::OnButton321plane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_321.SetActive(2);
}

void build3plane::OnButton321line()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_321.SetActive(0);
}

void build3plane::OnButton321pos()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_321.SetActive(3);
}

void build3plane::OnButtonpos()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_xyz.SetActive(3);
}

void build3plane::OnButtonX()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_xyz.SetActive(0);
}

void build3plane::OnButtonY()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_xyz.SetActive(1);
}

void build3plane::OnButtonZ()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_xyz.SetActive(2);
}

void build3plane::OnResetFirstplane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_3plane.Firstplane.clear(); pView->coord_3plane.Xaction = false; pView->coord_3plane.SetActive(0);
	pView->coord_3plane.IndexPop(0); pView->coord_3plane.UpdateNewCoord();
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
	//GetDlgItem(IDB_BTN14)->EnableWindow(true); GetDlgItem(IDB_BTN17)->EnableWindow(true);
}
void build3plane::OnResetSecondplane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_3plane.Secondplane.clear(); pView->coord_3plane.Yaction = false; pView->coord_3plane.SetActive(1);
	pView->coord_3plane.IndexPop(1); pView->coord_3plane.UpdateNewCoord();
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
	//GetDlgItem(IDB_BTN15)->EnableWindow(true); GetDlgItem(IDB_BTN18)->EnableWindow(true);
}
void build3plane::OnResetThirdplane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_3plane.Thirdplane.clear(); pView->coord_3plane.Zaction = false; pView->coord_3plane.SetActive(2);
	pView->coord_3plane.IndexPop(2); pView->coord_3plane.UpdateNewCoord();
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
	//GetDlgItem(IDB_BTN16)->EnableWindow(true); GetDlgItem(IDB_BTN19)->EnableWindow(true);
}
void build3plane::OnReverseFirstplane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CCoordinateThreePlane& activecoord = pView->coord_3plane;
	activecoord.SetAxis(0, -activecoord.Xray);
	activecoord.SetAxis(2, glm::cross(activecoord.Xray, activecoord.GetAxis(1)));
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
	//pView->BuildOneDirection(activecoord, -activecoord.Xray,0);
}
void build3plane::OnReverseSecondplane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CCoordinateThreePlane& activecoord = pView->coord_3plane;
	activecoord.SetAxis(1, -activecoord.Yray);
	activecoord.SetAxis(0, glm::cross(activecoord.Yray, activecoord.GetAxis(2)));
	//pView->BuildOneDirection(activecoord, -activecoord.Yray,1);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnReverseThirdplane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CCoordinateThreePlane& activecoord = pView->coord_3plane;
	activecoord.SetAxis(2, -activecoord.Zray);
	activecoord.SetAxis(1, glm::cross(activecoord.Zray, activecoord.GetAxis(0)));
	//pView->BuildOneDirection(activecoord, -activecoord.Zray,2);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}


//321的重置需要和其他二者区分开
void build3plane::OnResetPlane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_321.SetActive(2);
	pView->coord_321.Thirdplane.clear(); pView->coord_321.Firstline.clear(); pView->coord_321.index.clear();
	pView->coord_321.Zaction = false; pView->coord_321.Xaction = false; pView->coord_321.CenterAction = false; pView->coord_321.Centerpoint.clear();

	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnResetLine()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_321.SetActive(0);
	pView->coord_321.Xaction = false; pView->coord_321.Firstline.clear(); pView->coord_321.CenterAction = false; pView->coord_321.Centerpoint.clear();
	pView->coord_321.IndexPop(0); pView->coord_321.IndexPop(3); //清除x向和位置优先级数据
	/*m_Btn321Pos.EnableWindow(false); m_Btn321LineReset.EnableWindow(false);
	m_Btn321PosReset.EnableWindow(false); m_Btn321Pos.EnableWindow(false);*/
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnResetPos()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_321.CenterAction = false; pView->coord_321.Centerpoint.clear(); pView->coord_321.IndexPop(3);
	pView->coord_321.SetActive(3);
	/*m_Btn321PosReset.EnableWindow(false);*/
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnReversePlane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CCoordinate321& activecoord = pView->coord_321;
	activecoord.SetAxis(2, -activecoord.Zray);
	activecoord.SetAxis(1, glm::cross(activecoord.Zray, activecoord.Xray));
	//pView->BuildOneDirection(activecoord, -activecoord.Zray,2);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnReverseLine()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CCoordinate321& activecoord = pView->coord_321;
	activecoord.SetAxis(0, -activecoord.Xray);
	activecoord.SetAxis(2, glm::cross(activecoord.Xray, activecoord.GetAxis(1)));
	//pView->BuildOneDirection(activecoord, -activecoord.Xray,0);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}

void build3plane::OnResetXYZPos()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_xyz.CenterAction = false;  
	pView->coord_xyz.Centerpoint.clear(); 
	pView->coord_xyz.SetActive(3);
	m_BtnXyzPosReset.EnableWindow(FALSE); 
	pView->coord_xyz.IndexPop(3); 
	pView->coord_xyz.UpdateNewCoord();
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}

void build3plane::OnResetX()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_xyz.Xaction = false; 
	pView->coord_xyz.SetActive(0);
	pView->coord_xyz.Firstline.clear(); 
	pView->coord_xyz.IndexPop(0); 
	pView->coord_xyz.UpdateNewCoord();
	m_BtnAxisXReset.EnableWindow(FALSE); 
	m_BtnAxisXReverse.EnableWindow(FALSE);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnResetY()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_xyz.Yaction = false; 
	pView->coord_xyz.SetActive(1);
	pView->coord_xyz.Secondline.clear(); 
	pView->coord_xyz.IndexPop(1); 
	pView->coord_xyz.UpdateNewCoord();
	m_BtnAxisYReset.EnableWindow(FALSE); 
	m_BtnAxisYReverse.EnableWindow(FALSE);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnResetZ()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	pView->coord_xyz.Zaction = false; 
	pView->coord_xyz.SetActive(2);
	pView->coord_xyz.Thirdline.clear(); 
	pView->coord_xyz.IndexPop(2);
	pView->coord_xyz.UpdateNewCoord();
	m_BtnAxisZReset.EnableWindow(FALSE); 
	m_BtnAxisZReverse.EnableWindow(FALSE);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnReverseX()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CCoordinateXYZ& activecoord = pView->coord_xyz;
	activecoord.SetAxis(0, -activecoord.Xray);
	activecoord.SetAxis(2, glm::cross(activecoord.Xray, activecoord.GetAxis(1)));
	//pView->BuildOneDirection(activecoord, -activecoord.Xray, 0);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnReverseY()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CCoordinateXYZ& activecoord = pView->coord_xyz;
	activecoord.SetAxis(1, -activecoord.Yray);
	activecoord.SetAxis(0, glm::cross(activecoord.Yray, activecoord.GetAxis(2)));
	//pView->BuildOneDirection(activecoord, -activecoord.Yray, 1);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
void build3plane::OnReverseZ()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CCoordinateXYZ& activecoord = pView->coord_xyz;
	activecoord.SetAxis(2, -activecoord.Zray);
	activecoord.SetAxis(1, glm::cross(activecoord.Zray, activecoord.GetAxis(0)));
	//pView->BuildOneDirection(activecoord, -activecoord.Zray, 2);
	pView->Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}

void build3plane::OnInitialUpdate()
{
	m_List.ModifyStyle(0, LVS_REPORT | LVS_SHOWSELALWAYS);
	m_List.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_SINGLESEL | LVS_EX_HEADERDRAGDROP | LVS_EX_CHECKBOXES);
	m_List.SetTextColor(RGB(0, 0, 255));                  //显示字体的颜色
	/*DWORD dwStyle = m_List.GetStyle();
	dwStyle |= LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT | LVS_SHOWSELALWAYS;
	m_List.SetExtendedStyle(dwStyle);*/
	CRect  rect;
	m_List.GetClientRect(&rect);
	m_List.InsertColumn(0, _T("现存数据"), LVCFMT_LEFT, rect.Width(), 0);

	InitMenu();
	
}

void build3plane::InitMenu()
{
	//面数据的弹出菜单
	m_rotatemenu.CreatePopupMenu();
	m_rotatemenu.AppendMenuA(MF_STRING, ID_MENU9, _T("x向矫正"));
	m_rotatemenu.AppendMenuA(MF_STRING, ID_MENU10, _T("y向矫正"));
	m_rotatemenu.AppendMenuA(MF_STRING, ID_MENU11, _T("z向矫正"));
	SetmenuBitmap(&m_rotatemenu, IDB_BITMAP7, 0);
	SetmenuBitmap(&m_rotatemenu, IDB_BITMAP8, 1);
	SetmenuBitmap(&m_rotatemenu, IDB_BITMAP9, 2);


	m_planemenu.CreatePopupMenu();
	m_planemenu.AppendMenuA(MF_STRING, ID_MENU4, _T("过点平行"));
	m_planemenu.AppendMenuA(MF_STRING, ID_MENU5, _T("过点垂直"));
	m_planemenu.AppendMenuA(MF_STRING, ID_MENU6, _T("两面平均"));
	m_planemenu.AppendMenuA(MF_POPUP, (UINT)m_rotatemenu.m_hMenu, _T("手动矫正"));
	m_planemenu.AppendMenuA(MF_STRING, ID_MENU1, _T("隐藏"));
	m_planemenu.AppendMenuA(MF_STRING, ID_MENU2, _T("显示"));
	m_planemenu.AppendMenuA(MF_STRING, ID_MENU3, _T("删除"));

 	SetmenuBitmap(&m_planemenu, IDB_BITMAP4, 0);
 	SetmenuBitmap(&m_planemenu, IDB_BITMAP2, 1);
	SetmenuBitmap(&m_planemenu, IDB_BITMAP5, 2);
	SetmenuBitmap(&m_planemenu, IDB_BITMAP6, 3);

	//先数据的弹出菜单
	m_linemenu.CreatePopupMenu();
	m_linemenu.AppendMenuA(MF_STRING, ID_MENU7, _T("过点垂直"));
	m_linemenu.AppendMenuA(MF_STRING, ID_MENU1, _T("隐藏"));
	m_linemenu.AppendMenuA(MF_STRING, ID_MENU2, _T("显示"));
	m_linemenu.AppendMenuA(MF_STRING, ID_MENU3, _T("删除"));

	m_combox1.InsertString(0, _T("x")); m_combox1.InsertString(1, _T("y")); m_combox1.InsertString(2, _T("z"));
	m_combox2.InsertString(0, _T("y")); m_combox2.InsertString(1, _T("z")); m_combox2.InsertString(2, _T("x"));
	m_combox3.InsertString(0, _T("z")); m_combox3.InsertString(1, _T("x")); m_combox3.InsertString(2, _T("y"));
	m_combox1.SetCurSel(0); m_combox2.SetCurSel(0); m_combox3.SetCurSel(0);

}

void build3plane::SetmenuBitmap(CMenu* menu, UINT bitmapId, UINT index)
{
	HBITMAP hBmp = (HBITMAP)::LoadImage(AfxGetResourceHandle(),
		MAKEINTRESOURCE(bitmapId),
		IMAGE_BITMAP,
		32, 32, // cx,cy
		LR_CREATEDIBSECTION | LR_LOADMAP3DCOLORS);

	CBitmap bmp;
	bmp.Attach(hBmp);
	menu->SetMenuItemBitmaps(index, MF_BYPOSITION, &bmp, &bmp);
	bmp.Detach();
}

void build3plane::OnDeleteButton()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	vector<glm::vec4>& planesum = pView->ActiveSelect.planesum; vector<glm::vec3>& plane = pView->ActiveSelect.plane; vector<glm::vec3>& line = pView->ActiveSelect.line;
	for (int i = m_List.GetItemCount() - 1; i >= 0; i--)
	{
		if (m_List.GetCheck(i))
		{
			auto planenum = find(PlaneIndex.begin(), PlaneIndex.end(), i);
			auto linenum = find(LineIndex.begin(), LineIndex.end(), i);
			//int pos;//所选面/线各自所在位置
			if (planenum != PlaneIndex.end())//选择项为平面
			{
				int pos = std::distance(PlaneIndex.begin(), planenum);//第几个面
				planesum.erase(planesum.begin() + pos);
				plane.erase(plane.begin() + pos * 4, plane.begin() + pos * 4 + 4);
				PlaneIndex.erase(planenum);
				pView->ActiveSelect.planelist.erase(pView->ActiveSelect.planelist.begin() + pos);
				pView->SetUpdate(DrawType::quad);
				//planenum = PlaneIndex.begin() + pos;
			}
			else if (linenum != LineIndex.end())
			{
				int pos = std::distance(LineIndex.begin(), linenum);//第几条线
				line.erase(line.begin() + pos * 2, line.begin() + pos * 2 + 2);
				LineIndex.erase(linenum);
				pView->ActiveSelect.linelist.erase(pView->ActiveSelect.linelist.begin() + pos);
				pView->SetUpdate(DrawType::line);
				//linenum = LineIndex.begin() + pos;
			}
			for (int k = 0; k < PlaneIndex.size(); k++)
			{
				if (PlaneIndex[k] > i)
				{
					PlaneIndex[k]--;
				}
			}
			for (int k = 0; k < LineIndex.size(); k++)
			{
				if (LineIndex[k] > i)
				{
					LineIndex[k]--;
				}
			}
			m_List.DeleteItem(i);
		}
	}
}

void build3plane::OnListCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	CPoint pt; GetCursorPos(&pt);
	m_List.ScreenToClient(&pt);
	UINT flags = 0;
	int nItem = m_List.HitTest(pt, &flags);
	if (flags & LVHT_ONITEM)//鼠标在列表项上
	{
		m_List.ClientToScreen(&pt);
		m_List.SetItemState(nItem, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);//选中当前项
		auto planenum = find(PlaneIndex.begin(), PlaneIndex.end(), nItem);
		auto linenum = find(LineIndex.begin(), LineIndex.end(), nItem);
		if (planenum != PlaneIndex.end())
		{
			FocusIndex = planenum - PlaneIndex.begin();
			m_planemenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, this);
		}
		else if (linenum != LineIndex.end())
		{
			FocusIndex = linenum - LineIndex.begin();
			m_linemenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, this);
		}
	}
}

void build3plane::ONRotateX()
{
	glm::vec3 axis = glm::vec3(1.0f, 0.0, 0.0);
	RotateAction(axis);
}

void build3plane::ONRotateY()
{
	glm::vec3 axis = glm::vec3(0.0, 1.0f, 0.0);
	RotateAction(axis);
}

void build3plane::ONRotateZ()
{
	glm::vec3 axis = glm::vec3(0.0, 0.0, 1.0f);
	RotateAction(axis);
}

void build3plane::RotateAction(glm::vec3 axis)
{
	CStl3DLasetView* pview = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CStl3DLasetDoc* pDoc = GetDocument();
	CSelectType& ActiveSelect = pview->ActiveSelect;
	vector<glm::vec4>& planesum = pview->ActiveSelect.planesum;

	glm::mat4 trans = CSelectType::manualtrans(lasttype, axis, planesum[FocusIndex]);
	pDoc->m_Part.GetEntity(pDoc->activenum)->rotate(trans);
	/*for (int i = 0; i < m_List.GetItemCount(); i++)
	{
		if (m_List.GetItemState(i, LVIS_FOCUSED) == LVIS_FOCUSED)
		{
			glm::mat4 trans = CSelectType::manualtrans(lasttype, axis, planesum[FocusIndex]);
			pDoc->m_Part.GetEntity(pDoc->activenum)->rotate(trans);
			break;
		}
	}*/
	m_List.DeleteAllItems(); PlaneIndex.clear(); LineIndex.clear();
	lasttype = axis;
	pview->SetUpdate(DrawType::stl); 
	pview->SwitchSelectFunc(SelectState::Null);
}

void build3plane::ONMenuHide()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	vector<ShowList>& planelist = pView->ActiveSelect.planelist; vector<ShowList>& linelist = pView->ActiveSelect.linelist;
	for (int i = 0; i < m_List.GetItemCount(); i++)
	{
		if (m_List.GetItemState(i, LVIS_FOCUSED) == LVIS_FOCUSED)
		{
			auto planenum = find(PlaneIndex.begin(), PlaneIndex.end(), i);
			auto linenum = find(LineIndex.begin(), LineIndex.end(), i);
			if (planenum != PlaneIndex.end())//选择项为平面
			{
				int pos = std::distance(PlaneIndex.begin(), planenum);//第几个面
				planelist[pos].state = false;
				pView->SetUpdate(DrawType::quad);
			}
			else if (linenum != LineIndex.end())
			{
				int pos = std::distance(LineIndex.begin(), linenum);//第几个面
				linelist[pos].state = false;
				pView->SetUpdate(DrawType::line);
			}
			break;
		}
	}
	
}

void build3plane::ONMenuShow()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	vector<ShowList>& planelist = pView->ActiveSelect.planelist; vector<ShowList>& linelist = pView->ActiveSelect.linelist;
	for (int i = 0; i < m_List.GetItemCount(); i++)
	{
		if (m_List.GetItemState(i, LVIS_FOCUSED) == LVIS_FOCUSED)
		{
			auto planenum = find(PlaneIndex.begin(), PlaneIndex.end(), i);
			auto linenum = find(LineIndex.begin(), LineIndex.end(), i);
			if (planenum != PlaneIndex.end())//选择项为平面
			{
				int pos = std::distance(PlaneIndex.begin(), planenum);//第几个面
				planelist[pos].state = true;
				pView->SetUpdate(DrawType::quad);
			}
			else if (linenum != LineIndex.end())
			{
				int pos = std::distance(LineIndex.begin(), linenum);//第几条线
				linelist[pos].state = true;
				pView->SetUpdate(DrawType::line);
			}
			break;
		}
	}
}

void build3plane::ONMenuDelete()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	vector<glm::vec4>& planesum = pView->ActiveSelect.planesum; vector<glm::vec3>& plane = pView->ActiveSelect.plane; vector<glm::vec3>& line = pView->ActiveSelect.line;
	for (int i = 0; i < m_List.GetItemCount(); i++)
	{
		//if (m_List.GetItemState(i, LVIS_FOCUSED) == LVIS_FOCUSED)
		if(m_List.GetItemState(i, LVIS_FOCUSED) == LVIS_FOCUSED)
		{
			auto planenum = find(PlaneIndex.begin(), PlaneIndex.end(), i);
			auto linenum = find(LineIndex.begin(), LineIndex.end(), i);
			//int pos;//所选面/线各自所在位置
			if (planenum != PlaneIndex.end())//选择项为平面
			{
				int pos = std::distance(PlaneIndex.begin(), planenum);//第几个面
				planesum.erase(planesum.begin() + pos);
				plane.erase(plane.begin() + pos * 4, plane.begin() + pos * 4 + 4);
				PlaneIndex.erase(planenum);
				pView->ActiveSelect.planelist.erase(pView->ActiveSelect.planelist.begin() + pos);
				pView->SetUpdate(DrawType::quad);
				//planenum = PlaneIndex.begin() + pos;
			}
			else if (linenum != LineIndex.end())
			{
				int pos = std::distance(LineIndex.begin(), linenum);//第几条线
				line.erase(line.begin() + pos * 2, line.begin() + pos * 2 + 2);
				LineIndex.erase(linenum);
				pView->ActiveSelect.linelist.erase(pView->ActiveSelect.linelist.begin() + pos);
				pView->SetUpdate(DrawType::line);
				//linenum = LineIndex.begin() + pos;
			}
			for (int k = 0; k < PlaneIndex.size(); k++)
			{
				if (PlaneIndex[k] > i)
				{
					PlaneIndex[k]--;
				}
			}
			for (int k = 0; k < LineIndex.size(); k++)
			{
				if (LineIndex[k] > i)
				{
					LineIndex[k]--;
				}
			}
			m_List.DeleteItem(i);
			//break;
		}
	}
}

void build3plane::ONParallePlane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	vector<glm::vec4>& planesum = pView->ActiveSelect.planesum;
	if (planesum.size() > FocusIndex)
	{
		planesum.emplace_back(std::move(planesum[FocusIndex]));
		//pView->ActiveSelect.planeindex.push_back(++planenum);
		pView->ActiveSelect.SwitchSelectFuc(SelectState::singlepoint);
	}
}

void build3plane::ONVerticalPlane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	vector<glm::vec4>& planesum = pView->ActiveSelect.planesum;
	int selectplane[100]; int size = 0;
	for (int k = 0; k < PlaneIndex.size(); k++)
	{
		if (m_List.GetCheck(PlaneIndex[k]))
		{
			selectplane[size++] = k;
		}
	}
	if (size == 2)
	{
		pView->ActiveSelect.SwitchSelectFuc(SelectState::singlepoint);
		//所求垂直于最新存储的两个面参数的面的法向量
		glm::vec3 plane1 = planesum[selectplane[0]]; glm::vec3 plane2 = planesum[selectplane[1]];
		if (plane1 == plane2)
			pView->MessageBox("请选择不平行的两平面");
		else
		{
			glm::vec3 arr = glm::normalize(glm::cross(plane1, plane2));
			planesum.emplace_back(glm::vec4(arr, 0.0f));
		}
		//pView->ActiveSelect.planeindex.push_back(++planenum);
	}
	else
		pView->MessageBox("该操作需两个面");
	m_List.SetCheck(PlaneIndex[selectplane[0]], FALSE); m_List.SetCheck(PlaneIndex[selectplane[1]], FALSE);
	pView->Invalidate();
}

void build3plane::ONAveragePlane()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	vector <glm::vec3>& plane = pView->ActiveSelect.plane;
	int selectplane[100]; int size = 0;
	for (int k = 0; k < PlaneIndex.size(); k++)
	{
		if (m_List.GetCheck(PlaneIndex[k]))
		{
			selectplane[size++] = k;
		}
	}
	if (size == 2)
	{
		int index1 = selectplane[0] * 4; int index2 = selectplane[1] * 4;
		glm::vec3 p1 = (plane[index2] + plane[index1]) * glm::vec3(0.5, 0.5, 0.5); glm::vec3 p2 = (plane[index2 + 1] + plane[index1 + 1]) * glm::vec3(0.5, 0.5, 0.5);
		glm::vec3 p3 = (plane[index2 + 2] + plane[index1 + 2]) * glm::vec3(0.5, 0.5, 0.5); glm::vec3 p4 = (plane[index2 + 3] + plane[index1 + 3]) * glm::vec3(0.5, 0.5, 0.5);
		plane.reserve(4);
		plane.emplace_back(std::move(p1)); plane.emplace_back(std::move(p2)); plane.emplace_back(std::move(p3)); plane.emplace_back(std::move(p4));
		glm::vec3 k1 = p2 - p1; glm::vec3 k2 = p3 - p1;
		glm::vec3 normal = glm::normalize(glm::vec3((k1.y * k2.z - k1.z * k2.y), (k1.z * k2.x - k1.x * k2.z), (k1.x * k2.y - k1.y * k2.x)));
		float x = normal.x; float y = normal.y; float z = normal.z; float w = -x * p1.x - y * p1.y - z * p1.z;
		pView->ActiveSelect.planesum.emplace_back(glm::vec4(x, y, z, w));
		//pView->ActiveSelect.planeindex.push_back(++planenum);
		pView->ActiveSelect.planelist.push_back(ShowList(++pView->ActiveSelect.planenum, true, CPoint3D(p2.x, p2.y, p2.z)));
		pView->SetUpdate(DrawType::quad);
	}
	else
		pView->MessageBox("该操作需两个面");
	m_List.SetCheck(PlaneIndex[selectplane[0]], FALSE); m_List.SetCheck(PlaneIndex[selectplane[1]], FALSE);
	pView->Invalidate(); ::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
}

void build3plane::ONVerticalline()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	vector<glm::vec3> line = pView->ActiveSelect.line;
	if (line.size() > FocusIndex)
	{
		glm::vec3 arr = line[FocusIndex * 2 + 1] - line[FocusIndex * 2];//最新两轴
		pView->ActiveSelect.planesum.push_back(glm::vec4(arr, 0.0f));
		//pView->ActiveSelect.planeindex.push_back(++planenum);
		pView->ActiveSelect.SwitchSelectFuc(SelectState::singlepoint);
	}
}

void build3plane::OnComChangeX()
{
	int nItem = m_combox1.GetCurSel();
	ComChange(nItem);
}
void build3plane::OnComChangeY()
{
	int nItem = m_combox2.GetCurSel();
	ComChange(nItem);
}
void build3plane::OnComChangeZ()
{
	int nItem = m_combox3.GetCurSel();
	ComChange(nItem);
}

void build3plane::ComChange(int nItem)
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CCoordinate* ActiveMethod = pView->GetActiveCoord();
	//当前m_combox选取索引更新
	int activeindex = -1;
	switch (pView->GetActiveMethod())
	{
	case CoordMethod::method_3plane:
		activeindex = comindex[0]; comindex[0] = nItem; break;
	case CoordMethod::method_321:
		activeindex = comindex[1]; comindex[1] = nItem; break;
	case CoordMethod::method_xyz:
		activeindex = comindex[2]; comindex[2] = nItem; break;
	}
	glm::vec3 Firstray = ActiveMethod->GetAxis(activeindex); glm::vec3 Secondray = ActiveMethod->GetAxis((activeindex + 1) % 3); glm::vec3 Thirdray = ActiveMethod->GetAxis((activeindex + 2) % 3);
	switch (nItem)
	{
	case 0:
		ActiveMethod->SetAxis(0, Firstray); ActiveMethod->SetAxis(1, Secondray); ActiveMethod->SetAxis(2, Thirdray);
		m_combox1.SetCurSel(0); m_combox2.SetCurSel(0); m_combox3.SetCurSel(0);
		break;
	case 1:
		ActiveMethod->SetAxis(0, Thirdray); ActiveMethod->SetAxis(1, Firstray); ActiveMethod->SetAxis(2, Secondray);
		m_combox1.SetCurSel(1); m_combox2.SetCurSel(1); m_combox3.SetCurSel(1);
		break;
	case 2:
		ActiveMethod->SetAxis(0, Secondray); ActiveMethod->SetAxis(1, Thirdray); ActiveMethod->SetAxis(2, Firstray);
		m_combox1.SetCurSel(2); m_combox2.SetCurSel(2); m_combox3.SetCurSel(2);
		break;
	default:
		break;
	}
	pView->Invalidate(FALSE);
}

void build3plane::OnDone()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CStl3DLasetDoc* pDoc = GetDocument(); 
	glm::mat4 trans = pView->ActiveCoord->SaveCoord();
	pDoc->pSTLModel->rotate(trans);
	pView->ActiveCoord->ClearAllData(); 
	pView->ActiveSelect.SwitchSelectFuc(SelectState::Null);
	pView->m_Benchmark = false;
	//::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_CoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
	Invalidate(FALSE);
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->GetSafeHwnd(), WM_PAINT, 0, 0);
	pView->SetUpdate(DrawType::stl); pView->SetUpdate(DrawType::quad); pView->SetUpdate(DrawType::line);
}

void build3plane::PageSwitch()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	CCoordinate* activemethod = pView->GetActiveCoord();
	int state = activemethod->Xaction + activemethod->Yaction + activemethod->Zaction;
	if (state == 0)
	{
		activemethod->SetAxis(0, glm::vec3(1.0, 0.0, 0.0));
		activemethod->SetAxis(1, glm::vec3(0.0, 1.0, 0.0));
		activemethod->SetAxis(2, glm::vec3(0.0, 0.0, 1.0));
	}
	switch (pView->GetActiveMethod())
	{
	case CoordMethod::method_3plane:
		m_BtnResetYZ.EnableWindow(FALSE); 
		m_BtnResetXZ.EnableWindow(FALSE);
		m_BtnResetXY.EnableWindow(FALSE);
		m_BtnReverseYZ.EnableWindow(FALSE);
		m_BtnReverseXZ.EnableWindow(FALSE);
		m_BtnReverseXY.EnableWindow(FALSE);

		if (activemethod->Firstplane.size() >= 3)
		{
			m_BtnResetYZ.EnableWindow(TRUE);
			m_BtnReverseYZ.EnableWindow(TRUE);
		}
		if (activemethod->Secondplane.size() >= 3)
		{
			m_BtnResetXZ.EnableWindow(TRUE);
			m_BtnReverseXZ.EnableWindow(TRUE);
		}
		if (activemethod->Thirdplane.size() >= 3)
		{
			m_BtnResetXY.EnableWindow(TRUE);
			m_BtnReverseXY.EnableWindow(TRUE);
		}
		break;
	case CoordMethod::method_321:
		m_Btn321Line.EnableWindow(FALSE);
		m_Btn321Pos.EnableWindow(FALSE);
		m_Btn321PlaneReset.EnableWindow(FALSE);
		m_Btn321LineReset.EnableWindow(FALSE);
		m_Btn321PosReset.EnableWindow(FALSE);
		m_Btn321PlaneReverse.EnableWindow(FALSE);
		m_Btn321LineReverse.EnableWindow(FALSE);
		if (activemethod->Thirdplane.size())
		{
			//重置与反向
			m_Btn321PlaneReset.EnableWindow(TRUE);
			if (activemethod->Thirdplane.size() >= 3)
			{
				m_Btn321Line.EnableWindow(TRUE);
				m_Btn321PlaneReverse.EnableWindow(TRUE);
			}
		}
		if (activemethod->Firstline.size())
		{
			//重置与反向
			m_Btn321LineReset.EnableWindow(TRUE);
			if (activemethod->Firstline.size() >= 2)
			{
				m_Btn321Pos.EnableWindow(TRUE);
				m_Btn321LineReverse.EnableWindow(TRUE);
			}
		}
		if (activemethod->Centerpoint.size())
		{
			m_Btn321PosReset.EnableWindow(TRUE);
		}
		break;
	case CoordMethod::method_xyz:
		//m_combox1.SetCurSel(comindex[2]); m_combox2.SetCurSel(comindex[2]); m_combox3.SetCurSel(comindex[2]);

		if (state == 2)
		{
			//禁止手动选定位置以及剩余一轴选定
			if (!activemethod->CenterAction)
				m_BtnPos.EnableWindow(FALSE);
			if (!activemethod->Xaction)
				m_BtnAxisX.EnableWindow(FALSE);
			else if (!activemethod->Yaction)
				m_BtnAxisY.EnableWindow(FALSE);
			else if (!activemethod->Zaction)
				m_BtnAxisZ.EnableWindow(FALSE);
		}
		else
		{
			m_BtnPos.EnableWindow(TRUE); 
			m_BtnAxisX.EnableWindow(TRUE);
			m_BtnAxisY.EnableWindow(TRUE); 
			m_BtnAxisZ.EnableWindow(TRUE);
		}
		if (activemethod->CenterAction)
			m_BtnXyzPosReset.EnableWindow(TRUE);
		if (activemethod->Firstline.size())
		{
			m_BtnAxisXReset.EnableWindow(TRUE); 
			m_BtnAxisXReverse.EnableWindow(TRUE);
		}
		if (activemethod->Secondline.size())
		{
			m_BtnAxisYReset.EnableWindow(TRUE); 
			m_BtnAxisYReverse.EnableWindow(TRUE);
		}
		if (activemethod->Thirdline.size())
		{
			m_BtnAxisZReset.EnableWindow(TRUE); 
			m_BtnAxisZReverse.EnableWindow(TRUE);
		}
		break;
	}
}

void build3plane::BtnCreate()
{
	CreateBtn(m_Btn3Plane, IDC_BTN_3PLANE, _T("三面"), _T("三面"), _T(""));
	CreateBtn(m_Btn321, IDC_BTN_321, _T("3-2-1"), _T("3-2-1"), _T(""));
	CreateBtn(m_BtnXyz, IDC_BTN_XYZ, _T("X-Y-Z"), _T("X-Y-Z"), _T(""));
	CreateBtn(m_BtnOk, IDC_BTN_OK, _T("OK"), _T("OK"), _T(""));

	CreateBtn(m_BtnPlaneYZ, IDC_BTN_PLANE_YZ, _T("YZ"), _T("YZ平面"), _T(""));
	CreateBtn(m_BtnPlaneXZ, IDC_BTN_PLANE_XZ, _T("XZ"), _T("XZ平面"), _T(""));
	CreateBtn(m_BtnPlaneXY, IDC_BTN_PLANE_XY, _T("XY"), _T("XY平面"), _T(""));

	CreateBtn(m_BtnResetYZ, IDC_BTN_RESET_YZ, _T(""), _T("YZ平面 RESET"), _T("reset.png"));
	CreateBtn(m_BtnResetXZ, IDC_BTN_RESET_XZ, _T(""), _T("XZ平面 RESET"), _T("reset.png"));
	CreateBtn(m_BtnResetXY, IDC_BTN_RESET_XY, _T(""), _T("XY平面 RESET"), _T("reset.png"));
	CreateBtn(m_BtnReverseYZ, IDC_BTN_REVERSE_YZ, _T(""), _T("REVERSE YZ平面"), _T("reverse.png"));
	CreateBtn(m_BtnReverseXZ, IDC_BTN_REVERSE_XZ, _T(""), _T("REVERSE XZ平面"), _T("reverse.png"));
	CreateBtn(m_BtnReverseXY, IDC_BTN_REVERSE_XY, _T(""), _T("REVERSE XY平面"), _T("reverse.png"));

	CreateBtn(m_Btn321Plane, IDC_BTN_321_PLANE, _T("平面"), _T("平面"), _T(""));
	CreateBtn(m_Btn321Line, IDC_BTN_321_LINE, _T("线"), _T("线"), _T(""));
	CreateBtn(m_Btn321Pos, IDC_BTN_321_POS, _T("位置"), _T("位置"), _T(""));
	
	CreateBtn(m_Btn321PlaneReset, IDC_BTN_321_PLANE_RESET, _T(""), _T("321 Plane RESET"), _T("reset.png"));
	CreateBtn(m_Btn321LineReset, IDC_BTN_321_LINE_RESET, _T(""), _T("321 Line RESET"), _T("reset.png"));
	CreateBtn(m_Btn321PosReset, IDC_BTN_321_POS_RESET, _T(""), _T("321 Pos RESET"), _T("reset.png"));

	CreateBtn(m_Btn321PlaneReverse, IDC_BTN_321_PLANE_REVERSE, _T(""), _T("321 Plane REVERSE"), _T("reverse.png"));
	CreateBtn(m_Btn321LineReverse, IDC_BTN_321_LINE_REVERSE, _T(""), _T("321 Line REVERSE"), _T("reverse.png"));

	CreateBtn(m_BtnPos, IDC_BTN_POS, _T("位置"), _T("位置"), _T(""));
	CreateBtn(m_BtnAxisX, IDC_BTN_AXIS_X, _T("X轴"), _T("X轴"), _T(""));
	CreateBtn(m_BtnAxisY, IDC_BTN_AXIS_Y, _T("Y轴"), _T("Y轴"), _T(""));
	CreateBtn(m_BtnAxisZ, IDC_BTN_AXIS_Z, _T("Z轴"), _T("Z轴"), _T(""));

	CreateBtn(m_BtnXyzPosReset, IDC_BTN_XYZ_POS_RESET, _T(""), _T("XYZ POS RESET"), _T("reset.png"));
	CreateBtn(m_BtnAxisXReset, IDC_BTN_AXIS_X_RESET, _T(""), _T("X轴 RESET"), _T("reset.png"));
	CreateBtn(m_BtnAxisYReset, IDC_BTN_AXIS_Y_RESET, _T(""), _T("Y轴 RESET"), _T("reset.png"));
	CreateBtn(m_BtnAxisZReset, IDC_BTN_AXIS_Z_RESET, _T(""), _T("Z轴 RESET"), _T("reset.png"));

	CreateBtn(m_BtnAxisXReverse, IDC_BTN_AXIS_X_REVERSE, _T(""), _T("X轴 REVERSE"), _T("reverse.png"));
	CreateBtn(m_BtnAxisYReverse, IDC_BTN_AXIS_Y_REVERSE, _T(""), _T("Y轴 REVERSE"), _T("reverse.png"));
	CreateBtn(m_BtnAxisZReverse, IDC_BTN_AXIS_Z_REVERSE, _T(""), _T("Z轴 REVERSE"), _T("reverse.png"));

	m_List.Create(
		WS_CHILD | WS_VISIBLE,
		CRect(10, 180, 300, 370), this, ID_List1);

	m_combox1.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(10, 400, 70, 430), this, ID_COMBOX1);
	m_combox2.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(80, 400, 140, 430), this, ID_COMBOX2);
	m_combox3.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(150, 400, 210, 430), this, ID_COMBOX3);

	m_static1.Create(_T("第一轴"), WS_CHILD | WS_VISIBLE, CRect(10, 380, 70, 400), this, ID_Static1);
	m_static2.Create(_T("第二轴"), WS_CHILD | WS_VISIBLE, CRect(80, 380, 140, 400), this, ID_Static2);
	m_static3.Create(_T("第三轴"), WS_CHILD | WS_VISIBLE, CRect(150, 380, 210, 400), this, ID_Static3);

// 	CreateBtn(m_BtnVerticalLine, IDC_BTN_VERTICAL_LINE, _T("过点垂直线"), _T("过点垂直线"), _T(""));
// 	CreateBtn(m_BtnVerticalPlane, IDC_BTN_VERTICAL_PLANE, _T("过点垂直二面"), _T("过点垂直二面"), _T(""));
// 	CreateBtn(m_BtnParallePlane, IDC_BTN_PARALLE_PLANE, _T("过点平行面"), _T("过点平行面"), _T(""));

}

void build3plane::SetAmplify(float amplify)
{
	m_Btn3Plane.SetAmplify(amplify);
	m_Btn321.SetAmplify(amplify);
	m_BtnXyz.SetAmplify(amplify);
	m_BtnOk.SetAmplify(amplify);
	m_BtnPlaneYZ.SetAmplify(amplify);
	m_BtnPlaneXZ.SetAmplify(amplify);
	m_BtnPlaneXY.SetAmplify(amplify);

	m_Btn321Plane.SetAmplify(amplify);
	m_Btn321Line.SetAmplify(amplify);
	m_Btn321Pos.SetAmplify(amplify);

	m_BtnPos.SetAmplify(amplify);
	m_BtnAxisX.SetAmplify(amplify);
	m_BtnAxisY.SetAmplify(amplify);
	m_BtnAxisZ.SetAmplify(amplify);

	amplify /= 3.8;
	m_BtnResetYZ.SetAmplify(amplify);
	m_BtnResetXZ.SetAmplify(amplify);
	m_BtnResetXY.SetAmplify(amplify);
	m_BtnReverseYZ.SetAmplify(amplify);
	m_BtnReverseXZ.SetAmplify(amplify);
	m_BtnReverseXY.SetAmplify(amplify);

	m_Btn321PlaneReset.SetAmplify(amplify);
	m_Btn321LineReset.SetAmplify(amplify);
	m_Btn321PosReset.SetAmplify(amplify);
	m_Btn321PlaneReverse.SetAmplify(amplify);
	m_Btn321LineReverse.SetAmplify(amplify);

	m_BtnXyzPosReset.SetAmplify(amplify);
	m_BtnAxisXReset.SetAmplify(amplify);
	m_BtnAxisYReset.SetAmplify(amplify);
	m_BtnAxisZReset.SetAmplify(amplify);
	m_BtnAxisXReverse.SetAmplify(amplify);
	m_BtnAxisYReverse.SetAmplify(amplify);
	m_BtnAxisZReverse.SetAmplify(amplify);

// 	m_BtnVerticalLine.SetAmplify(amplify);
// 	m_BtnVerticalPlane.SetAmplify(amplify);
// 	m_BtnParallePlane.SetAmplify(amplify);
}

void build3plane::ReSize()
{
	if (!m_BtnAxisZ.GetSafeHwnd())
	{
		return;
	}

	float amplify = 0.7;
	SetAmplify(amplify);

	CRect rcBtn;
	m_Btn3Plane.GetWindowRect(rcBtn);
	int SbtnWidth = int(rcBtn.Width() * amplify / 1.8);
	int SbtnHeight = int(rcBtn.Height() * amplify / 2.6);

	CPoint start = CPoint(1, 0);
	CRect rc = CRect(start, CSize(SbtnWidth, SbtnHeight));
	m_Btn3Plane.MoveWindow(rc);

	int btnDist = SbtnWidth + 1;
	rc.OffsetRect(btnDist, 0);
	m_Btn321.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnXyz.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnOk.MoveWindow(rc);
	
	start = CPoint(18, SbtnHeight + 5);
	SbtnWidth /= 1.4;
	rc = CRect(start, CSize(SbtnWidth, SbtnHeight));
	m_BtnPlaneYZ.MoveWindow(rc);
	m_Btn321Plane.MoveWindow(rc);
	m_BtnPos.MoveWindow(rc);

	btnDist = SbtnWidth + 1;
	rc.OffsetRect(btnDist, 0);
	m_BtnResetYZ.MoveWindow(rc);
	m_Btn321PlaneReset.MoveWindow(rc);
	m_BtnXyzPosReset.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnReverseYZ.MoveWindow(rc);
	m_Btn321PlaneReverse.MoveWindow(rc);

	//btnDist = SbtnHeight + 2;
	rc.OffsetRect(-2* btnDist, SbtnHeight + 2);
	m_BtnPlaneXZ.MoveWindow(rc);
	m_Btn321Line.MoveWindow(rc);
	m_BtnAxisX.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnResetXZ.MoveWindow(rc);
	m_Btn321LineReset.MoveWindow(rc);
	m_BtnAxisXReset.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnReverseXZ.MoveWindow(rc);
	m_Btn321LineReverse.MoveWindow(rc);
	m_BtnAxisXReverse.MoveWindow(rc);

	rc.OffsetRect(-2 * btnDist, SbtnHeight + 2);
	m_BtnPlaneXY.MoveWindow(rc);
	m_Btn321Pos.MoveWindow(rc);
	m_BtnAxisY.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnResetXY.MoveWindow(rc);
	m_Btn321PosReset.MoveWindow(rc);
	m_BtnAxisYReset.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnReverseXY.MoveWindow(rc);
	m_BtnAxisYReverse.MoveWindow(rc);

	rc.OffsetRect(-2 * btnDist, SbtnHeight + 2);
	m_BtnAxisZ.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnAxisZReset.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnAxisZReverse.MoveWindow(rc);

// 	SbtnWidth *= 2.2;
// 	start = CPoint(1, btnDist * 5.1);
// 	rc = CRect(start, CSize(SbtnWidth, SbtnHeight));
// 	m_BtnVerticalLine.MoveWindow(rc);
// 
// 	btnDist = SbtnWidth + 1;
// 	rc.OffsetRect(btnDist, 0);
// 	m_BtnVerticalPlane.MoveWindow(rc);
// 
// 	rc.OffsetRect(btnDist, 0);
// 	m_BtnParallePlane.MoveWindow(rc);
}


void build3plane::Show3PlaneCtrl(int flag)
{
	m_BtnPlaneYZ.ShowWindow(flag);
	m_BtnPlaneXZ.ShowWindow(flag);
	m_BtnPlaneXY.ShowWindow(flag);
	m_BtnResetYZ.ShowWindow(flag);
	m_BtnResetXZ.ShowWindow(flag);
	m_BtnResetXY.ShowWindow(flag);
	m_BtnReverseYZ.ShowWindow(flag);
	m_BtnReverseXZ.ShowWindow(flag);
	m_BtnReverseXY.ShowWindow(flag);
}

void build3plane::Show321Ctrl(int flag)
{
	m_Btn321Plane.ShowWindow(flag);
	m_Btn321Line.ShowWindow(flag);
	m_Btn321Pos.ShowWindow(flag);
	m_Btn321PlaneReset.ShowWindow(flag);
	m_Btn321LineReset.ShowWindow(flag);
	m_Btn321PosReset.ShowWindow(flag);
	m_Btn321PlaneReverse.ShowWindow(flag);
	m_Btn321LineReverse.ShowWindow(flag);
}

void build3plane::ShowXyzCtrl(int flag)
{
	m_BtnPos.ShowWindow(flag);
	m_BtnAxisX.ShowWindow(flag);
	m_BtnAxisY.ShowWindow(flag);
	m_BtnAxisZ.ShowWindow(flag);
	m_BtnXyzPosReset.ShowWindow(flag);
	m_BtnAxisXReset.ShowWindow(flag);
	m_BtnAxisYReset.ShowWindow(flag);
	m_BtnAxisZReset.ShowWindow(flag);
	m_BtnAxisXReverse.ShowWindow(flag);
	m_BtnAxisYReverse.ShowWindow(flag);
	m_BtnAxisZReverse.ShowWindow(flag);
}

void build3plane::Enable3PlaneCtrl(BOOL flag)
{
	m_Btn3Plane.EnableWindow(flag);
	m_BtnPlaneYZ.EnableWindow(flag);
	m_BtnPlaneXZ.EnableWindow(flag);
	m_BtnPlaneXY.EnableWindow(flag);
	if(!flag)
	{
		m_BtnResetYZ.EnableWindow(flag);
		m_BtnResetXZ.EnableWindow(flag);
		m_BtnResetXY.EnableWindow(flag);
		m_BtnReverseYZ.EnableWindow(flag);
		m_BtnReverseXZ.EnableWindow(flag);
		m_BtnReverseXY.EnableWindow(flag);
	}
}

void build3plane::Enable321Ctrl(BOOL flag)
{
	m_Btn321.EnableWindow(flag);
	m_Btn321Plane.EnableWindow(flag);
	m_Btn321Line.EnableWindow(flag);
	m_Btn321Pos.EnableWindow(flag);
	if (!flag)
	{
		m_Btn321PlaneReset.EnableWindow(flag);
		m_Btn321LineReset.EnableWindow(flag);
		m_Btn321PosReset.EnableWindow(flag);
		m_Btn321PlaneReverse.EnableWindow(flag);
		m_Btn321LineReverse.EnableWindow(flag);
	}
}

void build3plane::EnableXyzCtrl(BOOL flag)
{
	m_BtnXyz.EnableWindow(flag);
	m_BtnAxisX.EnableWindow(flag);
	m_BtnAxisY.EnableWindow(flag);
	m_BtnAxisZ.EnableWindow(flag);
	if (!flag)
	{
		m_BtnXyzPosReset.EnableWindow(flag);
		m_BtnAxisXReset.EnableWindow(flag);
		m_BtnAxisYReset.EnableWindow(flag);
		m_BtnAxisZReset.EnableWindow(flag);
		m_BtnAxisXReverse.EnableWindow(flag);
		m_BtnAxisYReverse.EnableWindow(flag);
		m_BtnAxisZReverse.EnableWindow(flag);
	}
}
