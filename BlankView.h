#pragma once
#include <afxwin.h>
class BlankView :
    public CView
{
protected:
    DECLARE_DYNCREATE(BlankView);
    virtual void OnDraw(CDC* /*pDC*/);
};

