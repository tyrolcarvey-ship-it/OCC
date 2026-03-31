#include "stdafx.h"
#include "CGridSettingsDlg.h"
#include "resource.h"

BEGIN_MESSAGE_MAP(CGridSettingsDlg, CDialogEx)
    ON_BN_CLICKED(IDC_BTN_SHOW, &CGridSettingsDlg::OnBnClickedShow)
    ON_BN_CLICKED(IDC_BTN_HIDE, &CGridSettingsDlg::OnBnClickedHide)
END_MESSAGE_MAP()

void CGridSettingsDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_XLEN, m_lenX);
    DDX_Text(pDX, IDC_EDIT_YLEN, m_lenY);
    DDX_Text(pDX, IDC_EDIT_ZLEN, m_lenZ);
    DDX_Text(pDX, IDC_EDIT_STEP, m_step);
    DDX_CBIndex(pDX, IDC_COMBO_COLOR, m_colorIndex);
}

BOOL CGridSettingsDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    CComboBox* p = (CComboBox*)GetDlgItem(IDC_COMBO_COLOR);
    if (p)
    {
        p->ResetContent();

        int idx = 0;

        idx = p->AddString(_T("黑色"));
        p->SetItemData(idx, 0);

        idx = p->AddString(_T("白色"));
        p->SetItemData(idx, 1);

        idx = p->AddString(_T("红色"));
        p->SetItemData(idx, 2);

        idx = p->AddString(_T("蓝色"));
        p->SetItemData(idx, 3);

        idx = p->AddString(_T("绿色"));
        p->SetItemData(idx, 4);

        int sel = 0;
        for (int i = 0; i < p->GetCount(); ++i)
        {
            if ((int)p->GetItemData(i) == m_colorIndex)
            {
                sel = i;
                break;
            }
        }
        UpdateData(FALSE);
        p->SetCurSel(sel);
    }
    return TRUE;
}


void CGridSettingsDlg::OnBnClickedShow()
{
    if (!UpdateData(TRUE)) return;

    if (m_step <= 0)
    {
        AfxMessageBox(_T("单位必须大于0"), MB_ICONWARNING);
        return;
    }

    CComboBox* p = (CComboBox*)GetDlgItem(IDC_COMBO_COLOR);
    if (p)
    {
        int sel = p->GetCurSel();
        if (sel != CB_ERR)
            m_colorIndex = (int)p->GetItemData(sel);
    }

   EndDialog(IDC_BTN_SHOW);
}


void CGridSettingsDlg::OnBnClickedHide()
{
    EndDialog(IDC_BTN_HIDE);
}
