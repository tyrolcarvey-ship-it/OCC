#pragma once
#include "afxdialogex.h"

// BuildVertexDlg 对话框

class BuildVertexDlg : public CDialogEx
{
	DECLARE_DYNAMIC(BuildVertexDlg)
private:
	CFont m_font; 
	BOOL m_updatePoint = false;
	CButton m_BtnPreview;
	Handle(AIS_Shape) m_AisShape;
public:
	BuildVertexDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~BuildVertexDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_BUILDVERTEX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnPreview();
	afx_msg int  OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnChoiceChange();
	//线线交点
	void IntersectionCC();
	//面线交点
	void IntersectionCS();
	void MiddleOfLine();

public:
	CStatic m_element1, m_element2;
	CComboBox m_comboxElement1, m_comboxElement2, m_comboxChoice;
	CButton m_BtnOK;

	void Reset();
	void ShowPoint(gp_Pnt point);
	void ClearAllItems();
};
