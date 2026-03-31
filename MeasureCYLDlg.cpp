// MeasureCYLDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "MeasureCYLDlg.h"
#include "resource.h"
// MeasureCYLDlg 对话框

IMPLEMENT_DYNAMIC(MeasureCYLDlg, CDialogEx)

MeasureCYLDlg::MeasureCYLDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_MEASURECYL, pParent)
{

}

MeasureCYLDlg::~MeasureCYLDlg()
{
}

void MeasureCYLDlg::LoadFeatureElements() {
	// 清空现有选项
	m_comboStart.ResetContent();

	// 获取特征视图中的所有元素
	SelectedFeature* pFeatureView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	if (!pFeatureView) return;

	// 从SelectedFeature的列表控件中读取所有特征名称
	for (int i = 0; i < pFeatureView->m_List.GetItemCount(); ++i) {
		CString featureName = pFeatureView->m_List.GetItemText(i, 0);
		m_comboStart.AddString(featureName);
	}

	// 自动选中当前编辑的元素（m_editName中的值）
	CString currentName;
	m_editName.GetWindowText(currentName);
	int idx = m_comboStart.FindStringExact(-1, currentName);
	if (idx != CB_ERR) {
		m_comboStart.SetCurSel(idx);
	}
}
void MeasureCYLDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	m_editAngle, m_editPointCount, m_editPathCount;
	DDX_Text(pDX, IDC_EDIT_POINTCOUNT, pointCount);
	DDX_Text(pDX, IDC_EDIT_STARTDEPTH, startDepth); DDX_Text(pDX, IDC_EDIT_ENDDEPTH, endDepth);
	DDX_Text(pDX, IDC_EDIT_ANGLE, angle); DDX_Text(pDX, IDC_EDIT_POINTCOUNT, pointCount); DDX_Text(pDX, IDC_EDIT_PATHCOUNT, pathCount);
}


