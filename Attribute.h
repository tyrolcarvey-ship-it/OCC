#pragma once
#include <afxwin.h>
class Attribute :
    public CView
{
protected:
    DECLARE_DYNCREATE(Attribute);
public:
    virtual void OnDraw(CDC* pDC);
};

