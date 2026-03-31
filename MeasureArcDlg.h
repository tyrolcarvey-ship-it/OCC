#pragma once
#include "afxdialogex.h"


// MeasureArcDlg 对话框

class MeasureArcDlg : public CDialogEx
{
	DECLARE_DYNAMIC(MeasureArcDlg)

public:
	MeasureArcDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~MeasureArcDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MEASUREARC };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	//Handle(AIS_Shape) m_aisShape;
	CFont m_font;
	CStatic m_objName, m_start,m_end, m_PointCount, m_depth;
	CComboBox m_comboDirection;
	CEdit m_editName, m_editCount, m_editDepth, m_editStart,m_editEnd;
	CButton m_BtnPreview, m_BtnMeasure;
	CString uStart, uEnd, pointCount, depth;

	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnBnPreview();
	afx_msg void OnBnMeasure();
	afx_msg void OnBnClickedCancel();

	void SetSelectItem(CString str);
};
