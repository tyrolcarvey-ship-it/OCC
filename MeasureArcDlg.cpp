// MeasureArcDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "MeasureArcDlg.h"


// MeasureArcDlg 对话框

IMPLEMENT_DYNAMIC(MeasureArcDlg, CDialogEx)

MeasureArcDlg::MeasureArcDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_MEASUREARC, pParent)
{

}

MeasureArcDlg::~MeasureArcDlg()
{
}

void MeasureArcDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_POINTCOUNT, pointCount);
	DDX_Text(pDX, IDC_EDIT_DEPTH, depth);
	DDX_Text(pDX, IDC_EDIT_START, uStart);
	DDX_Text(pDX, IDC_EDIT_END, uEnd);
}


BEGIN_MESSAGE_MAP(MeasureArcDlg, CDialogEx)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)
	ON_BN_CLICKED(IDB_MEASURE, OnBnMeasure)

	ON_BN_CLICKED(IDCANCEL, &MeasureArcDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// MeasureArcDlg 消息处理程序


int MeasureArcDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	m_objName.Create("名称", WS_CHILD | WS_VISIBLE, CRect(20, 30, 60, 50), this);
	m_editName.Create(WS_CHILD | WS_VISIBLE, CRect(65, 30, 105, 50), this, IDC_EDIT_OBJNAME);
	m_editName.EnableWindow(FALSE);

	m_comboDirection.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(20, 70, 80, 90), this, IDC_COMBO_DIRECTION);
	m_comboDirection.AddString("逆时针"); m_comboDirection.AddString("顺时针"); m_comboDirection.SetCurSel(0);

	m_start.Create("开始距离", WS_CHILD | WS_VISIBLE, CRect(240, 70, 300, 90), this);
	m_editStart.Create(WS_CHILD | WS_VISIBLE, CRect(310, 70, 370, 90), this, IDC_EDIT_START);
	uStart = "0.0";

	m_end.Create("结束距离", WS_CHILD | WS_VISIBLE, CRect(240, 100, 300, 120), this);
	m_editEnd.Create(WS_CHILD | WS_VISIBLE, CRect(310, 100, 370, 120), this, IDC_EDIT_END);
	uEnd = "0.0";

	m_PointCount.Create("点数", WS_CHILD | WS_VISIBLE, CRect(240, 130, 300, 150), this);
	m_editCount.Create(WS_CHILD | WS_VISIBLE, CRect(310, 130, 370, 150), this, IDC_EDIT_POINTCOUNT);

	m_depth.Create("深度", WS_CHILD | WS_VISIBLE, CRect(240, 160, 300, 180), this);
	m_editDepth.Create(WS_CHILD | WS_VISIBLE, CRect(310, 160, 370, 180), this, IDC_EDIT_DEPTH);
	depth = "0";

	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(270, 250, 350, 275), this, IDB_PREVIEW);
	m_BtnMeasure.Create("测量", WS_CHILD | WS_VISIBLE, CRect(370, 250, 450, 275), this, IDB_MEASURE);

	m_font.CreatePointFont(100, "宋体", NULL);
	m_objName.SetFont(&m_font); m_end.SetFont(&m_font); m_start.SetFont(&m_font);  m_PointCount.SetFont(&m_font); m_depth.SetFont(&m_font);
	m_comboDirection.SetFont(&m_font);
	m_editName.SetFont(&m_font); m_editCount.SetFont(&m_font); m_editDepth.SetFont(&m_font); m_editStart.SetFont(&m_font); m_editEnd.SetFont(&m_font);
	m_BtnPreview.SetFont(&m_font); m_BtnMeasure.SetFont(&m_font);
	m_BtnMeasure.EnableWindow(FALSE);

	UpdateData(false);
	SetWindowPos(&wndTop, 110, 108, 480, 325, SWP_HIDEWINDOW);
	return 0;
}
//按照选项预览测量采样情况
void MeasureArcDlg::OnBnPreview()
{
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	UpdateData();
	if (pointCount.IsEmpty())
		return;
	CString str;
	m_editName.GetWindowTextA(str);
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	int index = pView->map[str.GetBuffer()];
	BOOL isClockWise = FALSE;
	if (m_comboDirection.GetCurSel() == 1)
		isClockWise = TRUE;
	occView->MeasureARC(index, _tstof(pointCount), _tstof(uStart), _tstof(uEnd), isClockWise, _tstof(depth));
	m_BtnMeasure.EnableWindow(TRUE);
}
//确定测量点且并入采样点集
void MeasureArcDlg::OnBnMeasure()
{
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occview->AddSamplingPoints();
	m_BtnMeasure.EnableWindow(FALSE);
}

void MeasureArcDlg::OnBnClickedCancel()
{
	COccView* occview = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occview->RemoveSamplingShape();
	m_BtnMeasure.EnableWindow(FALSE);
	CDialogEx::OnCancel();
}
//显示选中的特征元素名字
void MeasureArcDlg::SetSelectItem(CString str)
{
	m_editName.SetWindowTextA(str);
}
