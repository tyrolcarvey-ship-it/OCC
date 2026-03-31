#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
class ShowView :
	public CView
{
protected:
	DECLARE_DYNCREATE(ShowView);
	glm::vec3 lasttype = { 0.0,0.0,0.0 };
public:

	CGreenBtn m_btnFrontView;
	CGreenBtn m_btnSideView;
	CGreenBtn m_btnVerticalView;

	CStl3DLasetDoc* GetDocument() const;
	//void RotateAction(glm::vec3 axis);
	afx_msg void OnButtonFront();
	afx_msg void OnButtonSide();
	afx_msg void OnButtonUp();
    afx_msg void OnButtonRefresh();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	virtual void OnDraw(CDC* /*pDC*/);
private:
	void BtnCreate();
	void ReSize();
    DECLARE_MESSAGE_MAP()

};

