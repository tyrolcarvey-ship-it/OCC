#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
class AngleView :
    public CView
{
protected:
    DECLARE_DYNCREATE(AngleView, CView)
    CStl3DLasetDoc* GetDocument() const;
public:
    CGreenBtn m_btnLine;
    CGreenBtn m_btnPlane;
    CGreenBtn m_btnCancel;
    virtual void OnDraw(CDC* /*pDC*/);
    DECLARE_MESSAGE_MAP()
        afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnButtonLine();
    afx_msg void OnButtonPlane();
    afx_msg void OnButtonCancel();
private:
    void BtnCreate();
    void ReSize();
};