BEGIN_MESSAGE_MAP(MeasureCYLDlg, CDialogEx)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)
	ON_BN_CLICKED(IDB_MEASURE, OnBnMeasure)
	ON_BN_CLICKED(IDB_PREVIEW1, OnBnPreview1)
	ON_BN_CLICKED(IDB_MEASURE1, OnBnMeasure1)
	ON_BN_CLICKED(IDCANCEL, &MeasureCYLDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// MeasureCYLDlg 消息处理程序


int MeasureCYLDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	m_objName.Create("名称", WS_CHILD | WS_VISIBLE, CRect(20, 10, 60, 30), this);
	m_editName.Create(WS_CHILD | WS_VISIBLE, CRect(65, 10, 105, 30), this, IDC_EDIT_OBJNAME);
	m_editName.EnableWindow(FALSE);

	m_start.Create("起始点", WS_CHILD | WS_VISIBLE, CRect(20, 40, 80, 60), this);
	m_comboStart.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(90, 40, 150, 60), this, IDC_COMBO_START);
	m_comboStart.AddString("+X"); m_comboStart.AddString("-X"); m_comboStart.AddString("+Y"); m_comboStart.AddString("-Y");
	m_comboStart.SetCurSel(0);

	m_comboDirection.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(20, 70, 80, 90), this, IDC_COMBO_DIRECTION);
	m_comboDirection.AddString("逆时针"); m_comboDirection.AddString("顺时针"); m_comboDirection.SetCurSel(0);
	m_length.Create("总长度", WS_CHILD | WS_VISIBLE, CRect(120, 70, 200, 90), this);
	m_editLength.Create(WS_CHILD | WS_VISIBLE, CRect(210, 70, 310, 90), this, IDC_EDIT_LENGTH); m_editLength.EnableWindow(FALSE);

	m_startDepth.Create("深度", WS_CHILD | WS_VISIBLE, CRect(120, 100, 200, 120), this);
	m_editStartDepth.Create(WS_CHILD | WS_VISIBLE, CRect(210, 100, 310, 120), this, IDC_EDIT_STARTDEPTH);
	m_comboEndPos.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(120, 130, 200, 150), this, IDC_COMBO_ENDPOS);
	m_editEndDepth.Create(WS_CHILD | WS_VISIBLE, CRect(210, 130, 310, 150), this, IDC_EDIT_ENDDEPTH);
	m_comboEndPos.AddString("结束距离"); m_comboEndPos.SetCurSel(0);
	startDepth = "0.0"; endDepth = "0.0";

	m_angle.Create("角度", WS_CHILD | WS_VISIBLE, CRect(120, 160, 200, 180), this);
	m_editAngle.Create(WS_CHILD | WS_VISIBLE, CRect(210, 160, 310, 180), this, IDC_EDIT_ANGLE);
	angle = "360.00";
	m_pointCount.Create("每路径点数", WS_CHILD | WS_VISIBLE, CRect(120, 190, 200, 210), this);
	m_editPointCount.Create(WS_CHILD | WS_VISIBLE, CRect(210, 190, 310, 210), this, IDC_EDIT_POINTCOUNT);
	m_pathCount.Create("路径数", WS_CHILD | WS_VISIBLE, CRect(120, 220, 200, 240), this);
	m_editPathCount.Create(WS_CHILD | WS_VISIBLE, CRect(210, 220, 310, 240), this, IDC_EDIT_PATHCOUNT);

	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(270, 250, 350, 275), this, IDB_PREVIEW);
	m_BtnMeasure.Create("测量", WS_CHILD | WS_VISIBLE, CRect(370, 250, 450, 275), this, IDB_MEASURE);
	m_BtnPreviewq.Create("定义属性", WS_CHILD | WS_VISIBLE, CRect(170, 250, 250, 275), this, IDB_PREVIEW1);
	m_BtnMeasureq.Create("测量策略", WS_CHILD | WS_VISIBLE, CRect(70, 250, 150, 275), this, IDB_MEASURE1);
	m_font.CreatePointFont(100, "宋体", NULL);
	m_objName.SetFont(&m_font); m_start.SetFont(&m_font);  m_startDepth.SetFont(&m_font); m_length.SetFont(&m_font); m_angle.SetFont(&m_font); m_pointCount.SetFont(&m_font); m_pathCount.SetFont(&m_font);
	m_comboStart.SetFont(&m_font); m_comboDirection.SetFont(&m_font); m_comboEndPos.SetFont(&m_font);
	m_editName.SetFont(&m_font); m_editStartDepth.SetFont(&m_font); m_editEndDepth.SetFont(&m_font); m_editAngle.SetFont(&m_font); m_editLength.SetFont(&m_font); m_editPointCount.SetFont(&m_font); m_editPathCount.SetFont(&m_font);
	m_BtnPreview.SetFont(&m_font); m_BtnMeasure.SetFont(&m_font); m_BtnPreviewq.SetFont(&m_font); m_BtnMeasureq.SetFont(&m_font);
	m_BtnMeasure.EnableWindow(FALSE);
	UpdateData(false);
	SetWindowPos(&wndTop, 110, 108, 480, 325, SWP_HIDEWINDOW);
	
return 0;
}

void MeasureCYLDlg::OnBnPreview()
{
	UpdateData();
	if (pathCount.IsEmpty() || pointCount.IsEmpty())
		return;
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str;
	m_editName.GetWindowTextA(str);
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	int index = pView->map[str.GetBuffer()];
	BOOL isClockWise = FALSE;
	if (m_comboDirection.GetCurSel() == 1)
		isClockWise = TRUE;
	occview->MeasureCYL(index, isClockWise, _tstof(startDepth), _tstof(endDepth), _tstof(angle), _tstof(pointCount), _tstof(pathCount));
	m_BtnMeasure.EnableWindow(TRUE);
}

void MeasureCYLDlg::OnBnMeasure()
{
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occview->AddSamplingPoints();
	m_BtnMeasure.EnableWindow(FALSE);
}

