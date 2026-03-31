#pragma once
#include "afxdialogex.h"


// CGoodVisionDlg 对话框

class CGoodVisionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CGoodVisionDlg)

public:
	CGoodVisionDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CGoodVisionDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_GOOD_VISION };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);

	void NewProcess();

private:
	void OpenExe(LPCSTR filename);
	void CloseExe();

	HWND m_apphWnd;			//窗口句柄
	SHELLEXECUTEINFO m_ShExecInfo;	//声明结构体

};
