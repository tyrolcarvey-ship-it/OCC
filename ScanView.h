#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
class ScanView :
    public CView
{
protected:
    DECLARE_DYNCREATE(ScanView);
public:

    CGreenBtn m_btnPCScan;
    CGreenBtn m_btn3DSScan;
    CGreenBtn m_btnMotionCtrl;
    CGreenBtn m_btnRouting;
    CGreenBtn m_btnParamSet;
    CGreenBtn m_btnReset;
    CGreenBtn m_btnImport;
    DECLARE_MESSAGE_MAP()
        afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    virtual void OnDraw(CDC* /*pDC*/);
    
    void BtnCreate();
    void ReSize();
};

