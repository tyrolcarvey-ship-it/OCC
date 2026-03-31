#pragma once
#include "drawtool.h"
#include "Stl3DLasetdoc.h"

class CDxfObj;
class CStl3DLasetdoc;

class CDxfTool :
	public CDrawTool
{
public:
	CDxfTool(void);
	~CDxfTool(void);
	CDxfTool(DrawShape drawShape);
	virtual void OnLButtonDown(CStl3DLasetView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonUp(CStl3DLasetView* pView, UINT nFlags, const CPoint& point);
	virtual void OnMouseMove(CStl3DLasetView* pView, UINT nFlags, const CPoint& point);
	virtual void OnLButtonDblClk(CStl3DLasetView* pView, UINT nFlags, const CPoint& point);
	virtual void CreateObj(CStl3DLasetView* pView, const CPoint& point);

private:
	CDxfObj* pObj;

public:
	bool GetBitmapFile(/*CDxfObj* pObj,*/CStl3DLasetDoc* pDoc);
};
