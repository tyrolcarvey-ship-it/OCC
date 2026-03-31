#pragma once
#include "afxdialogex.h"


// MeasureConeDlg 对话框

class MeasureConeDlg : public CDialogEx
{
	DECLARE_DYNAMIC(MeasureConeDlg)

public:
	MeasureConeDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~MeasureConeDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MEASURECONE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
};
