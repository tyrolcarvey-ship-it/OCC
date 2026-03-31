#include "stdafx.h"
#include "CMySplitterWnd.h"
//#include "pch.h"

BEGIN_MESSAGE_MAP(CMySplitterWnd, CSplitterWnd)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

CMySplitterWnd::CMySplitterWnd()
{
	m_cxSplitterGap = 5; m_cySplitterGap = 0;
	m_cxSplitter = 1;  m_cySplitter = 0;

	int m_cxBorderShare = 1, m_cyBorderShare = 1;   // space on either side of splitter
	int m_cxBorder = 1, m_cyBorder = 1;
}

void CMySplitterWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	CSplitterWnd::OnLButtonDown(nFlags, point);
}


void CMySplitterWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	CSplitterWnd::OnMouseMove(nFlags, point);
}


void CMySplitterWnd::OnDrawSplitter(CDC* pDC, ESplitType nType, const CRect& rect)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (pDC == NULL)
	{
		RedrawWindow(rect, NULL, RDW_INVALIDATE | RDW_NOCHILDREN);
		return;
	}

	CRect rc = rect;

	switch (nType)
	{
	case   splitBorder:
		//重画分割窗口边界,使之为红色     
		//pDC->Draw3dRect(rc, RGB(255, 0, 0), RGB(255, 0, 0));
		////rc.InflateRect(-CX_BORDER,-CY_BORDER);
		//pDC->Draw3dRect(rc, RGB(0, 0, 0), RGB(0, 0, 0));
		//break;
		return;

	case   splitBox:
		/*pDC->Draw3dRect(rc,RGB(0,0,0),RGB(0,0,0));
		rc.InflateRect(-CX_BORDER,-CY_BORDER);
		pDC->Draw3dRect(rc,RGB(255,255,0),RGB(255,255,0));
		rc.InflateRect(-CX_BORDER,-CY_BORDER);
		pDC->FillSolidRect(rc,RGB(255,255,0));
		pDC->Draw3dRect(rc,RGB(0,0,0),RGB(0,0,0));*/
		//break;
		return;
	case   splitBar:
		//重画分割条，使之为蓝色
		//rc.InflateRect(-5,-5);
		//pDC->FillSolidRect(rc, RGB(0, 0, 255));
		pDC->Draw3dRect(rc,RGB(0,0,0),RGB(0,0,0));
		//break;
		return;
	default:
		//ASSERT(FALSE);
		break;
	}
	CSplitterWnd::OnDrawSplitter(pDC, nType, rect);
}
