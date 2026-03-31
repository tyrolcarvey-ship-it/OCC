#include "stdafx.h"
#include "InputDialog.h"

IMPLEMENT_DYNAMIC(CInputDialog, CDialogEx)

CInputDialog::CInputDialog(CString strPrompt, CString strTitle, CString strDefault, CWnd* pParent)
    : CDialogEx(IDD_INPUT_DIALOG, pParent)
    , m_strPrompt(strPrompt)
    , m_strDefault(strDefault)
    , m_strInput(_T(""))
{
    m_strTitle = strTitle;
}

CInputDialog::~CInputDialog()
{
}

void CInputDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_EDIT_INPUT, m_editInput);
    DDX_Control(pDX, IDC_PROMPT_TEXT, m_staticPrompt);
    DDX_Text(pDX, IDC_EDIT_INPUT, m_strInput);
}

BEGIN_MESSAGE_MAP(CInputDialog, CDialogEx)
    ON_BN_CLICKED(IDOK, &CInputDialog::OnOK)
END_MESSAGE_MAP()

BOOL CInputDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    SetWindowText(m_strTitle);

    m_staticPrompt.SetWindowText(m_strPrompt);

    if (!m_strDefault.IsEmpty())
    {
        m_editInput.SetWindowText(m_strDefault);
        m_editInput.SetSel(0, -1);
    }

    m_editInput.SetFocus();

    return FALSE;
}

void CInputDialog::OnOK()
{
    UpdateData(TRUE);

    if (m_strInput.IsEmpty())
    {
        AfxMessageBox(_T("请输入有效数值！"), MB_ICONWARNING);
        m_editInput.SetFocus();
        return;
    }

    double dValue = _ttof(m_strInput);
    if (dValue <= 0.0)
    {
        AfxMessageBox(_T("数值必须大于0！"), MB_ICONWARNING);
        m_editInput.SetFocus();
        return;
    }

    CDialogEx::OnOK();
}