#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
class AnalysisView :
    public CView
{
protected:
    DECLARE_DYNCREATE(AnalysisView);
public:
	CGreenBtn m_btnClick;
	CGreenBtn m_btnInterface;
	CGreenBtn m_btnSpectrum;
    DECLARE_MESSAGE_MAP()
        afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    virtual void OnDraw(CDC* /*pDC*/);

private:
	void BtnCreate();
	void ReSize();
};

