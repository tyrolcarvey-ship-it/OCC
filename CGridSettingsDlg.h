#pragma once
#include <afxwin.h>
#include "resource.h"

class CGridSettingsDlg : public CDialogEx
{
public:
    enum { IDD = IDD_GRID_SETTINGS };

    CGridSettingsDlg(CWnd* pParent = nullptr) : CDialogEx(IDD, pParent) {}

    double m_lenX = 0.0;
    double m_lenY = 0.0;
    double m_lenZ = 0.0;
    double m_step = 10.0;
    int    m_colorIndex = 0; // 0黑 1白 2红 3蓝 4绿

protected:
    virtual BOOL OnInitDialog() override;
    virtual void DoDataExchange(CDataExchange* pDX) override;

    afx_msg void OnBnClickedShow();
    afx_msg void OnBnClickedHide();

    DECLARE_MESSAGE_MAP()
};
