#pragma once
#include "afxdialogex.h"

// MeasurePlnDlg 对话框

class MeasurePlnDlg : public CDialogEx
{
	DECLARE_DYNAMIC(MeasurePlnDlg)

public:
	MeasurePlnDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~MeasurePlnDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MEASUREPLN };
#endif

protected:
	CFont m_font;
	CStatic m_objName, m_reference, m_uCount, m_vCount, m_uStart, m_uEnd, m_vStart, m_vEnd;
	CComboBox m_comboReference;
	CEdit m_editName, m_editUCount, m_editVCount, m_editUStart, m_editVStart, m_editUEnd, m_editVEnd;
	CButton m_BtnPreview, m_BtnMeasure;
	CString uCount, vCount, uStart, vStart, uEnd, vEnd;

	CStatic m_count, m_offset, m_start, m_end, m_startDir;
	CEdit m_editCount, m_editOffset, m_editStart, m_editEnd;
	CString pointCount, offsetDis, startAngle, endAngle;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_comboStartDir;
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	afx_msg void OnBnPreview();
	afx_msg void OnBnMeasure();
	afx_msg void OnReferenceChange();
	afx_msg void OnBnClickedCancel();

	void SetSelectItem(int index);
	void SwitchToReference();
	void SwitchToUV();
	void SetOccIndex(int index);
};
