#pragma once
#include "afxdialogex.h"

// BuildPlaneDlg 对话框

class BuildPlaneDlg : public CDialogEx
{
	DECLARE_DYNAMIC(BuildPlaneDlg)
private:
	CFont m_font;
	BOOL m_updatePlane = false;
	CButton m_BtnPreview, m_BtnOK;
	Handle(AIS_Shape) m_AisShape;
	CStatic m_element1, m_element2, m_pointElement;
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnChoiceChange();
	afx_msg void OnBnPreview();

	BuildPlaneDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~BuildPlaneDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_BUILDPLANE };
#endif
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
public:
	CComboBox m_comboxPlane1, m_comboxPlane2, m_comboxChoice, m_comboxPoint, m_comboxLine;
	void AveragePlane();
	void ParallePlane();
	void VerticalPlane();
	void SetMaxSizeFace(gp_Pnt location, gp_Dir direction);
	void ShowFace(TopoDS_Shape shape);
	void ClearAllItems();
};