void MeasureCYLDlg::OnBnClickedCancel()
{
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occview->RemoveSamplingShape();
	m_BtnMeasure.EnableWindow(FALSE);
	CDialogEx::OnCancel();
}

void MeasureCYLDlg::SetSelectItem(CString str)
{
	m_editName.SetWindowTextA(str);
}
void MeasureCYLDlg::OnBnPreview1() // 定义属性按钮处理函数
{
	// 隐藏当前对话框的所有控件
	m_objName.ShowWindow(SW_HIDE);
	m_editName.ShowWindow(SW_HIDE);
	m_start.ShowWindow(SW_HIDE);
	m_comboStart.ShowWindow(SW_HIDE);
	m_comboDirection.ShowWindow(SW_HIDE);
	m_length.ShowWindow(SW_HIDE);
	m_editLength.ShowWindow(SW_HIDE);
	m_startDepth.ShowWindow(SW_HIDE);
	m_editStartDepth.ShowWindow(SW_HIDE);
	m_comboEndPos.ShowWindow(SW_HIDE);
	m_editEndDepth.ShowWindow(SW_HIDE);
	m_angle.ShowWindow(SW_HIDE);
	m_editAngle.ShowWindow(SW_HIDE);
	m_pointCount.ShowWindow(SW_HIDE);
	m_editPointCount.ShowWindow(SW_HIDE);
	m_pathCount.ShowWindow(SW_HIDE);
	m_editPathCount.ShowWindow(SW_HIDE);
	m_BtnPreview.ShowWindow(SW_HIDE);
	m_BtnMeasure.ShowWindow(SW_HIDE);
	m_BtnPreviewq.ShowWindow(SW_HIDE);
	m_BtnMeasureq.ShowWindow(SW_HIDE);

	// 保留底部的按钮区域
	m_BtnPreview.ShowWindow(SW_SHOW);
	m_BtnMeasure.ShowWindow(SW_SHOW);
	m_BtnPreviewq.ShowWindow(SW_SHOW);
	m_BtnMeasureq.ShowWindow(SW_SHOW);

	// 获取当前选中元素的坐标信息
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str;
	m_editName.GetWindowTextA(str);
	if (str.IsEmpty()) return;

	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	if (pView->map.find(str.GetBuffer()) == pView->map.end()) return;
	int index = pView->map[str.GetBuffer()];

	// 假设COccView有获取选中元素坐标和面积的方法
	gp_Pnt elementPos = occview->GetSelectedElementPosition(index); // 需要在COccView中实现该方法
	double elementArea = occview->GetSelectedElementArea(index);      // 新增：获取选中元素面积的方法

	// 创建坐标显示控件
	CRect rect(20, 50, 440, 220); // 调整位置以适应界面，增加高度为220

	// 创建标题
	m_coordinateTitle.Create("元素坐标:", WS_CHILD | WS_VISIBLE | SS_CENTER, CRect(20, 30, 440, 50), this, IDC_COORD_TITLE);
	m_coordinateTitle.SetFont(&m_font);
	//m_coordinateTitle.SetTextColor(RGB(0, 0, 0));
	//m_coordinateTitle.SetBkColor(RGB(240, 240, 240));

	// 创建X坐标显示
	m_xLabel.Create("X:", WS_CHILD | WS_VISIBLE | SS_RIGHT, CRect(80, 70, 120, 90), this, IDC_X_LABEL);
	m_xLabel.SetFont(&m_font);
	m_xValue.Create(WS_CHILD | WS_VISIBLE | SS_LEFT | WS_BORDER, CRect(130, 70, 230, 90), this, IDC_X_VALUE);
	m_xValue.SetFont(&m_font);
	CString xStr;
	xStr.Format(_T("%.3f"), elementPos.X());
	m_xValue.SetWindowText(xStr);

	// 创建Y坐标显示
	m_yLabel.Create("Y:", WS_CHILD | WS_VISIBLE | SS_RIGHT, CRect(80, 110, 120, 130), this, IDC_Y_LABEL);
	m_yLabel.SetFont(&m_font);
	m_yValue.Create(WS_CHILD | WS_VISIBLE | SS_LEFT | WS_BORDER, CRect(130, 110, 230, 130), this, IDC_Y_VALUE);
	m_yValue.SetFont(&m_font);
	CString yStr;
	yStr.Format(_T("%.3f"), elementPos.Y());
	m_yValue.SetWindowText(yStr);

	// 创建Z坐标显示
	m_zLabel.Create("Z:", WS_CHILD | WS_VISIBLE | SS_RIGHT, CRect(80, 150, 120, 170), this, IDC_Z_LABEL);
	m_zLabel.SetFont(&m_font);
	m_zValue.Create(WS_CHILD | WS_VISIBLE | SS_LEFT | WS_BORDER, CRect(130, 150, 230, 170), this, IDC_Z_VALUE);
	m_zValue.SetFont(&m_font);
	CString zStr;
	zStr.Format(_T("%.3f"), elementPos.Z());
	m_zValue.SetWindowText(zStr);

	// 创建面积显示控件 - 使用成员变量
	m_areaLabel.Create("面积:", WS_CHILD | WS_VISIBLE | SS_RIGHT,
		CRect(80, 190, 120, 210), this, IDC_AREA_LABEL);
	m_areaLabel.SetFont(&m_font);

	m_areaValue.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_READONLY,
		CRect(130, 190, 230, 210), this, IDC_AREA_VALUE);
	m_areaValue.SetFont(&m_font);

	CString areaStr;
	areaStr
		.Format(_T("%.6f mm²"), elementArea);  // 在这里添加单位
	m_areaValue.SetWindowText(areaStr);

	// 创建空白视图，调整大小以适应剩余空间
	m_blankView.Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(260, 50, 440, 220), this, IDC_BLANK_VIEW);
	// 启用返回按钮
	m_BtnMeasureq.EnableWindow(TRUE);
}

