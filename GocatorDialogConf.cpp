// GocatorDialogConf.cpp: 实现文件
//
//#include "pch.h"
#include "stdafx.h"
#include "Stl3DLaset.h"
#include "afxdialogex.h"
#include "GocatorDialogConf.h"

#include "MainFrm.h"
#include "Stl3DLasetView.h"

#include "..\inc\GeomKernel\Entity.h"

// GocatorDialogConf 对话框

#define WM_SHOW_SENSOR_DATA   (WM_USER + 180)

IMPLEMENT_DYNAMIC(GocatorDialogConf, CDialogEx)

GocatorDialogConf::GocatorDialogConf(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_sensor, pParent)
{
	m_goManager = GocatorManager::Instance();
	if (!m_goManager->IsInit()) {
		m_goManager->Init();
	}
}

GocatorDialogConf::~GocatorDialogConf()
{
}

BOOL GocatorDialogConf::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	CString lenStr;
	lenStr.Format("%.2f", m_goManager->GetObjectLen());
	m_editObjectLenMm.SetWindowText(lenStr);

	UpdateSensorValidZone();

	return TRUE;
}

void GocatorDialogConf::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_objectLenMm, m_editObjectLenMm);
	DDX_Control(pDX, IDC_EDIT_xStartPos, m_editXStartPos);
	DDX_Control(pDX, IDC_EDIT_xPosRange, m_editXPosRange);
	DDX_Control(pDX, IDC_EDIT_zStartPos, m_editZStartPos);
	DDX_Control(pDX, IDC_EDIT_zPosRange, m_editZPosRange);
	DDX_Control(pDX, IDC_EDIT_exposure, m_editExposure);
}


BEGIN_MESSAGE_MAP(GocatorDialogConf, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_setObjectLen, &GocatorDialogConf::OnBnClickedBtnSetObjectLen)
	ON_BN_CLICKED(IDC_BTN_objectScanRight, &GocatorDialogConf::OnBnClickedBtnObjectScanRight)
	ON_BN_CLICKED(IDC_BTN_objectScanLeft, &GocatorDialogConf::OnBnClickedBtnObjectScanLeft)
	ON_BN_CLICKED(IDC_BTN_saveASciiPcdData, &GocatorDialogConf::OnBnClickedBtnSaveAsciiPcdData)
	ON_BN_CLICKED(IDC_BTN_saveBinaryPcdData, &GocatorDialogConf::OnBnClickedBtnSaveBinaryPcdData)
	ON_BN_CLICKED(IDC_BTN_showData, &GocatorDialogConf::OnBnClickedBtnShowData)
	ON_BN_CLICKED(IDC_BTN_setXStartPos, &GocatorDialogConf::OnBnClickedBtnSetXStartPos)
	ON_BN_CLICKED(IDC_BTN_setXPosRange, &GocatorDialogConf::OnBnClickedBtnSetXPosRange)
	ON_BN_CLICKED(IDC_BTN_setZStartPos, &GocatorDialogConf::OnBnClickedBtnSetZStartPos)
	ON_BN_CLICKED(IDC_BTN_setZPosRange, &GocatorDialogConf::OnBnClickedBtnSetZPosRange)
	ON_BN_CLICKED(IDC_BTN_setExposure, &GocatorDialogConf::OnBnClickedBtnSetExposure)
	ON_BN_CLICKED(IDC_BTN_savePointCloudData, &GocatorDialogConf::OnBnClickedBtnsavepointclouddata)
END_MESSAGE_MAP()


// GocatorDialogConf 消息处理程序


void GocatorDialogConf::OnBnClickedBtnSetObjectLen()
{
	const double lenMin = 1, lenMax = 260;
	CString lenStr;
	
	m_editObjectLenMm.GetWindowText(lenStr);
	double objectLen = _ttof(lenStr);
	if (objectLen < lenMin || objectLen > lenMax) {
		MessageBoxA("长度设置范围 1 ~ 260 mm", "hint", MB_OK);
		return;
	}
	m_goManager->SetObjectLen(objectLen);

	MessageBoxA("设置成功", "hint", MB_OK);
}


void GocatorDialogConf::OnBnClickedBtnObjectScanRight()
{
	m_goManager->ScanObjectRight();
}


void GocatorDialogConf::OnBnClickedBtnObjectScanLeft()
{
	m_goManager->ScanObjectLeft();
}


void GocatorDialogConf::OnBnClickedBtnSaveAsciiPcdData()
{
	CFileDialog dlg(FALSE, _T("pcd"), _T("pointCloudAscii.pcd"), 0, _T("pcd files (*.pcd)|*.pcd|"));
	if (dlg.DoModal() != IDOK) {
		return;
	}
	CStringA strFile = dlg.GetPathName(); //获取路径
	std::string path = strFile.GetString();
	auto data = m_goManager->GetXyzData();
	if (data) {
		CSTLModel cs;
		if (cs.GenPointCloudFile(*data, false,path)) {
			MessageBox("保存成功", "hint", MB_OK);
		}
	}
}


