// FenCengDlg.cpp : implementation file
//
//#include "pch.h"
#include "stdafx.h"
#include "Stl3DLaset.h"
#include "FenCengDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFenCengDlg dialog


CFenCengDlg::CFenCengDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFenCengDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFenCengDlg)
	m_hou = 10;
	m_cen = 10;
	m_sel = 0;
	//}}AFX_DATA_INIT


}


void CFenCengDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFenCengDlg)
	DDX_Control(pDX, IDC_EDIT_cen, m_cenCtrl);
	DDX_Control(pDX, IDC_EDIT_hou, m_houCtrl);
	DDX_Text(pDX, IDC_EDIT_hou, m_hou);
	DDV_MinMaxDouble(pDX, m_hou, 1.e-017, 1.e+025);
	DDX_Text(pDX, IDC_EDIT_cen, m_cen);
	DDV_MinMaxInt(pDX, m_cen, 1, 2147483647);
	DDX_Radio(pDX, IDC_RAD_hou, m_sel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFenCengDlg, CDialog)
	//{{AFX_MSG_MAP(CFenCengDlg)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_RAD_cen, OnRADcen)
	ON_BN_CLICKED(IDC_RAD_hou, OnRADhou)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFenCengDlg message handlers

HBRUSH CFenCengDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	if(nCtlColor == CTLCOLOR_EDIT) 
	{
		pDC->SetTextColor(RGB(255,0,0));  
		pDC->SetBkColor(RGB(10,255,55));  
	}


	if(nCtlColor == CTLCOLOR_STATIC  ) 
	{
		pDC->SetTextColor(RGB(0,0,255));  
	//	pDC->SetBkColor(RGB(10,255,55));  
	}
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}

BOOL CFenCengDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_cenCtrl.EnableWindow(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CFenCengDlg::OnRADcen() 
{
	// TODO: Add your control notification handler code here
	m_cenCtrl.EnableWindow(TRUE);
	m_houCtrl.EnableWindow(FALSE);
	UpdateData();

	
}

void CFenCengDlg::OnRADhou() 
{
	// TODO: Add your control notification handler code here
	m_houCtrl.EnableWindow(TRUE);
	m_cenCtrl.EnableWindow(FALSE);
	UpdateData();
}

void CFenCengDlg::OnOK() 
{
	// TODO: Add extra validation here

	UpdateData();
//	UpdateData(FALSE);
	CDialog::OnOK();
}
