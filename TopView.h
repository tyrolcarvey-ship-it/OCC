#pragma once
#include <afxwin.h>
class TopView :
    public CView
{
protected:
    CStl3DLasetDoc* GetDocument() const;
    DECLARE_DYNCREATE(TopView);
    afx_msg void OnButtonLasso();
    afx_msg void OnButtonSquare();
    afx_msg void OnButtonPolygon();
    afx_msg void OnButtonCircle();
    afx_msg void OnButtonAnnular();
    afx_msg void OnButtonReverse();
    afx_msg void OnButtonUncheck();
    afx_msg void OnButtonDelete();
    void Delete_CutArea();
public:

	CGreenBtn m_btnLasso;
	CGreenBtn m_btnRectangle;
	CGreenBtn m_btnPolygon;
	CGreenBtn m_btnInvert;
	CGreenBtn m_btnDeselect;
	CGreenBtn m_btnDelete;
	//CGreenBtn m_btnSave;
    CGreenBtn m_btnCircle;
    CGreenBtn m_btnAnnular;

    DECLARE_MESSAGE_MAP()
        afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    virtual void OnDraw(CDC* /*pDC*/);

private:
	void BtnCreate();
	void ReSize();
};

