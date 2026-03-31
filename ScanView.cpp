//#include "pch.h"
#include "stdafx.h"
#include "ScanView.h"


enum EScanID
{
	IDC_BTN_POINT_CLOUND_SCAN = 501,
	IDC_BTN_3D_SURFACE_SCAN,
	IDC_BTN_MOTION_CONTROL,
	IDC_BTN_ROUTING,
	IDC_BTN_PARAM_SET,
	IDC_BTN_RESET,
	IDC_BTN_IMPORT
};

IMPLEMENT_DYNCREATE(ScanView,CView)


BEGIN_MESSAGE_MAP(ScanView, CView)
	ON_WM_CREATE()
END_MESSAGE_MAP()


int ScanView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码

	//////////////暂时隐藏///////////////
	/*BtnCreate();
	ReSize();*/
	return 0;
}


void ScanView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}

void ScanView::BtnCreate()
{
	m_btnPCScan.Create(IDC_BTN_POINT_CLOUND_SCAN, CPoint(0, 0), this);
	m_btnPCScan.SetToolTip(_T("点云扫描\r\n"));
	//m_btnPCScan.SetWindowText(_T("点云扫描"));
	m_btnPCScan.SetIcon(_T("2256351.png"));

	m_btn3DSScan.Create(IDC_BTN_3D_SURFACE_SCAN, CPoint(0, 0), this);
	m_btn3DSScan.SetToolTip(_T("3D表面扫描\r\n"));
	//m_btn3DSScan.SetWindowText(_T("3D表面扫描"));
	m_btn3DSScan.SetIcon(_T("3112452.png"));//4395208

	m_btnMotionCtrl.Create(IDC_BTN_MOTION_CONTROL, CPoint(0, 0), this);
	m_btnMotionCtrl.SetToolTip(_T("运动控制\r\n"));
	//m_btnMotionCtrl.SetWindowText(_T("运动控制"));
	m_btnMotionCtrl.SetIcon(_T("1221806.png"));

	m_btnRouting.Create(IDC_BTN_ROUTING, CPoint(0, 0), this);
	m_btnRouting.SetToolTip(_T("路线规划\r\n"));
	//m_btnRouting.SetWindowText(_T("路线规划"));
	m_btnRouting.SetIcon(_T("6157891.png"));

	m_btnParamSet.Create(IDC_BTN_PARAM_SET, CPoint(0, 0), this);
	m_btnParamSet.SetToolTip(_T("参数设置\r\n"));
	//m_btnParamSet.SetWindowText(_T("参数设置"));
	m_btnParamSet.SetIcon(_T("1632619.png"));

	m_btnReset.Create(IDC_BTN_RESET, CPoint(0, 0), this);
	m_btnReset.SetToolTip(_T("重置\r\n"));
	//m_btnReset.SetWindowText(_T("重    置"));
	m_btnReset.SetIcon(_T("9899319.png"));

	m_btnImport.Create(IDC_BTN_IMPORT, CPoint(0, 0), this);
	m_btnImport.SetToolTip(_T("导出\r\n"));
	//m_btnImport.SetWindowText(_T("导    出"));
	m_btnImport.SetIcon(_T("3278583.png"));

}

void ScanView::ReSize()
{
	if (!m_btnImport.GetSafeHwnd())
	{
		return;
	}

	float amplify = 0.28;
	//ICON图标和文字同时缩小.
	m_btnPCScan.SetAmplify(amplify);
	m_btn3DSScan.SetAmplify(amplify);
	m_btnMotionCtrl.SetAmplify(amplify);
	m_btnRouting.SetAmplify(amplify);
	m_btnParamSet.SetAmplify(amplify);
	m_btnReset.SetAmplify(amplify);
	m_btnImport.SetAmplify(amplify);

	CRect rcBtn;
	m_btnPCScan.GetWindowRect(rcBtn);
	int btnWidth = int(rcBtn.Width() * amplify);
	int btnHeight = int(rcBtn.Height() * amplify);
	CPoint start(0, 0);

	CRect rc;
	rc = CRect(start, CSize(btnWidth, btnHeight));
	m_btnPCScan.MoveWindow(rc);

	int btnDist = btnWidth + 1;

	rc.OffsetRect(btnDist, 0);
	m_btn3DSScan.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnMotionCtrl.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnRouting.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnParamSet.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnReset.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_btnImport.MoveWindow(rc);
}
