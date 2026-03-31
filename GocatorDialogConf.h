#pragma once
#include "afxdialogex.h"

#include "GocatorManager.h"

// GocatorDialogConf 对话框

class GocatorDialogConf : public CDialogEx
{
	DECLARE_DYNAMIC(GocatorDialogConf)

public:
	GocatorDialogConf(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~GocatorDialogConf();
	virtual BOOL OnInitDialog();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_sensor };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedBtnSetObjectLen();
	afx_msg void OnBnClickedBtnObjectScanRight();
	afx_msg void OnBnClickedBtnObjectScanLeft();
	afx_msg void OnBnClickedBtnSaveAsciiPcdData();
	afx_msg void OnBnClickedBtnSaveBinaryPcdData();
	afx_msg void OnBnClickedBtnShowData();

	afx_msg void OnBnClickedBtnSetXStartPos();
	afx_msg void OnBnClickedBtnSetXPosRange();
	afx_msg void OnBnClickedBtnSetZStartPos();
	afx_msg void OnBnClickedBtnSetZPosRange();
	afx_msg void OnBnClickedBtnSetExposure();

private:
	void UpdateSensorValidZone();

private:
	GocatorManager* m_goManager{ nullptr };

private:
	CEdit m_editObjectLenMm;
	CEdit m_editXStartPos;
	CEdit m_editXPosRange;
	CEdit m_editZStartPos;
	CEdit m_editZPosRange;
	CEdit m_editExposure;

public:
	afx_msg void OnBnClickedBtnsavepointclouddata();
};
