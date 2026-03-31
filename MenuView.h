#pragma once
#include <afxwin.h>
class MenuView :
    public CView
{
public:
    DECLARE_MESSAGE_MAP()
        afx_msg void OnFileOpen();
};

