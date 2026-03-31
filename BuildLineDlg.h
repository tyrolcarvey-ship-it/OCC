#pragma once
#include "afxdialogex.h"


// BuildLineDlg 对话框

class BuildLineDlg : public CDialogEx
{
	DECLARE_DYNAMIC(BuildLineDlg)
private:
	CFont m_font;
	BOOL m_updateLine = false;

	Handle(AIS_Shape) m_AisShape;
	vector<Handle(AIS_Shape)> m_edgePoint;
	CStatic m_element1, m_element2;
public:
	CButton m_BtnPreview, m_BtnOK;
public:
	BuildLineDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~BuildLineDlg();
	afx_msg void OnChoiceChange();
	afx_msg void OnBnPreview();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	void ShowLine(gp_Pnt pt);

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_BUILDLINE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);


	//两面交线
	void IntersectionSS();
	void ShowLine(TopoDS_Shape Line);
	//交线定界
	void SetMaxLengthLine(Handle(Geom_Curve) curve, Bnd_Box box);
	BOOL IsInsideBox(gp_Pnt point, Bnd_Box box);

public:
	CComboBox m_comboxElement1, m_comboxElement2, m_comboxChoice;
	void ClearAllItems();
	void Reset();
};
