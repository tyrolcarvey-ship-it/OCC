//#include "pch.h"
#include "stdafx.h"
#include "feature.h"
#include "resource.h" 



IMPLEMENT_DYNCREATE(feature, CView)

BEGIN_MESSAGE_MAP(feature, CView)
	ON_WM_CREATE()

	ON_BN_CLICKED(IDB_PLANE, OnButtonplane)
	ON_BN_CLICKED(IDB_CURVE, OnButtonCurve)
	ON_BN_CLICKED(IDB_VERTEX, OnButtonVertex)
	ON_BN_CLICKED(IDB_COORDINATE321, OnButtonCoordinate321)
	ON_BN_CLICKED(IDB_COORDINATEXYZ, OnButtonCoordinateXYZ)
	ON_BN_CLICKED(IDB_COORDINATE3PLANE, OnButtonCoordinate3Plane)
	ON_BN_CLICKED(IDB_ADDCOORD, OnButtonAddCoord)
	ON_BN_CLICKED(IDB_BUILDPLANE, OnButtonBuildPlane)
	ON_BN_CLICKED(IDB_BUILDLINE,  OnButtonBuildLine)
	ON_BN_CLICKED(IDB_BUILDPOINT,OnButtonBuildPoint)

END_MESSAGE_MAP()


void feature::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
	/*CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	if(pView->m_addcoord||pView->m_Benchmark)
		EnableBenchmarkCtrl(FALSE);
	else
		EnableBenchmarkCtrl(TRUE);*/
}

//控件初始化
int feature::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	BtnCreate();
	m_addcoordDlg.Create(IDD_DIALOG4); m_coordinateDlg.Create(IDD_DIALOG2); m_coordinateXYZDlg.Create(IDD_DIALOG3); m_coordinate3PlaneDlg.Create(IDD_DIALOG_3PLANE);
	m_buildVertexDlg.Create(IDD_DIALOG_BUILDVERTEX); m_buildLineDlg.Create(IDD_DIALOG_BUILDLINE); m_buildPlaneDlg.Create(IDD_DIALOG_BUILDPLANE);
	ReSize();

	return 0;
}
//控件灰化及恢复
void feature::EnableLineCtrl(BOOL flag)
{
	m_BtnCurve.EnableWindow(flag);
}

void feature::EnableBenchmarkCtrl(BOOL flag)
{
	m_BtnPlane.EnableWindow(flag);
	m_BtnCurve.EnableWindow(flag);
}

//保证打开该窗口之前所有同类窗口全部关闭
BOOL feature::IsHideAllDialog()
{
	if (m_coordinate3PlaneDlg.IsWindowVisible()|| m_coordinateDlg.IsWindowVisible()|| m_coordinateXYZDlg.IsWindowVisible() ||
		m_buildVertexDlg.IsWindowVisible() || m_buildLineDlg.IsWindowVisible() || m_buildPlaneDlg.IsWindowVisible())
	{
		MessageBoxA("请先关闭其它窗口！");
		return FALSE;
	}
	return TRUE;
}

