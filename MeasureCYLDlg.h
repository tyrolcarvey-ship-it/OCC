#pragma once
#include "afxdialogex.h"


// MeasureCYLDlg 对话框

class MeasureCYLDlg : public CDialogEx
{
	DECLARE_DYNAMIC(MeasureCYLDlg)

public:
	MeasureCYLDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~MeasureCYLDlg();
	CComboBox m_featureCombo
		;  // 添加这行声明
	void LoadFeatureElements(); 
	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MEASURECYL };
#endif

protected:
	CFont m_font;
	CStatic m_objName, m_start, m_startDepth, m_length, m_angle, m_pointCount, m_pathCount;
	CComboBox m_comboDirection, m_comboStart, m_comboEndPos;
	CEdit m_editName, m_editStartDepth, m_editEndDepth, m_editLength, m_editAngle, m_editPointCount, m_editPathCount;
	CButton m_BtnPreview, m_BtnMeasure, m_BtnPreviewq, m_BtnMeasureq;
	CString startDepth, endDepth, angle, pointCount, pathCount;
	CStatic m_areaLabel;
	//CStatic m_areaValue;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	// MeasureCYLDlg.h 中添加
	CStatic m_coordinateTitle;
	CStatic m_xLabel;
	CEdit m_xValue;
	CStatic m_yLabel;
	CEdit m_yValue;
	CStatic m_zLabel;
	CEdit m_zValue;
	//CStatic m_blankView;
	CEdit m_areaValue;  // 将原来的局部变量改为成员变量
	DECLARE_MESSAGE_MAP()
public:
//	virtual BOOL OnInitDialog(); // 正确声明初始化函数
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnBnPreview();
	afx_msg void OnBnMeasure();
	afx_msg void OnBnClickedCancel();
	CWnd m_blankView; // 空白视图控件
	void SetSelectItem(CString str);
	afx_msg void OnBnPreview1();
	afx_msg void OnBnMeasure1();
	//void LoadFeatureElements();
};
