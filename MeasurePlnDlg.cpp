// MeasurePlnDlg.cpp: 实现文件
//

#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "MeasurePlnDlg.h"


// MeasurePlnDlg 对话框

IMPLEMENT_DYNAMIC(MeasurePlnDlg, CDialogEx)

BEGIN_MESSAGE_MAP(MeasurePlnDlg, CDialogEx)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDB_PREVIEW, OnBnPreview)
	ON_BN_CLICKED(IDB_MEASURE, OnBnPreview)
	ON_CBN_SELCHANGE(IDC_COMBO_REFER, OnReferenceChange)
	ON_BN_CLICKED(IDCANCEL, &MeasurePlnDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// MeasurePlnDlg 消息处理程序
void MeasurePlnDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_UCOUNT, uCount); DDX_Text(pDX, IDC_EDIT_VCOUNT, vCount);
	DDX_Text(pDX, IDC_EDIT_USTART, uStart); DDX_Text(pDX, IDC_EDIT_VSTART, vStart);
	DDX_Text(pDX, IDC_EDIT_UEND, uEnd); DDX_Text(pDX, IDC_EDIT_VEND, vEnd);

	DDX_Text(pDX, IDC_EDIT_POINTCOUNT, pointCount); DDX_Text(pDX, IDC_EDIT_OFFSET, offsetDis);
	DDX_Text(pDX, IDC_EDIT_STARTANGLE, startAngle); DDX_Text(pDX, IDC_EDIT_ENDANGLE, endAngle);
}


int MeasurePlnDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	m_objName.Create("名称", WS_CHILD | WS_VISIBLE, CRect(20, 30, 60, 50), this);
	m_editName.Create(WS_CHILD | WS_VISIBLE, CRect(65, 30, 105, 50), this, IDC_EDIT_NAME);
	m_editName.EnableWindow(FALSE);
	m_reference.Create("参考元素", WS_CHILD | WS_VISIBLE, CRect(20, 60, 80, 80), this);
	m_comboReference.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(90, 60, 150, 80), this, IDC_COMBO_REFER);

	m_uCount.Create("U向点数", WS_CHILD | WS_VISIBLE, CRect(20, 90, 80, 110), this);
	m_editUCount.Create(WS_CHILD | WS_VISIBLE, CRect(90, 90, 150, 110), this, IDC_EDIT_UCOUNT);
	m_vCount.Create("V向点数", WS_CHILD | WS_VISIBLE, CRect(160, 90, 220, 110), this);
	m_editVCount.Create(WS_CHILD | WS_VISIBLE, CRect(230, 90, 290, 110), this, IDC_EDIT_VCOUNT);

	m_uStart.Create("U开始距离", WS_CHILD | WS_VISIBLE, CRect(20, 120, 80, 140), this);
	m_editUStart.Create(WS_CHILD | WS_VISIBLE, CRect(90, 120, 150, 140), this, IDC_EDIT_USTART);
	m_uEnd.Create("U结束距离", WS_CHILD | WS_VISIBLE, CRect(160, 120, 220, 140), this);
	m_editUEnd.Create(WS_CHILD | WS_VISIBLE, CRect(230, 120, 290, 140), this, IDC_EDIT_UEND);

	m_vStart.Create("V开始距离", WS_CHILD | WS_VISIBLE, CRect(20, 150, 80, 170), this);
	m_editVStart.Create(WS_CHILD | WS_VISIBLE, CRect(90, 150, 150, 170), this, IDC_EDIT_VSTART);
	m_vEnd.Create("V结束距离", WS_CHILD | WS_VISIBLE, CRect(160, 150, 220, 170), this);
	m_editVEnd.Create(WS_CHILD | WS_VISIBLE, CRect(230, 150, 290, 170), this, IDC_EDIT_VEND);

	m_count.Create("点数", WS_CHILD | WS_VISIBLE, CRect(20, 90, 80, 110), this);
	m_editCount.Create(WS_CHILD | WS_VISIBLE, CRect(90, 90, 150, 110), this, IDC_EDIT_POINTCOUNT);
	pointCount = "10";
	m_offset.Create("偏移距离", WS_CHILD | WS_VISIBLE, CRect(160, 90, 220, 110), this);
	m_editOffset.Create(WS_CHILD | WS_VISIBLE, CRect(230, 90, 290, 110), this, IDC_EDIT_OFFSET);
	offsetDis = "0.0000";

	m_start.Create("开始角", WS_CHILD | WS_VISIBLE, CRect(20, 120, 80, 140), this);
	m_editStart.Create(WS_CHILD | WS_VISIBLE, CRect(90, 120, 150, 140), this, IDC_EDIT_STARTANGLE);
	startAngle = "0.0000";
	m_end.Create("结束角", WS_CHILD | WS_VISIBLE, CRect(160, 120, 220, 140), this);
	m_editEnd.Create(WS_CHILD | WS_VISIBLE, CRect(230, 120, 290, 140), this, IDC_EDIT_ENDANGLE);
	endAngle = "360.0000";

	m_startDir.Create("起始参考", WS_CHILD | WS_VISIBLE, CRect(20, 150, 80, 170), this);
	m_comboStartDir.Create(WS_CHILD | WS_VISIBLE, CRect(90, 150, 150, 170), this, IDC_COMBO_STARTDIRECTION);
	m_comboStartDir.AddString("+X"); m_comboStartDir.SetCurSel(0);

	m_BtnPreview.Create("预览", WS_CHILD | WS_VISIBLE, CRect(270, 250, 350, 275), this, IDB_PREVIEW);
	m_BtnMeasure.Create("测量", WS_CHILD | WS_VISIBLE, CRect(370, 250, 450, 275), this, IDB_MEASURE);

	m_font.CreatePointFont(100, "宋体", NULL);
	m_objName.SetFont(&m_font); m_reference.SetFont(&m_font);  m_uCount.SetFont(&m_font); m_vCount.SetFont(&m_font); m_uStart.SetFont(&m_font); m_uEnd.SetFont(&m_font); m_vStart.SetFont(&m_font); m_vEnd.SetFont(&m_font);
	m_comboReference.SetFont(&m_font); m_editName.SetFont(&m_font); m_editUCount.SetFont(&m_font); m_editVCount.SetFont(&m_font); m_editUStart.SetFont(&m_font); m_editVStart.SetFont(&m_font); m_editUEnd.SetFont(&m_font); m_editVEnd.SetFont(&m_font);
	m_BtnPreview.SetFont(&m_font); m_BtnMeasure.SetFont(&m_font);

	m_count.SetFont(&m_font); m_offset.SetFont(&m_font); m_start.SetFont(&m_font); m_end.SetFont(&m_font); m_startDir.SetFont(&m_font);
	m_editCount.SetFont(&m_font); m_editOffset.SetFont(&m_font); m_editStart.SetFont(&m_font); m_editEnd.SetFont(&m_font);
	m_comboStartDir.SetFont(&m_font);
	m_BtnMeasure.EnableWindow(FALSE);
	SetWindowPos(&wndTop, 110, 108, 480, 325, SWP_HIDEWINDOW);
	SwitchToUV();
	return 0;
}

