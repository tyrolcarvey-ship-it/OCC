//FigureObj.cpp 图形元基类实现文档
//#include "pch.h"
#include "StdAfx.h"
#include "figureobj.h"

#include "Stl3DLasetDoc.h"
#include "Stl3DLasetView.h"


IMPLEMENT_SERIAL(CFigureObj, CObject, 0)

CFigureObj::CFigureObj(void)
{
}

//构造函数
CFigureObj::CFigureObj(const CRect& position)
{
	m_position = position;
	m_pDocument = NULL;
	Pick_out=false;
	m_startAngle = 180;
	m_endAngle = 10;
	m_height = 0;
	m_width = 0;
	m_extAngle = 0;
	m_bPen = TRUE;
	m_logpen.lopnStyle = PS_INSIDEFRAME;
	m_logpen.lopnWidth.x = 1;
	m_logpen.lopnWidth.y = 1;
	m_logpen.lopnColor = RGB(0, 0, 0);
	m_Layer=0;
	mr_RATE=false;
	m_dWidth=0;				//线宽
	m_text = "光大激光打标软件";
	m_bBrush = FALSE;
	m_logbrush.lbStyle = BS_SOLID;
	m_logbrush.lbColor = RGB(192, 192, 192);
	m_logbrush.lbHatch = HS_HORIZONTAL;
	m_LogFont.lfHeight=30;
	m_LogFont.lfWidth=0;
	m_LogFont.lfEscapement=0;
	m_LogFont.lfOrientation=0;
	m_LogFont.lfWeight=FW_NORMAL;
	m_LogFont.lfItalic=FALSE;
	m_LogFont.lfUnderline=FALSE;
	m_LogFont.lfStrikeOut=FALSE;
	m_LogFont.lfCharSet=GB2312_CHARSET;
	m_LogFont.lfOutPrecision=OUT_STROKE_PRECIS;
	m_LogFont.lfClipPrecision=CLIP_STROKE_PRECIS;
	m_LogFont.lfQuality=DRAFT_QUALITY;
	m_LogFont.lfPitchAndFamily=VARIABLE_PITCH|FF_MODERN;
	strcpy(m_LogFont.lfFaceName,"仿宋_GB2312");
	nCount=0;
}

CFigureObj::~CFigureObj(void)
{
}

void CFigureObj::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);

	//if (ar.IsStoring())
	//{
	////	ar << m_position;
	//	ar << (WORD)m_bPen;
	//	ar.Write(&m_logpen, sizeof(LOGPEN));
	//	ar << (WORD)m_bBrush;
	//	ar.Write(&m_logbrush, sizeof(LOGBRUSH));
	//}
	//else
	//{
	//	// get the document back pointer from the archive
	//	m_pDocument = (CStl3DLasetDoc*)ar.m_pDocument;
	//	ASSERT_VALID(m_pDocument);
	//	ASSERT_KINDOF(CStl3DLasetDoc, m_pDocument);

	//	WORD wTemp;
	////	ar >> m_position;
	//	ar >> wTemp; m_bPen = (BOOL)wTemp;
	//	ar.Read(&m_logpen,sizeof(LOGPEN));
	//	ar >> wTemp; m_bBrush = (BOOL)wTemp;
	//	ar.Read(&m_logbrush, sizeof(LOGBRUSH));
	//}
	if (ar.IsStoring())
	{
		ar << m_position << m_dWidth << m_Layer;
	}
	else
	{
		// get the document back pointer from the archive
		m_pDocument = (CStl3DLasetDoc*)ar.m_pDocument;
		ASSERT_VALID(m_pDocument);
		ASSERT_KINDOF(CStl3DLasetDoc, m_pDocument);

		ar >> m_position >> m_dWidth >> m_Layer;
	}

}

#ifdef _DEBUG
void CFigureObj::AssertValid()
{
	
}
#endif

void CFigureObj::Draw(CStl3DLasetView* pView, CDC*)
{
	ASSERT_VALID(this);
}
int CFigureObj::GetPointData(CPoint* pData,BYTE* pByte)
{
	ASSERT_VALID(this);
	return 0;
}

void CFigureObj::Draw(CRect rect, CDC*)
{
	ASSERT_VALID(this);
}

