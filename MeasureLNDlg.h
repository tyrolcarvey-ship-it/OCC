#pragma once
#include "afxdialogex.h"


// MeasureLNDlg 对话框

class MeasureLNDlg : public CDialogEx
{
	DECLARE_DYNAMIC(MeasureLNDlg)

public:
	MeasureLNDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~MeasureLNDlg();

	CString pointCount, uStart, uEnd, depth, dirX, dirY, dirZ;

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MEASURELN };
#endif

protected:
	CFont m_font;
	CStatic m_objName, m_uStart, m_uEnd, m_direction, m_directionX, m_directionY, m_directionZ, m_Count, m_depth, m_SD, m_ED;
	CEdit m_editName, m_editCount, m_editDepth, m_editSD, m_editED, m_editDirX, m_editDirY, m_editDirZ;
	CButton m_BtnPreview, m_BtnMeasure;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnBnPreview();
	afx_msg void OnBnMeasure();
	afx_msg void OnBnClickedCancel();

	void SetSelectItem(CString str);
};
