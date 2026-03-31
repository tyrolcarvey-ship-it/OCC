////////////位图对象头文件
#pragma once
#include "Stl3DLaset.h"
#include "figureobj.h"

class CDxfObj :
	public CFigureObj
{	
protected:
	DECLARE_SERIAL(CDxfObj);
	CDxfObj(void);

public:

//下面是构造/析构函数

	CDxfObj(const CRect& position);
	 ~CDxfObj(void);

//下面是实现函数

	//绘制矩形图元
	 void Draw(CStl3DLasetView* pView, CDC* pDC);
	 bool GetCurve(CStl3DLasetView* pView, CDC* pDC,CRect rect);
	//系列化矩形图元
	 void Serialize(CArchive& ar);

//下面是操作函数
	
	//点point到直线nStartPt,nEndPt之间的距离
	double PointToLine(CPoint nStartPt,CPoint nEndPt, CPoint pt);
	//图元被选择判断
	 BOOL IsSelected(CStl3DLasetView* pView, const CPoint& point);
	
	//手柄操作函数
	 int GetHandleCount();
	 CPoint GetHandle(CStl3DLasetView* pView, int nHandle);
	 void MoveHandleTo(int nHandle, CPoint point, CStl3DLasetView* pView = NULL);
	 void MoveTo( CPoint delta, CStl3DLasetView* pView);
	 void MoveTo( int x,int y, CStl3DLasetView* pView);

//下面是属性成员变量
private:
	//矩形坐标点
	double m_LeftX, m_LeftY, m_RightX, m_RightY;
	bool xcbz;
    CString m_BITMAPFILE1;
	CString m_strIndex;
	static int m_lastIndex;
	void InitObj(void);

public:
	//设定坐标点
	void SetPoint(int ptNumber, double x, double y);
	void GetPoint(int ptNumber, double& x, double& y);
	 CRect CalcBounds(CStl3DLasetView* pView);

	//区分直线图元和矩形图元类别的变量
	//enum Shape { lineshape,rectshape};
	//Shape m_nShape;
protected:

public:


//属性	
protected:
	int m_nPoly;			//多边形条数
	int m_nPoints;		//多边形点的个数
	int m_nPointNum;		//点的总个数

	CPoint* m_floatpoints;		//多边形世界坐标点集
	CPoint* m_lineT;			//多边形的线型集
	int m_topX;//X最小值
	int m_topY;//Y最小值
	int m_bottomX;//X最大值
	int m_bottomY;//Y最大值

public:
	//线型范围

private:
	void Serialize1(CArchive& ar);

//下面是实现函数
public:
	//绘制矩形图元
     BOOL ReadImageFromFile(LPCTSTR lpszFileName);
	void InsertList(void);
	void DelObjItem(int i);
	CString GetObjStr();

	//计算多边形图元的边界
	void AddPoint(const int pointx,const int pointy);
	void AddLine(const int lineType);
	BOOL BestBlt(CDC *pMpDc, CRect ClientRect);
	//modify
	CPoint m_Max1,m_Max2;
};