void CFigureObj::SetLineColor(COLORREF color)
{
	ASSERT_VALID(this);

	m_logpen.lopnColor = color;
	Invalidate();
	m_pDocument->SetModifiedFlag();
}

void CFigureObj::SetFillColor(COLORREF color)
{
	ASSERT_VALID(this);

	m_logbrush.lbColor = color;
	Invalidate();
	m_pDocument->SetModifiedFlag();
}

CRect CFigureObj::CalcBounds(CStl3DLasetView* pView)
{
	ASSERT_VALID(this);
	return m_position;
	
}
void CFigureObj::CurveINT(CPoint* val,double x_scale,double y_scale)
{
	ASSERT_VALID(this);
}

void CFigureObj::Invalidate()
{
	ASSERT_VALID(this);
	//m_pDocument->UpdateAllViews(NULL, HINT_UPDATE_DRAWOBJ, this);
}

void CFigureObj::Remove()
{
	delete this;
}

// rect 必须为逻辑坐标
BOOL CFigureObj::Intersects(CStl3DLasetView* pView, const CRect& rect)
{
	ASSERT_VALID(this);

	int nDistance;

	//获得识别精度，识别精度为逻辑坐标
	nDistance = pView->GetDocument()->GetSetectDistance()/2;

	CRect fixed = m_position;
	fixed.NormalizeRect();

	//用识别精度的半值扩展图元边界矩形
	fixed.top=fixed.top - nDistance;
	fixed.bottom=fixed.bottom + nDistance;
	fixed.left=fixed.left - nDistance;
	fixed.right=fixed.right + nDistance;
	
	CRect rectT = rect;
	rectT.NormalizeRect();
	return !(rectT & fixed).IsRectEmpty();
}

BOOL CFigureObj::IsSelected(CStl3DLasetView* pView, const CPoint& point)
{
	return false;	
}

double CFigureObj::PointToPoint(CPoint pt1,CPoint pt2)
{
	double distance;
	distance = sqrt((double)(pt2.x - pt1.x)*(pt2.x - pt1.x)+(pt2.y - pt1.y)*(pt2.y - pt1.y));
	return distance;
}

//返回关键点个数
int CFigureObj::GetHandleCount()
{
	ASSERT_VALID(this);
	return 9;
}

// 返回指定关键点中心逻辑坐标
CPoint CFigureObj::GetHandle(CStl3DLasetView* pView, int nHandle)
{
	ASSERT_VALID(this);
	int x, y, xCenter, yCenter;

	// 图元边界矩形中心坐标
	xCenter = m_position.left + m_position.Width() / 2;
	yCenter = m_position.top + m_position.Height() / 2;

	//每个关键点坐标
	switch (nHandle)
	{
	default:
		ASSERT(FALSE);

	case 1:
		x = m_position.left;
		y = m_position.top;
		break;

	case 2:
		x = xCenter;
		y = m_position.top;
		break;

	case 3:
		x = m_position.right;
		y = m_position.top;
		break;

	case 4:
		x = m_position.right;
		y = yCenter;
		break;

	case 5:
		x = m_position.right;
		y = m_position.bottom;
		break;

	case 6:
		x = xCenter;
		y = m_position.bottom;
		break;

	case 7:
		x = m_position.left;
		y = m_position.bottom;
		break;

	case 8:
		x = m_position.left;
		y = yCenter;
		break;

	case 9:
		x = xCenter;
		y = yCenter;
		break;
	}

	return CPoint(x, y);
}

// 返回关键点手柄矩形逻辑坐标
CRect CFigureObj::GetHandleRect(int nHandleID, CStl3DLasetView* pView)
{
	ASSERT_VALID(this);
	ASSERT(pView != NULL);

	//得到识别精度
	int nDistance;
	nDistance = pView->GetDocument()->GetSetectDistance()/2+1;
	CRect rect;

	//得到手柄中心逻辑坐标
	CPoint point = GetHandle(pView, nHandleID);

	//以识别精度半值扩展手柄矩形
	rect.SetRect(point.x - nDistance, point.y - nDistance, point.x + nDistance, point.y + nDistance);

	return rect;
}

