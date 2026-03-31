#if !defined(AFX_FENCENGDLG_H__9AF67397_C5B0_4937_964E_3DFC3CD3EABA__INCLUDED_)
#define AFX_FENCENGDLG_H__9AF67397_C5B0_4937_964E_3DFC3CD3EABA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FenCengDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFenCengDlg dialog

class CFenCengDlg : public CDialog
{
// Construction
public:
	CFenCengDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CFenCengDlg)
	enum { IDD = IDD_FENCEN };
	CEdit	m_cenCtrl;
	CEdit	m_houCtrl;
	double	m_hou;
	int		m_cen;
	int		m_sel;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFenCengDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CFenCengDlg)
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnRADcen();
	afx_msg void OnRADhou();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FENCENGDLG_H__9AF67397_C5B0_4937_964E_3DFC3CD3EABA__INCLUDED_)
