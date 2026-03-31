#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
//#include"..\..\AngleView\CustomizedBtn.h"

class MeasureView :
    public CView
{
protected:
    DECLARE_DYNCREATE(MeasureView);
public:

    CGreenBtn m_btnDistance;
    CGreenBtn m_btnAngle;
    CGreenBtn m_btnRadius;
    CGreenBtn m_btnCancel;

    DECLARE_MESSAGE_MAP()
        afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnButtonDistance();
    afx_msg void OnButtonCancel();
    afx_msg void OnButtonAngle();
    virtual void OnDraw(CDC* /*pDC*/);

private:
	void BtnCreate();
	void ReSize();

};