//绘制手柄矩形
void CFigureObj::DrawTracker(CStl3DLasetView* pView, CDC* pDC, TrackerState state)
{
	ASSERT_VALID(this);

	//根据图元的不同状态进行绘制
	switch (state)
	{
	case normal:
		break;

	//图元被拾取
	case selected:
	case active:
		{
			//获得手柄个数
			int nHandleCount = GetHandleCount();

			//遍历所有手柄
			for (int nHandle = 1; nHandle <= nHandleCount; nHandle += 1)
			{
				//手柄中心坐标
				CPoint handle = GetHandle(pView,nHandle);
				CRect rect = GetHandleRect(nHandle, pView);

				//扩展手柄矩形，并绘制
				pDC->PatBlt(handle.x - 2, handle.y -2, 5,5, PATINVERT);
				pDC->PatBlt(rect.left+6, rect.top+6, rect.Width()-10, rect.Height()-10, PATINVERT);
			}
		}
		break;
	}
}

// point为逻辑坐标
int CFigureObj::HitTest(CStl3DLasetView* pView, CPoint point, BOOL bSelected)
{
	ASSERT_VALID(this);
	ASSERT(pView != NULL);

	if (bSelected)
	{
		int nHandleCount = GetHandleCount();
		for (int nHandle = 1; nHandle <= nHandleCount; nHandle += 1)
		{
			// GetHandleRect 返回手柄矩形逻辑坐标
			CRect rc = GetHandleRect(nHandle,pView);
			if (point.x >= rc.left && point.x < rc.right &&
				point.y >= rc.top && point.y < rc.bottom)
				return nHandle;
		}
	}
	else
	{
		if (point.x >= m_position.left && point.x < m_position.right &&
			point.y <= m_position.top && point.y > m_position.bottom)
			return 1;
	}
	return 0;
}

// point 为逻辑坐标
void CFigureObj::MoveHandleTo(int nHandle, CPoint point, CStl3DLasetView* pView)
{
	ASSERT_VALID(this);
}

// delta为逻辑坐标
void CFigureObj::MoveTo(CPoint delta, CStl3DLasetView* pView)
{
	ASSERT_VALID(this);	
	
	m_pDocument->SetModifiedFlag();
}
void CFigureObj::SetPoint(int ptNumber, double x, double y)
{
		ASSERT_VALID(this);	
	
	m_pDocument->SetModifiedFlag();
}
void CFigureObj::GetPoint(int ptNumber, double& x, double& y)
{
		ASSERT_VALID(this);	
	
	m_pDocument->SetModifiedFlag();
}
CRect CFigureObj::GetEntityRect(CStl3DLasetView* pView)
{
   CRect rect;
	ASSERT_VALID(this);	
	
	m_pDocument->SetModifiedFlag();
	return rect;
}
void CFigureObj::SetPointZ( double z)
{
		ASSERT_VALID(this);	
	
	m_pDocument->SetModifiedFlag();
}
void CFigureObj::GetPointZ(double& z)
{
		ASSERT_VALID(this);	
	
	m_pDocument->SetModifiedFlag();
}
bool CFigureObj::GetCurve(CStl3DLasetView* pView, CDC* pDC,CRect rect)
{
		ASSERT_VALID(this);	
	m_pDocument->SetModifiedFlag();
	return false;
}
void CFigureObj::AdjustPoint(CStl3DLasetView* pView)
{
		ASSERT_VALID(this);	
	
	m_pDocument->SetModifiedFlag();
}
int CFigureObj::GetCount()
{
	ASSERT_VALID(this);	
	m_pDocument->SetModifiedFlag();
	return 0;
}
bool CFigureObj::GetBrush()
{
	ASSERT_VALID(this);	
	m_pDocument->SetModifiedFlag();
	return m_bBrush;
}

//
CPoint CFigureObj:: Get_Point(int i)
 {
	  
	ASSERT_VALID(this);	
	m_pDocument->SetModifiedFlag();
	return CPoint(0,0);
 }
void CFigureObj:: DelObjItem(int i)
{
	ASSERT_VALID(this);	
	m_pDocument->SetModifiedFlag();
}
BYTE CFigureObj:: Get_Type(int i)
{
	BYTE byte=PT_MOVETO;
	ASSERT_VALID(this);	
	m_pDocument->SetModifiedFlag();
	return byte;
}

void CFigureObj::Mark_Output(CStl3DLasetView* pView,CDC* pDC)
{
	ASSERT_VALID(this);	
	//m_pDocument->SetModifiedFlag();
}
