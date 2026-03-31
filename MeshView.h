#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
class MeshView
	:public CView
{
protected:
	DECLARE_DYNCREATE(MeshView);
	virtual void OnDraw(CDC* /*pDC*/);

	CEdit m_editangle; CEdit m_editdeflection;
	CStatic Angle; CStatic Deflection; CStatic Relative; CStatic InternalVerticesMode;
	CString angle_data; CString deflection_data;CComboBox m_cbxRelative;CComboBox m_cbxMode;
	CSpinButtonCtrl m_SpinAngle; CSpinButtonCtrl m_SpinDeflection;
public:
	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	virtual void DoDataExchange(CDataExchange* pDX);
};

