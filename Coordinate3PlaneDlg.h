#pragma once
#include "afxdialogex.h"


// Coordinate3PlaneDlg 对话框

class Coordinate3PlaneDlg : public CDialogEx
{
	DECLARE_DYNAMIC(Coordinate3PlaneDlg)

public:
	Coordinate3PlaneDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~Coordinate3PlaneDlg();
	//轴向1、2
	CComboBox m_comboxAxis1;
	CComboBox m_comboxAxis2;

	//选取的特征元素1、2、3
	CComboBox m_comboxNormal1;
	CComboBox m_comboxNormal2;
	CComboBox m_comboxNormal3;

	CGreenBtn m_BtnAxis1RVS;
	CGreenBtn m_BtnAxis2RVS;

	gp_Ax2 m_coordaxis;

	CButton m_BtnPreview;
	CButton m_BtnOK;
	CFont m_font;

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_3PLANE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnComChangeAxis1();
	afx_msg void OnComChangeAxis2();

	afx_msg void OnBnPreview();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

	void CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon);
	void OnBnRVSAxis1();
	void OnBnRVSAxis2();
public:
	void GetPlaneNormal(int index, gp_Pnt& location, gp_Dir& direction);
	void ClearAllItems();
};
