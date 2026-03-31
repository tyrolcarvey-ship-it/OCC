//FigureObj.h 图形元基类声明文档
#pragma once
#include "afx.h"

class CStl3DLasetDoc;
class CStl3DLasetView;

class CFigureObj :
	public CObject
{
protected:
	DECLARE_SERIAL(CFigureObj);
	CFigureObj(void);

public:

//构造函数
	CFigureObj(const CRect& position);
	virtual ~CFigureObj(void);
    int nCount;
//实现函数	
	//序列化
	virtual void Serialize(CArchive& ar);
	//绘制
	virtual void Draw(CStl3DLasetView* pView = NULL, CDC* pDC = NULL);
	virtual void Draw(CRect rect, CDC* pDC = NULL);
	//重新计算图形元外接矩形
	virtual CRect CalcBounds(CStl3DLasetView* pView = NULL);

	virtual int GetHandleCount();
	virtual CPoint GetHandle(CStl3DLasetView* pView, int nHandle);
	virtual CRect GetHandleRect(int nHandleID, CStl3DLasetView* pView);
	enum TrackerState { normal, selected, active };
	void DrawTracker(CStl3DLasetView* pView, CDC* pDC, TrackerState state);
	virtual void SetPoint(int ptNumber, double x, double y);
	virtual void GetPoint(int ptNumber, double& x, double& y);
	virtual void SetPointZ(double z);
	virtual void GetPointZ(double& z);
	virtual bool GetCurve(CStl3DLasetView* pView, CDC* pDC,CRect rect);
	virtual CRect GetEntityRect(CStl3DLasetView* pView);
	virtual void CurveINT(CPoint* val,double x_scale,double y_scale);
	virtual int GetPointData(CPoint* pData,BYTE* pByte);


//操作函数
	void Invalidate();
	virtual void DelObjItem(int i);
	virtual void Remove();
	virtual void AdjustPoint(CStl3DLasetView* pView);
	virtual BOOL Intersects(CStl3DLasetView* pView, const CRect& rect);
	virtual BOOL IsSelected(CStl3DLasetView* pView, const CPoint& point);
	virtual int HitTest(CStl3DLasetView* pView, CPoint point, BOOL bSelected);
	virtual void MoveHandleTo(int nHandle, CPoint point, CStl3DLasetView* pView = NULL);
	virtual void MoveTo( CPoint delta, CStl3DLasetView* pView);
	virtual int GetCount();
	virtual bool GetBrush();
	virtual CPoint Get_Point(int i);
	virtual BYTE Get_Type(int i);

	double PointToPoint(CPoint pt1, CPoint pt2);
 	double m_dWidth;				//线宽
	double m_startAngle;//起始角度
	double m_endAngle;//起始角度
	double* m_locateAngle;//位置角度
	double* m_rotateAngle;//旋转角度
	double m_width;
	double m_height;
	double m_extAngle;
	bool m_bShx;//SHX字体
	LOGFONT m_LogFont;	
   bool mr_RATE;
   bool Pick_out;
   CPoint* point_s;
   BYTE * bytes;
//属性成员
	//图形元边界矩形，以逻辑坐标表示
	CRect m_position;
	CStl3DLasetDoc* m_pDocument;
	CString m_text;

	//设定线的颜色
	virtual void SetLineColor(COLORREF color);
	//设定图形充填颜色
	virtual void SetFillColor(COLORREF color);

	virtual void SetIsBrush(BOOL bBrush){m_bBrush = bBrush;}
	virtual CString GetObjStr(){return "";}
   int m_Layer;
//诊断函数
#ifdef _DEBUG
	void AssertValid();
#endif

//添加成员变量
protected:
	BOOL m_bPen;					//是否拾取了画笔
	LOGPEN m_logpen;				//画笔
	BOOL m_bBrush;					//是否拾取了画刷
	LOGBRUSH m_logbrush;			//画刷	

public:
	virtual void Mark_Output(CStl3DLasetView* pView,CDC* pDC);
};
typedef CTypedPtrList<CObList, CFigureObj*> CFigureObjList;
