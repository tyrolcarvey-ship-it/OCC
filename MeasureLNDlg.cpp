// MeasureLNDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "MeasureLNDlg.h"




// MeasureLNDlg 对话框

IMPLEMENT_DYNAMIC(MeasureLNDlg, CDialogEx)

MeasureLNDlg::MeasureLNDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_MEASURELN, pParent)
{

}

MeasureLNDlg::~MeasureLNDlg()
{
}

void MeasureLNDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Text(pDX, IDC_EDIT_POINTCOUNT, pointCount); DDX_Text(pDX, IDC_EDIT_DEPTH, depth);
	DDX_Text(pDX, IDC_EDIT_SD, uStart); DDX_Text(pDX, IDC_EDIT_ED, uEnd);
	DDX_Text(pDX, IDC_EDIT_DIRX, dirX); DDX_Text(pDX, IDC_EDIT_DIRY, dirY); DDX_Text(pDX, IDC_EDIT_DIRZ, dirZ);
}


BEGIN_MESSAGE_MAP(MeasureLNDlg, CDialogEx)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)
	ON_BN_CLICKED(IDB_MEASURE, OnBnMeasure)

	ON_BN_CLICKED(IDCANCEL, &MeasureLNDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// MeasureLNDlg 消息处理程序


int MeasureLNDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	m_objName.Create("名称", WS_CHILD | WS_VISIBLE, CRect(20, 30, 60, 50), this);
	m_editName.Create(WS_CHILD | WS_VISIBLE, CRect(65, 30, 105, 50), this, IDC_EDIT_OBJNAME);
	m_editName.EnableWindow(FALSE);

	m_uStart.Create("起始点", WS_CHILD | WS_VISIBLE, CRect(20, 60, 80, 80), this);
	m_SD.Create("SD", WS_CHILD | WS_VISIBLE, CRect(90, 60, 120, 80), this);
	m_editSD.Create(WS_CHILD | WS_VISIBLE, CRect(130, 60, 190, 80), this, IDC_EDIT_SD);
	m_uEnd.Create("结束点", WS_CHILD | WS_VISIBLE, CRect(20, 90, 80, 110), this);
	m_ED.Create("ED", WS_CHILD | WS_VISIBLE, CRect(90, 90, 120, 110), this);
	m_editED.Create(WS_CHILD | WS_VISIBLE, CRect(130, 90, 190, 110), this, IDC_EDIT_ED);
	uStart = "0.0"; uEnd = "0.0";

	m_direction.Create("方向", WS_CHILD | WS_VISIBLE, CRect(20, 120, 80, 140), this);
	m_directionX.Create("X", WS_CHILD | WS_VISIBLE, CRect(90, 120, 120, 140), this);
	m_editDirX.Create(WS_CHILD | WS_VISIBLE, CRect(130, 120, 190, 140), this, IDC_EDIT_DIRX);
	m_directionY.Create("Y", WS_CHILD | WS_VISIBLE, CRect(90, 150, 120, 170), this);
	m_editDirY.Create(WS_CHILD | WS_VISIBLE, CRect(130, 150, 190, 170), this, IDC_EDIT_DIRY);
	m_directionZ.Create("Z", WS_CHILD | WS_VISIBLE, CRect(90, 180, 120, 200), this);
	m_editDirZ.Create(WS_CHILD | WS_VISIBLE, CRect(130, 180, 190, 200), this, IDC_EDIT_DIRZ);
	dirX = "0.0"; dirY = "0.0"; dirZ = "0.0";

	m_Count.Create("点数", WS_CHILD | WS_VISIBLE, CRect(270, 120, 330, 140), this);
	m_editCount.Create(WS_CHILD | WS_VISIBLE, CRect(340, 120, 400, 140), this, IDC_EDIT_POINTCOUNT);

	m_depth.Create("深度", WS_CHILD | WS_VISIBLE, CRect(270, 150, 330, 170), this);
	m_editDepth.Create(WS_CHILD | WS_VISIBLE, CRect(340, 150, 400, 170), this, IDC_EDIT_DEPTH);
	depth = "0";

	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(270, 250, 350, 275), this, IDB_PREVIEW);
	m_BtnMeasure.Create("测量", WS_CHILD | WS_VISIBLE, CRect(370, 250, 450, 275), this, IDB_MEASURE);

	m_font.CreatePointFont(100, "宋体", NULL);
	m_objName.SetFont(&m_font); m_uStart.SetFont(&m_font); m_uEnd.SetFont(&m_font); m_SD.SetFont(&m_font); m_ED.SetFont(&m_font);
	m_Count.SetFont(&m_font); m_depth.SetFont(&m_font);
	m_direction.SetFont(&m_font); m_directionX.SetFont(&m_font); m_directionY.SetFont(&m_font); m_directionZ.SetFont(&m_font);
	m_editName.SetFont(&m_font); m_editCount.SetFont(&m_font); m_editDepth.SetFont(&m_font); m_editSD.SetFont(&m_font); m_editED.SetFont(&m_font);
	m_editDirX.SetFont(&m_font); m_editDirY.SetFont(&m_font); m_editDirZ.SetFont(&m_font);
	m_BtnPreview.SetFont(&m_font); m_BtnMeasure.SetFont(&m_font);
	m_BtnMeasure.EnableWindow(FALSE);
	UpdateData(false);
	SetWindowPos(&wndTop, 110, 108, 480, 325, SWP_HIDEWINDOW);
	return 0;
}

void MeasureLNDlg::OnBnPreview()
{
	UpdateData();
	if (pointCount.IsEmpty() || depth.IsEmpty())
		return;
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	CString str;
	m_editName.GetWindowTextA(str);
	SelectedFeature* pView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	int index = pView->map[str.GetBuffer()];
	gp_Dir deepDir = gp_Dir(_tstof(dirX), _tstof(dirY), _tstof(dirZ));
	occView->MeasureLine(index, _tstof(uStart), _tstof(uEnd), _tstof(pointCount), deepDir, _tstof(depth));
	m_BtnMeasure.EnableWindow(TRUE);
}

void MeasureLNDlg::OnBnMeasure()
{
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occView->AddSamplingPoints();
	m_BtnMeasure.EnableWindow(FALSE);
}

void MeasureLNDlg::OnBnClickedCancel()
{
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occView->RemoveSamplingShape();
	m_BtnMeasure.EnableWindow(FALSE);
	CDialogEx::OnCancel();
}
//显示选中的特征元素名字
void MeasureLNDlg::SetSelectItem(CString str)
{
	m_editName.SetWindowTextA(str);
}