void GocatorDialogConf::OnBnClickedBtnSaveBinaryPcdData()
{
	CFileDialog dlg(FALSE, _T("pcd"), _T("pointCloudBinary.pcd"), 0, _T("pcd files (*.pcd)|*.pcd|"));
	if (dlg.DoModal() != IDOK) {
		return;
	}
	CStringA strFile = dlg.GetPathName(); //获取路径
	std::string path = strFile.GetString();
	auto data = m_goManager->GetXyzData();
	if (data) {
		CSTLModel cs;
		if (cs.GenPointCloudFile(*data, true, path)) {
			MessageBox("保存成功", "hint", MB_OK);
		}
	}
}


void GocatorDialogConf::OnBnClickedBtnShowData()
{
	//auto ret = MessageBox("显示数据将关闭当前窗口", "hint", MB_OKCANCEL);
	//if (ret == IDCANCEL) {
	//	return;
	//}

	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetApp()->GetMainWnd())->GetActiveView();
	::SendMessage(pView->m_hWnd, WM_SHOW_SENSOR_DATA, 0, 0);

	// GocatorDialogConf::OnOK();
}

void GocatorDialogConf::UpdateSensorValidZone()
{
	auto confHandler = m_goManager->GetHandlerPtr()->GetConfigPtr();
	if (!confHandler) {
		return;
	}
	CString valueStr;
	auto xScope = confHandler->GetXScope();
	valueStr.Format("%.2f", xScope);
	m_editXPosRange.SetWindowText(valueStr);

	auto zScope = confHandler->GetZScope();
	valueStr.Format("%.2f", zScope);
	m_editZPosRange.SetWindowText(valueStr);


	auto xStartPos = confHandler->GetXStartPos();
	valueStr.Format("%.2f", xStartPos);
	m_editXStartPos.SetWindowText(valueStr);

	auto zStartPos = confHandler->GetZStartPos();
	valueStr.Format("%.2f", zStartPos);
	m_editZStartPos.SetWindowText(valueStr);

	auto exposure = confHandler->GetExposure();
	valueStr.Format("%.2f", exposure);
	m_editExposure.SetWindowText(valueStr);
}


void GocatorDialogConf::OnBnClickedBtnSetXStartPos()
{
	auto confHandler = m_goManager->GetHandlerPtr()->GetConfigPtr();
	if (!confHandler) {
		return;
	}

	CString valueStr;
	m_editXStartPos.GetWindowText(valueStr);
	double value = _ttof(valueStr);

	if (confHandler->SetXStartPos(value)) {
		MessageBox("更新成功", "hint", MB_OK);
	}
	
}


void GocatorDialogConf::OnBnClickedBtnSetXPosRange()
{
	auto confHandler = m_goManager->GetHandlerPtr()->GetConfigPtr();
	if (!confHandler) {
		return;
	}

	CString valueStr;
	m_editXPosRange.GetWindowText(valueStr);
	double value = _ttof(valueStr);

	if (confHandler->SetXScope(value)) {
		MessageBox("更新成功", "hint", MB_OK);
	}
}


void GocatorDialogConf::OnBnClickedBtnSetZStartPos()
{
	auto confHandler = m_goManager->GetHandlerPtr()->GetConfigPtr();
	if (!confHandler) {
		return;
	}

	CString valueStr;
	m_editZStartPos.GetWindowText(valueStr);
	double value = _ttof(valueStr);

	if (confHandler->SetZStartPos(value)) {
		MessageBox("更新成功", "hint", MB_OK);
	}
}


void GocatorDialogConf::OnBnClickedBtnSetZPosRange()
{
	auto confHandler = m_goManager->GetHandlerPtr()->GetConfigPtr();
	if (!confHandler) {
		return;
	}

	CString valueStr;
	m_editZPosRange.GetWindowText(valueStr);
	double value = _ttof(valueStr);

	if (confHandler->SetZScope(value)) {
		MessageBox("更新成功", "hint", MB_OK);
	}
}


void GocatorDialogConf::OnBnClickedBtnSetExposure()
{
	auto confHandler = m_goManager->GetHandlerPtr()->GetConfigPtr();
	if (!confHandler) {
		return;
	}

	CString valueStr;
	m_editExposure.GetWindowText(valueStr);
	double value = _ttof(valueStr);

	if (confHandler->SetExposure(value)) {
		MessageBox("更新成功", "hint", MB_OK);
	}
}


void GocatorDialogConf::OnBnClickedBtnsavepointclouddata()
{
	auto data = m_goManager->GetXyzData();
	if (data) {
		GocatorManager::SaveVectorPointDataToFile(*data);
	}
}
