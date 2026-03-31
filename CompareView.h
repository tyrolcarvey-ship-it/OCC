#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
class CompareView :
    public CView
{
protected:
    DECLARE_DYNCREATE(CompareView);
public:
    CGreenBtn m_btnModelChange;
    CGreenBtn m_btnBestfit;
    CGreenBtn m_btnDatumfit;
    DECLARE_MESSAGE_MAP()
        afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    virtual void OnDraw(CDC* /*pDC*/);
private:
	void BtnCreate();
	void ReSize();
};