//删除所选中的面特征，并更新屏幕显示
void feature::DeletePlane(CString str)
{
	for (int i = 0; i < m_coordinateDlg.m_comboxPlane.GetCount(); i++)
	{
		CString strr;
		m_coordinateDlg.m_comboxPlane.GetLBText(i, strr);
		if (str == strr)
		{
			m_coordinateDlg.m_comboxPlane.DeleteString(i); m_coordinateDlg.m_comboxPlane.SetCurSel(0);

			m_buildPlaneDlg.m_comboxPlane1.DeleteString(i); m_buildPlaneDlg.m_comboxPlane1.SetCurSel(0);
			m_buildPlaneDlg.m_comboxPlane2.DeleteString(i); m_buildPlaneDlg.m_comboxPlane2.SetCurSel(0);
			m_buildLineDlg.m_comboxElement1.DeleteString(i); m_buildLineDlg.m_comboxElement1.SetCurSel(0);
			m_buildLineDlg.m_comboxElement2.DeleteString(i); m_buildLineDlg.m_comboxElement2.SetCurSel(0);

			m_coordinate3PlaneDlg.m_comboxNormal1.DeleteString(i);m_coordinate3PlaneDlg.m_comboxNormal1.SetCurSel(0);
			m_coordinate3PlaneDlg.m_comboxNormal2.DeleteString(i);m_coordinate3PlaneDlg.m_comboxNormal2.SetCurSel(0);
			m_coordinate3PlaneDlg.m_comboxNormal3.DeleteString(i);m_coordinate3PlaneDlg.m_comboxNormal3.SetCurSel(0);
			break;
		}
	}
}
//删除所选中的线特征，并更新屏幕显示
void feature::DeleteLine(CString str)
{
	for (int i = 0; i < m_coordinateDlg.m_comboxLine.GetCount(); i++)
	{
		CString strr;
		m_coordinateDlg.m_comboxLine.GetLBText(i, strr);
		if (str == strr)
		{
			m_coordinateDlg.m_comboxLine.DeleteString(i); m_coordinateDlg.m_comboxLine.SetCurSel(0);
			m_coordinateXYZDlg.m_comboxAxis1.DeleteString(i); m_coordinateXYZDlg.m_comboxAxis1.SetCurSel(0);
			m_coordinateXYZDlg.m_comboxAxis2.DeleteString(i); m_coordinateXYZDlg.m_comboxAxis2.SetCurSel(0);
															 
			m_buildVertexDlg.m_comboxElement1.DeleteString(i);m_buildVertexDlg.m_comboxElement1.SetCurSel(0);
			m_buildVertexDlg.m_comboxElement2.DeleteString(i);m_buildVertexDlg.m_comboxElement2.SetCurSel(0);
									
			//m_buildPlaneDlg.m_comboxElement1.DeleteString(i);
			m_buildPlaneDlg.m_comboxLine.DeleteString(i); m_buildPlaneDlg.m_comboxLine.SetCurSel(0);
			break;
		}
	}
}
//删除所选中的点特征，并更新屏幕显示
void feature::DeleteVertex(CString str)
{
	for (int i = 0; i < m_coordinateXYZDlg.m_comboxVertex.GetCount(); i++)
	{
		CString strr;
		m_coordinateXYZDlg.m_comboxVertex.GetLBText(i, strr);
		if (str == strr)
		{
			m_coordinateXYZDlg.m_comboxVertex.DeleteString(i); m_coordinateXYZDlg.m_comboxVertex.SetCurSel(0);
			m_coordinateDlg.m_comboxVertex.DeleteString(i); m_coordinateDlg.m_comboxVertex.SetCurSel(0);

			m_buildPlaneDlg.m_comboxPoint.DeleteString(i); m_buildPlaneDlg.m_comboxPoint.SetCurSel(0);
			break;
		}
	}
}
//添加构造好的面特征，并更新屏幕显示
void feature::AddPlane(int index)
{
	CString str; str.Format("PLN%d", index);
	m_coordinateDlg.m_comboxPlane.AddString(str);

	m_buildLineDlg.m_comboxElement1.AddString(str);
	m_buildLineDlg.m_comboxElement2.AddString(str);

	m_buildPlaneDlg.m_comboxPlane1.AddString(str);
	m_buildPlaneDlg.m_comboxPlane2.AddString(str);

	m_coordinate3PlaneDlg.m_comboxNormal1.AddString(str);
	m_coordinate3PlaneDlg.m_comboxNormal2.AddString(str);
	m_coordinate3PlaneDlg.m_comboxNormal3.AddString(str);
}
//添加构造好的线特征，并更新屏幕显示
void feature::AddLine(int index)
{
	CString str; str.Format("LN%d", index);
	m_coordinateDlg.m_comboxLine.AddString(str);
	m_coordinateXYZDlg.m_comboxAxis1.AddString(str);
	m_coordinateXYZDlg.m_comboxAxis2.AddString(str);

	m_buildVertexDlg.m_comboxElement1.AddString(str);
	m_buildVertexDlg.m_comboxElement2.AddString(str);

	//m_buildPlaneDlg.m_comboxElement1.AddString(str);
	m_buildPlaneDlg.m_comboxLine.AddString(str);
}
//添加构造好的点特征，并更新屏幕显示
void feature::AddVertex(int index)
{
	CString str; str.Format("PT%d", index);
	m_coordinateDlg.m_comboxVertex.AddString(str);
	m_coordinateXYZDlg.m_comboxVertex.AddString(str);

	m_buildPlaneDlg.m_comboxPoint.AddString(str);
}
//所有相关窗口数据全部清空
void feature::ClearDialog()
{
	m_coordinate3PlaneDlg.ClearAllItems();
	m_coordinateDlg.ClearAllItems();
	m_coordinateXYZDlg.ClearAllItem();
	m_buildLineDlg.ClearAllItems();
	m_buildPlaneDlg.ClearAllItems();
	m_buildVertexDlg.ClearAllItems();
}

