#pragma once
#include "afxdialogex.h"


// WaferSetDlg 对话框

class WaferSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(WaferSetDlg)

public:
	WaferSetDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~WaferSetDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG6 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

private:
	CEdit m_EditPath;
	CEdit m_EditR1;
	CEdit m_EditR2;
	CEdit m_EditSR;
	CEdit m_EditNeighbors;
	CEdit m_EditZThd;

	CButton m_BtnSelect;
	CButton m_ChkAutoPDF;
	CButton mChkIfOutFilter;

	CString m_PDFSavePath;
	CString m_InnerRadius;
	CString m_OuterRadius;
	CString m_SearchRadius;
	CString m_MinNeighbors;
	CString m_ZThd;

	int m_IfAutoCreatePDF;
	int m_IfOutFilter;

public:
	afx_msg void OnBnClickedCheckEnable();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedBtnSelect();

	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedIfOutFilter();
};
