#pragma once
#include "afxdialogex.h"


// MeasureCir 对话框

class MeasureCir : public CDialogEx
{
	DECLARE_DYNAMIC(MeasureCir)

public:
	MeasureCir(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~MeasureCir();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MEASURECIRCLE };
#endif

protected:
	//Handle(AIS_Shape) m_aisShape;
	CFont m_font;
	CStatic m_objName, m_start, m_PointCount, m_depth;
	CComboBox m_comboStart, m_comboDirection, m_comboAngle;
	CEdit m_editName,m_editCount, m_editDepth, m_editAngle;
	CButton m_BtnPreview, m_BtnMeasure;
	CString angle, pointCount, depth;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnBnPreview();
	afx_msg void OnBnMeasure();
	afx_msg void OnBnClickedCancel();

	void SetSelectItem(CString str);
};
