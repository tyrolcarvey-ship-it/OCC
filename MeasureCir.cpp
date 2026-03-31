// MeasureCir.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "MeasureCir.h"


// MeasureCir 对话框

IMPLEMENT_DYNAMIC(MeasureCir, CDialogEx)

MeasureCir::MeasureCir(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_MEASURECIRCLE, pParent)
{
}

MeasureCir::~MeasureCir()
{
}

void MeasureCir::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_POINTCOUNT, pointCount);
	DDX_Text(pDX, IDC_EDIT_DEPTH, depth);
	DDX_Text(pDX, IDC_EDIT_ANGLE, angle);
}


BEGIN_MESSAGE_MAP(MeasureCir, CDialogEx)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)
	ON_BN_CLICKED(IDB_MEASURE, OnBnMeasure)

	ON_BN_CLICKED(IDCANCEL, &MeasureCir::OnBnClickedCancel)
END_MESSAGE_MAP()


// MeasureCir 消息处理程序


int MeasureCir::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	m_objName.Create("名称", WS_CHILD | WS_VISIBLE, CRect(20, 30, 60, 50), this);
	m_editName.Create(WS_CHILD | WS_VISIBLE, CRect(65, 30, 105, 50), this, IDC_EDIT_OBJNAME);
	m_editName.EnableWindow(FALSE);

	m_start.Create("起始点", WS_CHILD | WS_VISIBLE, CRect(20, 60, 80, 80), this);
	m_comboStart.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(90, 60, 150, 80), this, IDC_COMBO_START);
	m_comboStart.AddString("+X"); m_comboStart.AddString("-X"); m_comboStart.AddString("+Y"); m_comboStart.AddString("-Y");
	m_comboStart.SetCurSel(0);

	m_comboDirection.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(20, 90, 80, 110), this, IDC_COMBO_DIRECTION);
	m_comboDirection.AddString("逆时针"); m_comboDirection.AddString("顺时针"); m_comboDirection.SetCurSel(0);
	m_comboAngle.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(120, 90, 180, 110), this, IDC_COMBO_ANGLE);
	m_comboAngle.AddString("总角度"); m_comboAngle.SetCurSel(0);
	m_editAngle.Create(WS_CHILD | WS_VISIBLE, CRect(190, 90, 270, 110), this, IDC_EDIT_ANGLE);
	angle = "360.00";
	m_PointCount.Create("点数", WS_CHILD | WS_VISIBLE, CRect(120, 120, 180, 140), this);
	m_editCount.Create(WS_CHILD | WS_VISIBLE, CRect(190, 120, 270, 140), this, IDC_EDIT_POINTCOUNT);
	m_depth.Create("深度", WS_CHILD | WS_VISIBLE, CRect(120, 150, 180, 170), this);
	m_editDepth.Create(WS_CHILD | WS_VISIBLE, CRect(190, 150, 270, 170), this, IDC_EDIT_DEPTH);
	depth = "0";

	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(270, 250, 350, 275), this, IDB_PREVIEW);
	m_BtnMeasure.Create("测量", WS_CHILD | WS_VISIBLE, CRect(370, 250, 450, 275), this, IDB_MEASURE);

	m_font.CreatePointFont(100, "宋体", NULL);
	m_objName.SetFont(&m_font); m_start.SetFont(&m_font);  m_PointCount.SetFont(&m_font); m_depth.SetFont(&m_font);
	m_comboStart.SetFont(&m_font); m_comboDirection.SetFont(&m_font); m_comboAngle.SetFont(&m_font);
	m_editName.SetFont(&m_font); m_editCount.SetFont(&m_font); m_editDepth.SetFont(&m_font); m_editAngle.SetFont(&m_font);
	m_BtnPreview.SetFont(&m_font); m_BtnMeasure.SetFont(&m_font);
	m_BtnMeasure.EnableWindow(FALSE);
	UpdateData(false);
	SetWindowPos(&wndTop, 110, 108, 480, 325, SWP_HIDEWINDOW);
	return 0;
}
//按照选项预览测量采样情况
void MeasureCir::OnBnPreview()
{
	UpdateData();

	if (pointCount.IsEmpty() || angle.IsEmpty() || depth.IsEmpty())
		return;
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str;
	m_editName.GetWindowTextA(str);
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	int index = pView->map[str.GetBuffer()];
	BOOL isClockWise = FALSE;
	if (m_comboDirection.GetCurSel() == 1)
		isClockWise = TRUE;
	double startPos = 0;
	switch (m_comboStart.GetCurSel())
	{
	case 1:
		startPos = PI / 2;
		break;
	case 2:
		startPos = PI;
		break;
	case 3:
		startPos = 3 * PI / 2;
	default:
		break;
	}
	occView->MeasureCir(index, startPos, _tstof(pointCount), isClockWise, _tstof(depth));
	m_BtnMeasure.EnableWindow(TRUE);
}

void MeasureCir::OnBnMeasure()
{
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occView->AddSamplingPoints();
	m_BtnMeasure.EnableWindow(FALSE);
}

void MeasureCir::OnBnClickedCancel()
{
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occView->RemoveSamplingShape();
	m_BtnMeasure.EnableWindow(FALSE);
	CDialogEx::OnCancel();
}
//显示选中的特征元素名字
void MeasureCir::SetSelectItem(CString str)
{
	//CString str; str.Format("CIR%d", index + 1);
	m_editName.SetWindowTextA(str);
}
