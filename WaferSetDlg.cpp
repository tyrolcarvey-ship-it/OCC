// WaferSetDlg.cpp: 实现文件
//

#include "pch.h"
#include "afxdialogex.h"
#include "WaferSetDlg.h"
#include "resource.h"
#include "MainFrm.h"
#include "path.h"
#include <string>

// WaferSetDlg 对话框

IMPLEMENT_DYNAMIC(WaferSetDlg, CDialogEx)

WaferSetDlg::WaferSetDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_DIALOG6, pParent)
{

}

WaferSetDlg::~WaferSetDlg()
{
}

void WaferSetDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_EDIT_PDF_PATH, m_EditPath);
    DDX_Control(pDX, IDC_EDIT_R1, m_EditR1);
    DDX_Control(pDX, IDC_EDIT_R2, m_EditR2);
    DDX_Control(pDX, IDC_CHECK1, m_ChkAutoPDF);
    DDX_Control(pDX, IDC_CHECK2, mChkIfOutFilter);
    DDX_Control(pDX, IDC_EDIT_SEARCH_RADIUS, m_EditSR);
    DDX_Control(pDX, IDC_EDIT_MIN_NEIGHBORS, m_EditNeighbors);
    DDX_Control(pDX, IDC_EDIT_MIN_ZTHRESHOLD, m_EditZThd);
}


BEGIN_MESSAGE_MAP(WaferSetDlg, CDialogEx)
    ON_BN_CLICKED(IDC_CHECK1, &WaferSetDlg::OnBnClickedCheckEnable)
    ON_BN_CLICKED(IDOK, &WaferSetDlg::OnBnClickedOk)
    ON_BN_CLICKED(IDCANCEL, &WaferSetDlg::OnBnClickedCancel)
    ON_BN_CLICKED(IDC_BTN_SELECT, &WaferSetDlg::OnBnClickedBtnSelect)
    ON_BN_CLICKED(IDC_CHECK2, &WaferSetDlg::OnBnClickedIfOutFilter)
END_MESSAGE_MAP()




// WaferSetDlg 消息处理程序

void WaferSetDlg::OnBnClickedCheckEnable()
{
    // TODO: 在此添加控件通知处理程序代码
}

void WaferSetDlg::OnBnClickedOk()
{
    // TODO: 在此添加控件通知处理程序代码
    m_IfAutoCreatePDF = m_ChkAutoPDF.GetCheck();
    m_IfOutFilter = mChkIfOutFilter.GetCheck();
    m_EditPath.GetWindowText(m_PDFSavePath);
    m_EditR1.GetWindowText(m_InnerRadius);
    m_EditR2.GetWindowText(m_OuterRadius);
    m_EditSR.GetWindowText(m_SearchRadius);
    m_EditNeighbors.GetWindowText(m_MinNeighbors);
    m_EditZThd.GetWindowText(m_ZThd);
    float InnerR = _ttof(m_InnerRadius);
    float OuterR = _ttof(m_OuterRadius);
    if (OuterR < InnerR)
    {
        AfxMessageBox(_T("外环半径不能小于内环半径"));
        return;
    }

    if (m_SearchRadius.IsEmpty() || _ttof(m_SearchRadius) <= 0)
    {
        AfxMessageBox(_T("搜索半径非法"));
        return;
    }

    if (m_MinNeighbors.IsEmpty() || _ttoi(m_MinNeighbors) <= 0)
    {
        AfxMessageBox(_T("最小邻居数非法"));
        return;
    }

    if (m_ZThd.IsEmpty() || _ttof(m_ZThd) <= 0.0)
    {
        AfxMessageBox(_T("Z差异阈值非法"));
        return;
    }

    if (m_PDFSavePath.IsEmpty())
    {
        AfxMessageBox(_T("请设置测量结果保存路径"));
        return;
    }

    CString iniPath = (GetAppPath() + _T("dbset.ini")).c_str();
    ::WritePrivateProfileString(_T("PDFSet"), _T("InnerRadius"), m_InnerRadius, iniPath);
    ::WritePrivateProfileString(_T("PDFSet"), _T("OuterRadius"), m_OuterRadius, iniPath);
    ::WritePrivateProfileString(_T("PDFSet"), _T("IfOutFilter"), std::to_string(m_IfOutFilter).c_str(), iniPath);

    ::WritePrivateProfileString(_T("PDFSet"), _T("SearchRadius"), m_SearchRadius, iniPath);
    ::WritePrivateProfileString(_T("PDFSet"), _T("MinNeighbors"), m_MinNeighbors, iniPath);
    ::WritePrivateProfileString(_T("PDFSet"), _T("ZThreshold"), m_ZThd, iniPath);

    CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
    if (pMainFrame == nullptr) {
        AfxMessageBox(_T("主框架未找到！"));
        return;
    }

    CStl3DLasetDoc* pDoc = pMainFrame->GetDocument();
  /*  pDoc->SetPDFPath(m_PDFSavePath);
    pDoc->SetAutoPDFFlag(m_IfAutoCreatePDF);*/
    CDialogEx::OnOK();
}

