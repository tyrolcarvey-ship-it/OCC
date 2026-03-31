//#include "pch.h"
#include "stdafx.h"
#include "MeshView.h"

enum MeshFuncID {
	ID_ANGLE = 134, ID_DEFLECTION, ID_RELATIVE, ID_VERTICESMODE,
	ID_COMBOX_RELATIVE, ID_COMBOX_VERTICESMODE,
	ID_SPIN_ANGLE, ID_SPIN_DEFLECTION, ID_EDIT_ANGLE, ID_EDIT_DEFLECTION
};

IMPLEMENT_DYNCREATE(MeshView, CView)

void MeshView::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}
BEGIN_MESSAGE_MAP(MeshView, CView)
	ON_WM_CREATE()
END_MESSAGE_MAP()


int MeshView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码

	return 0;
}


void MeshView::DoDataExchange(CDataExchange* pDX)
{
	// TODO: 在此添加专用代码和/或调用基类
	DDX_Text(pDX, ID_EDIT_ANGLE, angle_data);
	CView::DoDataExchange(pDX);
}