void MeasureCYLDlg::OnBnMeasure1() // 测量策略按钮处理函数
{
	// 移除空白视图和坐标显示控件
	if (m_blankView.GetSafeHwnd())
		m_blankView.DestroyWindow();

	m_coordinateTitle.DestroyWindow();
	m_xLabel.DestroyWindow();
	m_xValue.DestroyWindow();
	m_yLabel.DestroyWindow();
	m_yValue.DestroyWindow();
	m_zLabel.DestroyWindow();
	m_zValue.DestroyWindow();
	m_areaLabel.DestroyWindow();

	// 新增：销毁面积值显示控件
	if (m_areaValue.GetSafeHwnd())
		m_areaValue.DestroyWindow();

	// 显示原来的对话框控件
	m_objName.ShowWindow(SW_SHOW);
	m_editName.ShowWindow(SW_SHOW);
	m_start.ShowWindow(SW_SHOW);
	m_comboStart.ShowWindow(SW_SHOW);
	m_comboDirection.ShowWindow(SW_SHOW);
	m_length.ShowWindow(SW_SHOW);
	m_editLength.ShowWindow(SW_SHOW);
	m_startDepth.ShowWindow(SW_SHOW);
	m_editStartDepth.ShowWindow(SW_SHOW);
	m_comboEndPos.ShowWindow(SW_SHOW);
	m_editEndDepth.ShowWindow(SW_SHOW);
	m_angle.ShowWindow(SW_SHOW);
	m_editAngle.ShowWindow(SW_SHOW);
	m_pointCount.ShowWindow(SW_SHOW);
	m_editPointCount.ShowWindow(SW_SHOW);
	m_pathCount.ShowWindow(SW_SHOW);
	m_editPathCount.ShowWindow(SW_SHOW);
	m_BtnPreview.ShowWindow(SW_SHOW);
	m_BtnMeasure.ShowWindow(SW_SHOW);
	m_BtnPreviewq.ShowWindow(SW_SHOW);

	// 禁用返回按钮
	m_BtnMeasureq.EnableWindow(FALSE);
}