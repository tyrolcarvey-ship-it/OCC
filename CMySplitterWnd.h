#pragma once
#include <afxext.h>
class CMySplitterWnd :
     public CSplitterWnd
{
public:
    CMySplitterWnd();
    DECLARE_MESSAGE_MAP()
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    virtual void OnDrawSplitter(CDC* pDC, ESplitType nType, const CRect& rect);
};