void feature::EnableRectangleCtrl(BOOL flag)
{
	m_BtnPlane.EnableWindow(flag);
}
//弹出构造面元素窗口
void feature::OnButtonBuildPlane()
{
	if (!IsHideAllDialog())
		return;
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	switch (((CMainFrame*)AfxGetMainWnd())->GetActiveView())
	{
	case OccView:
		//occview->ActiveSelect.SetActiveElementType(ElementBuildType::PLANE);
		if (!occview->isEmpty())
		{
			m_buildPlaneDlg.ShowWindow(SW_SHOW);
			occview->ActivateFeature(FeatureBaseType::NONE);
		}
		break;
	case StlView:
		break;
	}
}
//弹出构造线元素窗口
void feature::OnButtonBuildLine()
{
	if (!IsHideAllDialog())
		return;
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	switch (((CMainFrame*)AfxGetMainWnd())->GetActiveView())
	{
	case OccView:
		//occview->ActiveSelect.SetActiveElementType(ElementBuildType::LINE);
		if (!occview->isEmpty())
		{
			m_buildLineDlg.ShowWindow(SW_SHOW);
			m_buildLineDlg.Reset();
			occview->ActivateFeature(FeatureBaseType::NONE);
		}
		break;
	case StlView:
		break;
	}
}
//弹出构造点元素窗口
void feature::OnButtonBuildPoint()
{
	if (!IsHideAllDialog())
		return;
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	switch (((CMainFrame*)AfxGetMainWnd())->GetActiveView())
	{
	case OccView:
		//occview->ActiveSelect.SetActiveElementType(ElementBuildType::POINT);
		if (!occview->isEmpty())
		{
			m_buildVertexDlg.ShowWindow(SW_SHOW);
			m_buildVertexDlg.Reset();
			occview->ActivateFeature(FeatureBaseType::NONE);
		}
		break;
	case StlView:
		break;
	}
}
//切换鼠标选择特征的类型为面特征
void feature::OnButtonplane()
{
    CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();

    /* ------- 1. 当前到底是哪个视图在干活 ------- */
    ActiveView curView = pFrm->GetActiveView();

    /* ------- 2. 检查有没有文件 ------- */
    BOOL bOK = FALSE;
    if (curView == ActiveView::OccView)
    {
        COccView* pOcc = pFrm->m_OccView;
        bOK = !pOcc->isEmpty();          // OCC 专用判断
    }
    else if (curView == ActiveView::StlView)
    {
        CStl3DLasetDoc* pDoc = (CStl3DLasetDoc*)pFrm->GetActiveDocument();
        bOK = pDoc && pDoc->m_Part.GetEntitySize() > 0; // STL/PCD 判断
    }

    if (!bOK)
    {
        AfxMessageBox(_T("请先加载模型文件！"));
        return;
    }

    /* ------- 3. 原来的切换逻辑保持不变 ------- */
    switch (curView)
    {
    case ActiveView::OccView:
        pFrm->m_OccView->ActivateFeature(FeatureBaseType::FACE);
        break;
    case ActiveView::StlView:
    {
        CStl3DLasetView* pStl = (CStl3DLasetView*)pFrm->m_wndSplitterWnd1.GetPane(0, 1);
        pStl->ActiveSelect.SwitchSelectFuc(SelectState::plane);
        pStl->ActiveSelect.worldpoints.clear();
        pStl->add_coord.ClearAllData();
    }
    break;
    }
}

