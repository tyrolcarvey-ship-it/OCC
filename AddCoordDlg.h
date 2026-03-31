#pragma once
#include "afxdialogex.h"


// AddCoordDlg 对话框

class AddCoordDlg : public CDialogEx
{
	DECLARE_DYNAMIC(AddCoordDlg)

public:
	AddCoordDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~AddCoordDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG4 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
