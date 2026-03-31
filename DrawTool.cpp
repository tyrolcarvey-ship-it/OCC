#include "pch.h"
#include "StdAfx.h"
#include "drawtool.h"

#include "Stl3DLasetview.h"
//#include "bitmapTool.h"
//#include "BezierTool.h"
#include "DxfTool.h"
//#include "BarCodeTool.h"

//#include "circletool.h"
//#include "arctool.h"

//#include "selecttool.h"

//初始化静态成员变量
DrawShape CDrawTool::c_drawShape = selectTool;
CPtrList CDrawTool::c_tools;

//static CCircleTool circleToolObj(circleTool);
//static CArcTool tparcToolObj(tparcTool);
//static CArcTool secarcToolObj(secarcTool);
//static CDxfTool DxfTool(pDxfTool);
//static CBitMapTool BitMapObj(bmpTool);
//static CBezierTool BezierObjTool(BezierTool);

CDrawTool::CDrawTool(void)
{	
}

CDrawTool::CDrawTool(DrawShape drawShape)
{
	m_LMouseDownStep = 0;
	m_drawShape = drawShape;
	c_tools.AddTail(this);
}

CDrawTool::~CDrawTool(void)
{
}

void CDrawTool::OnLButtonDown(CStl3DLasetView* pView, UINT nFlags, const CPoint& point)
{
	pView->SetCapture();
		
}

void CDrawTool::OnLButtonUp(CStl3DLasetView* pView, UINT nFlags, const CPoint& point)
{		
	ReleaseCapture();
	
}
void CDrawTool::OnRButtonDown(CStl3DLasetView* pView,UINT nFlags, CPoint point)
	{
	pView->SetCapture();
	}
 void CDrawTool:: OnRButtonUp(CStl3DLasetView* pView,UINT nFlags, CPoint point)
	 {
	 }

void CDrawTool::OnMouseMove(CStl3DLasetView* pView, UINT nFlags, const CPoint& point)
{
	prePoint = point;	
}

void CDrawTool::OnLButtonDblClk(CStl3DLasetView* pView, UINT nFlags, const CPoint& point)
{
	lastPoint = point;
	prePoint = point;
}

CDrawTool* CDrawTool::FindTool(DrawShape drawShape)
{
	POSITION pos = c_tools.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawTool* pTool = (CDrawTool*)c_tools.GetNext(pos);
		if (pTool->m_drawShape == drawShape)
			return pTool;
	}

	return NULL;
}