//切换鼠标选择特征的类型为线特征
void feature::OnButtonCurve()
{
    CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
    /* ------- 1. 当前视图 ------- */
    ActiveView curView = pFrm->GetActiveView();

    /* ------- 2. 有没有模型 ------- */
    BOOL bOK = FALSE;
    if (curView == ActiveView::OccView)
    {
        bOK = !pFrm->m_OccView->isEmpty();   // OCC
    }
    else if (curView == ActiveView::StlView)
    {
        CStl3DLasetDoc* pDoc = (CStl3DLasetDoc*)pFrm->GetActiveDocument();
        bOK = pDoc && pDoc->m_Part.GetEntitySize() > 0; // STL/PCD
    }

    if (!bOK)        // 空模型
    {
        AfxMessageBox(_T("请先加载模型文件！"));
        return;
    }

    /* ------- 3. 原逻辑不变 ------- */
    switch (curView)
    {
    case OccView:
        pFrm->m_OccView->ActivateFeature(FeatureBaseType::EDGE);
        break;
    case StlView:
        // 如果以后 STL 也要选边，在这里补代码
        break;
    }
}
//切换鼠标选择特征的类型为点特征
void feature::OnButtonVertex()
{
    CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();

    /* ------- 1. 当前视图 ------- */
    ActiveView curView = pFrm->GetActiveView();

    /* ------- 2. 有没有模型 ------- */
    BOOL bOK = FALSE;
    if (curView == ActiveView::OccView)
    {
        bOK = !pFrm->m_OccView->isEmpty();   // OCC
    }
    else if (curView == ActiveView::StlView)
    {
        CStl3DLasetDoc* pDoc = (CStl3DLasetDoc*)pFrm->GetActiveDocument();
        bOK = pDoc && pDoc->m_Part.GetEntitySize() > 0; // STL/PCD
    }

    if (!bOK)        // 空模型
    {
        AfxMessageBox(_T("请先加载模型文件！"));
        return;
    }

    /* ------- 3. 切换选择模式 ------- */
    switch (curView)
    {
    case OccView:
        pFrm->m_OccView->ActivateFeature(FeatureBaseType::VERTEX);   // ← 修正这里
        break;
    case StlView:
        // 如果以后 STL 也要选点，在这里补代码
        break;
    }
}
//弹出321建立坐标系窗口
void feature::OnButtonCoordinate321()
{
	if (!IsHideAllDialog())
		return;
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if(!occview->isEmpty())
	{
		m_coordinateDlg.ShowWindow(SW_SHOW);
		occview->ActivateFeature(FeatureBaseType::NONE);
	}
}																  
//弹出xyz建立坐标系窗口															  
void feature::OnButtonCoordinateXYZ()							  
{																  
	if (!IsHideAllDialog())										  
		return;													  					  
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (!occview->isEmpty())
	{
		m_coordinateXYZDlg.ShowWindow(SW_SHOW);
		occview->ActivateFeature(FeatureBaseType::NONE);
	}
}																  
//弹出三面法建立坐标系窗口															  
void feature::OnButtonCoordinate3Plane()						  
{																  
	if (!IsHideAllDialog())										  
		return;													  					  
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (!occview->isEmpty())
	{
		m_coordinate3PlaneDlg.ShowWindow(SW_SHOW);
		occview->ActivateFeature(FeatureBaseType::NONE);
	}
}

void feature::OnButtonAddCoord()
{
}

void feature::CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon)
{
	btn.Create(ctrlid, CPoint(0, 0), this);
	btn.SetToolTip(tooltip);
	//btn.SetWindowText(text);
	btn.SetIcon(icon);
}

