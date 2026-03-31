#pragma once
#include "afxdialogex.h"


// CoordinateXYZDlg 对话框

class CoordinateXYZDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CoordinateXYZDlg)

public:
	CoordinateXYZDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CoordinateXYZDlg();
	CStatic m_point;
	CComboBox m_comboxZ;
	CComboBox m_comboxY;

	CComboBox m_comboxVertex;
	CComboBox m_comboxAxis1;
	CComboBox m_comboxAxis2;

	CGreenBtn m_BtnAxis1RVS;
	CGreenBtn m_BtnAxis2RVS;

	CButton m_BtnPreview;
	CButton m_BtnOK;
	CFont m_font;

	gp_Ax2 m_coordaxis;
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG3 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnComChangeZ();

	afx_msg void OnBnPreview();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnRVSAxis1();
	afx_msg void OnBnRVSAxis2();

	void CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon);

public:
	gp_Dir GetLineDir(int Lineindex);
	gp_Pnt GetPosition();
	void ClearAllItem();
};