void MeasurePlnDlg::OnBnPreview()
{
	UpdateData();
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	if (m_comboReference.GetCurSel() == -1)//无参考
	{
		if (uCount.IsEmpty() || vCount.IsEmpty() || uStart.IsEmpty() || vStart.IsEmpty() || uEnd.IsEmpty() || vEnd.IsEmpty())
			return;
		CString str; m_editName.GetWindowText(str);
		int index = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView->map[str.GetBuffer()];
		occView->MeasurePln(index, _tstof(uCount), _tstof(vCount), _tstof(uStart), _tstof(vStart), _tstof(uEnd), _tstof(vEnd));
	}
	else
	{
	}
	m_BtnMeasure.EnableWindow(TRUE);
}

void MeasurePlnDlg::OnBnMeasure()
{
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occView->AddSamplingPoints();
	m_BtnMeasure.EnableWindow(FALSE);
}

void MeasurePlnDlg::OnReferenceChange()
{
	if (m_comboReference.GetCurSel() != -1)//有参考元素
	{
		SwitchToReference();
	}
}

void MeasurePlnDlg::OnBnClickedCancel()
{
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	occView->RemoveSamplingShape();
	m_BtnMeasure.EnableWindow(FALSE);
	CDialogEx::OnCancel();
}
//显示选中的特征元素名字
void MeasurePlnDlg::SetSelectItem(int index)
{
	CString str; str.Format("PLN%d", index + 1);
	m_editName.SetWindowTextA(str);
}

void MeasurePlnDlg::SwitchToReference()
{
	m_uCount.ShowWindow(SW_HIDE); m_editUCount.ShowWindow(FALSE);
	m_vCount.ShowWindow(FALSE); m_editVCount.ShowWindow(FALSE);

	m_uStart.ShowWindow(FALSE); m_editUStart.ShowWindow(FALSE);
	m_uEnd.ShowWindow(FALSE); m_editUEnd.ShowWindow(FALSE);

	m_vStart.ShowWindow(FALSE); m_editVStart.ShowWindow(FALSE);
	m_vEnd.ShowWindow(FALSE); m_editVEnd.ShowWindow(FALSE);

	m_count.ShowWindow(SW_SHOW); m_editCount.ShowWindow(SW_SHOW);
	m_offset.ShowWindow(SW_SHOW); m_editOffset.ShowWindow(SW_SHOW);

	m_start.ShowWindow(SW_SHOW); m_editStart.ShowWindow(SW_SHOW);
	m_end.ShowWindow(SW_SHOW); m_editEnd.ShowWindow(SW_SHOW);

	m_startDir.ShowWindow(SW_SHOW); m_comboStartDir.ShowWindow(SW_SHOW);
}

void MeasurePlnDlg::SwitchToUV()
{
	m_count.ShowWindow(FALSE); m_editCount.ShowWindow(FALSE);
	m_offset.ShowWindow(FALSE); m_editOffset.ShowWindow(FALSE);

	m_start.ShowWindow(FALSE); m_editStart.ShowWindow(FALSE);
	m_end.ShowWindow(FALSE); m_editEnd.ShowWindow(FALSE);

	m_startDir.ShowWindow(FALSE); m_comboStartDir.ShowWindow(FALSE);

	m_uCount.ShowWindow(SW_SHOW); m_editUCount.ShowWindow(SW_SHOW);
	m_vCount.ShowWindow(SW_SHOW); m_editVCount.ShowWindow(SW_SHOW);

	m_uStart.ShowWindow(SW_SHOW); m_editUStart.ShowWindow(SW_SHOW);
	m_uEnd.ShowWindow(SW_SHOW); m_editUEnd.ShowWindow(SW_SHOW);

	m_vStart.ShowWindow(SW_SHOW); m_editVStart.ShowWindow(SW_SHOW);
	m_vEnd.ShowWindow(SW_SHOW); m_editVEnd.ShowWindow(SW_SHOW);
}


MeasurePlnDlg::MeasurePlnDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_MEASUREPLN, pParent)
{

}

MeasurePlnDlg::~MeasurePlnDlg()
{
}
