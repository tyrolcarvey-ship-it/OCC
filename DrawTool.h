#pragma once

#ifndef __DRAWTOOL_H__
#define __DRAWTOOL_H__

class CStl3DLasetView;

//交互图形类型
enum DrawShape{
		
        pointTool,
		lineTool,
		hlineTool,			//水平直线
		vlineTool,          //垂直线
		rectTool,
		roundRectTool,
		ellipseTool,
        circleTool,
        tparcTool,
		secarcTool,
		csearcTool,
		polylineTool,
        polygonTool,
        spliteTool,
        textTool,
		BezierTool,
		bmpTool,
		EpsTool,
		pDxfTool,
		barCodeTool,
		pltTool,
		elliPseTool,
		texthxTool,
		selectTool
};


class CDrawTool
{
public:
	CDrawTool(void);
	CDrawTool(DrawShape nDrawShape);
	~CDrawTool(void);

//成员函数
	//重载
	virtual void OnLButtonDown(CStl3DLasetView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CStl3DLasetView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CStl3DLasetView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CStl3DLasetView* pView, UINT nFlags, const CPoint& point);
	virtual void OnRButtonDown(CStl3DLasetView* pView,UINT nFlags, CPoint point);
	virtual void OnRButtonUp(CStl3DLasetView* pView,UINT nFlags, CPoint point);
	
	virtual void CreateObj(CStl3DLasetView* pView, const CPoint& point) = 0;

//属性
	static CDrawTool* FindTool(DrawShape drawShape);

	//鼠标句柄
	DrawShape m_drawShape;
	static DrawShape c_drawShape;
	static CPtrList c_tools;
	CPoint lastPoint, prePoint;	

protected:
	int m_LMouseDownStep;

};

#endif // __DRAWTOOL_H__