void WaferSetDlg::OnBnClickedCancel()
{
    // TODO: 在此添加控件通知处理程序代码
    CDialogEx::OnCancel();
}

void WaferSetDlg::OnBnClickedBtnSelect()
{
    // TODO: 在此添加控件通知处理程序代码
    TCHAR szPath[MAX_PATH] = { 0 };
    BROWSEINFO bi = { 0 };
    bi.hwndOwner = m_hWnd;  // 父窗口句柄
    bi.lpszTitle = _T("选择报告保存目录（仅需选择一次）");  // 对话框标题
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;  // 只允许选择文件系统目录

    // 3. 显示文件夹选择对话框
    LPITEMIDLIST pidl = SHBrowseForFolder(&bi);
    if (pidl != NULL)
    {
        // 4. 将选择的目录转换为字符串路径
        if (SHGetPathFromIDList(pidl, szPath))
        {
            m_PDFSavePath = szPath;
            // 去除路径末尾可能存在的反斜杠
            if (m_PDFSavePath.Right(1) == _T("\\"))
            {
                m_PDFSavePath.TrimRight(_T("\\"));
            }

            m_EditPath.SetWindowTextA(m_PDFSavePath);
            // 			CStl3DLasetDoc* pDoc = GetDocument();
            // 			pDoc->SetPDFPath(m_strReportSavePath);		
        }
        // 释放内存
        CoTaskMemFree(pidl);
    }
}

BOOL WaferSetDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // TODO:  在此添加额外的初始化
    CString iniPath = (GetAppPath() + _T("dbset.ini")).c_str();
    m_IfAutoCreatePDF = _ttoi(GetSet(_T("PDFSet"), _T("IfAutoCreateaPDF"), _T("0"), iniPath));
    m_IfOutFilter = _ttoi(GetSet(_T("PDFSet"), _T("IfOutFilter"), _T("0"), iniPath));
    m_PDFSavePath = GetSet(_T("PDFSet"), _T("PDFSavePath"), _T("0"), iniPath);
    m_InnerRadius = GetSet(_T("PDFSet"), _T("InnerRadius"), _T("5"), iniPath);
    m_OuterRadius = GetSet(_T("PDFSet"), _T("OuterRadius"), _T("7.5"), iniPath);
    m_SearchRadius = GetSet(_T("PDFSet"), _T("SearchRadius"), _T("3.5"), iniPath);
    m_MinNeighbors = GetSet(_T("PDFSet"), _T("MinNeighbors"), _T("3"), iniPath);
    m_ZThd = GetSet(_T("PDFSet"), _T("ZThreshold"), _T("0.002"), iniPath);

    m_EditPath.SetWindowText(m_PDFSavePath);
    m_ChkAutoPDF.SetCheck(m_IfAutoCreatePDF);
    mChkIfOutFilter.SetCheck(m_IfOutFilter);
    m_EditR1.SetWindowText(m_InnerRadius);
    m_EditR2.SetWindowText(m_OuterRadius);
    m_EditSR.SetWindowText(m_SearchRadius);
    m_EditNeighbors.SetWindowText(m_MinNeighbors);
    m_EditZThd.SetWindowText(m_ZThd);

    return TRUE;  // return TRUE unless you set the focus to a control
    // 异常: OCX 属性页应返回 FALSE
}

void WaferSetDlg::OnBnClickedIfOutFilter()
{
    // TODO: 在此添加控件通知处理程序代码
}
