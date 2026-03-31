#pragma once
#include <afxwin.h>
class CRadioButton :
    public CButton
{
public:
    CRadioButton();

protected:
    afx_msg void OnPaint();
    DECLARE_MESSAGE_MAP()

public:
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
};