void feature::BtnCreate()
{
	CreateBtn(m_BtnPlane, IDB_PLANE, _T("选取面型元素"), _T("面型元素"), _T("曲面.png"));
	CreateBtn(m_BtnCurve, IDB_CURVE, _T("选取线型元素"), _T("线型元素"), _T("曲线.png"));
	//CreateBtn(m_BtnCircleSurface, IDC_BTN_CIRCLE_SURFACE, _T("圆    面"), _T("圆面"), _T("circle3.png"));
	CreateBtn(m_BtnVertex, IDB_VERTEX, _T("选取点元素"), _T("点元素"), _T("点.png"));
	CreateBtn(m_BtnCoordinate321, IDB_COORDINATE321, _T("3-2-1建立基准"), _T("3-2-1基准"), _T("3-2-1.png"));
	CreateBtn(m_BtnCoordinateXYZ, IDB_COORDINATEXYZ, _T("XYZ建立基准"), _T("XYZ基准"), _T("XYZ.png")); 
	CreateBtn(m_BtnCoordinate3Plane, IDB_COORDINATE3PLANE, _T("三面建立基准"), _T("三面基准"), _T("三面.png"));
	//CreateBtn(m_BtnAddCoord, IDB_ADDCOORD, _T("增加坐标系"), _T("增加坐标系"), _T(" "));

	CreateBtn(m_BtnBuildPlane, IDB_BUILDPLANE, _T("构造平面"), _T("构造平面"), _T("平面.png"));
	CreateBtn(m_BtnBuildLine,  IDB_BUILDLINE, _T("构造直线"), _T("构造直线"), _T("线.png"));
	CreateBtn(m_BtnBuildVertex, IDB_BUILDPOINT, _T("构造点"), _T("构造点"), _T("选点.png"));

}

void feature::ReSize()
{
	if (!m_BtnBuildVertex.GetSafeHwnd())
	{
		return;
	}

	float amplify = 0.25;
	//ICON图标和文字同时缩小.
	m_BtnPlane.SetAmplify(amplify);
	m_BtnCurve.SetAmplify(amplify);
	m_BtnVertex.SetAmplify(amplify);
	//m_BtnCircleSurface.SetAmplify(amplify);
	m_BtnCoordinate321.SetAmplify(amplify);
	m_BtnCoordinateXYZ.SetAmplify(amplify);
	m_BtnCoordinate3Plane.SetAmplify(amplify);
	//m_BtnAddCoord.SetAmplify(amplify);

	m_BtnBuildPlane.SetAmplify(amplify);
	m_BtnBuildLine.SetAmplify(amplify);
	m_BtnBuildVertex.SetAmplify(amplify);

	CRect rcBtn;
	m_BtnPlane.GetWindowRect(rcBtn);
	int btnWidth = int(rcBtn.Width() * amplify);
	int btnHeight = int(rcBtn.Height() * amplify);
	CPoint start(0, 0);

	CRect rc;
	rc = CRect(start, CSize(btnWidth, btnHeight));
	m_BtnPlane.MoveWindow(rc);

	//int btnDist = 200;
	int btnDist = btnWidth + 1;

	rc.OffsetRect(btnDist, 0);
	m_BtnCurve.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnVertex.MoveWindow(rc);

	/*btnDist = 190;
	rc.OffsetRect(btnDist, 0);
	m_BtnCircleSurface.MoveWindow(rc);*/

	//btnDist = 200;
	rc.OffsetRect(btnDist, 0);
	m_BtnCoordinate321.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnCoordinateXYZ.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnCoordinate3Plane.MoveWindow(rc);

	/*rc.OffsetRect(btnDist, 0);
	m_BtnAddCoord.MoveWindow(rc);*/

	//btnDist = 200;
	rc.OffsetRect(btnDist, 0);
	m_BtnBuildPlane.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnBuildLine.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_BtnBuildVertex.MoveWindow(rc);

	//小按钮布局
	amplify /= 2;
	int SbtnWidth = int(rcBtn.Width() * amplify / 1.23);
	int SbtnHeight = int(rcBtn.Height() * amplify);
}
