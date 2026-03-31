#pragma once
#include "afxdialogex.h"

// CoordinateDlg 对话框

class CoordinateDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CoordinateDlg)
public:
	CoordinateDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CoordinateDlg();
	CComboBox m_comboxZ;
	CComboBox m_comboxX;

	CComboBox m_comboxPlane;
	CComboBox m_comboxLine;
	CComboBox m_comboxVertex;

	CGreenBtn m_BtnAxis1RVS;
	CGreenBtn m_BtnAxis2RVS;

	CButton m_BtnPreview;
	CButton m_BtnOK;
	//字体样式
	CFont m_font;
	CStatic m_plane; CStatic m_line; CStatic m_point;
	gp_Ax2 m_coordaxis;
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG2 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnComChangeZ();
	afx_msg void OnBnPreview();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

	void CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon);
	void OnBnRVSAxis1();
	void OnBnRVSAxis2();
public:
	gp_Dir GetPlaneNomal();
	gp_Dir GetLineDir();
	gp_Pnt GetPosition();

	void ClearAllItems();
};
