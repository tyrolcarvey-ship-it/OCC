////////////位图对象实现文件
#include "pch.h"
#include "StdAfx.h"
#include "DxfObj.h"
#include "Stl3DLaset.h"
#include "MainFrm.h"

#include "Stl3DLasetview.h"
#include "Stl3DLasetdoc.h"
#include "DrawDXF.h"


//#define XW 10  //分辨率 5点/mm

int CDxfObj::m_lastIndex;

IMPLEMENT_SERIAL(CDxfObj, CFigureObj, 0)

CDxfObj::CDxfObj(void)
{
	InitObj();
	m_lastIndex++;
	m_strIndex.Format(_T("矢量图%d"), m_lastIndex);
}

CDxfObj::~CDxfObj(void)
{
	if(m_floatpoints != NULL)
	{
		delete[] m_floatpoints;
	}
	if(m_lineT != NULL)
	{
		delete[] m_lineT;
	}
}

CDxfObj::CDxfObj(const CRect& position)
		: CFigureObj(position)
{
	ASSERT_VALID(this);
	InitObj();
	//m_lastIndex++;
	//m_strIndex.Format(_T("矢量图%d"), m_lastIndex);
}

void CDxfObj::InitObj()
{
	m_nPoly=0;			//多边形条数
	m_nPoints=0;		//多边形点的个数
	m_nPointNum=0;		//点的总个数

	m_floatpoints=NULL;		//多边形世界坐标点集
	m_lineT=NULL;			//多边形的线型和点个数

	m_topX=SCREEN_SIZE;
	m_topY=SCREEN_SIZE;
	m_bottomX=-SCREEN_SIZE;
	m_bottomY=-SCREEN_SIZE;

	m_LeftX = 0.0;
	m_LeftY = 0.0;
	m_RightX = 0.0;
	m_RightY = 0.0;
	m_lastIndex++;
	m_strIndex.Format(_T("矢量图%d"), m_lastIndex);

}

void CDxfObj::Draw(CStl3DLasetView* pView, CDC* pDC)
{
	ASSERT_VALID(this);
	CStl3DLasetDoc* pDoc=pView->GetDocument();
	CMainFrame* pFrame =  (CMainFrame*) AfxGetMainWnd();//获得主框架

	//创建画刷
	CBrush __BRUSH;
	if (!__BRUSH.CreateSolidBrush(pDoc->m_LAYERS[m_Layer].m_color))
		return;
	//创建画笔
	CPen __PEN;
	if (!__PEN.CreatePen(PS_SOLID,1,pDoc->m_LAYERS[m_Layer].m_color))
		return;

	CBrush* pOLDBRUSH;
	CPen* pOLD_PEN;

	pOLDBRUSH = pDC->SelectObject(&__BRUSH);
	pOLD_PEN = pDC->SelectObject(&__PEN);

	//把世界坐标转化为逻辑坐标
	CRect rect=CalcBounds(pView);;
    BestBlt (pDC, rect);
	if(pDoc->m_bCheck1)
	{
	pDC->SetTextColor(RGB(255,0,0));
	CString LL;int ll;
	LL.Format("%3.2f",(m_RightX-m_LeftX)/10);
	ll=LL.GetLength();
	pDC->TextOut(rect.left+(rect.right-rect.left-(ll*10))/2,rect.top-10,LL);
	LL.Format("%3.2f",(m_LeftY-m_RightY)/10);
	ll=LL.GetLength();
	pDC->TextOut(rect.left-15,rect.top-(rect.top-rect.bottom)/2,LL);
	LL.Format("%3.2f : %3.2f",m_LeftX/10,m_LeftY/10);
	pDC->TextOut(rect.left+20,rect.top+10,LL);
	LL.Format("%3.2f : %3.2f",m_RightX/10,m_RightY/10);
	pDC->TextOut(rect.right-120,rect.bottom-30,LL);
	}
	pDC->SelectObject(pOLDBRUSH);
	pDC->SelectObject(pOLD_PEN);
	__BRUSH.DeleteObject();
	__PEN.DeleteObject();
}
bool CDxfObj::GetCurve(CStl3DLasetView* pView, CDC* pDC,CRect rect)
{
	ASSERT_VALID(this);
	CStl3DLasetDoc* pDoc=pView->GetDocument();
	//把世界坐标转化为逻辑坐标
	//CRect rect=CalcBounds(pView);;
    BestBlt (pDC, rect);
	return true;
}

void CDxfObj::Serialize(CArchive& ar)
{
	ASSERT_VALID(this);

	//调用基类串行化
	CFigureObj::Serialize(ar);

	if (ar.IsStoring())
	{
		ar << m_LeftX << m_LeftY << m_RightX << m_RightY;
	}
	else
	{
		ar >> m_LeftX >> m_LeftY >> m_RightX >> m_RightY;
	}
	Serialize1(ar);
}

//设定直线端点坐标，为世界坐标
void CDxfObj::SetPoint(int ptNumber, double x, double y)
{
	ASSERT(ptNumber <=2);
	switch(ptNumber)
	{
	case 1:
		m_LeftX = x;
		m_LeftY = y;
		break;
	case 2:
		m_RightX = x;
		m_RightY = y;
		break;            
	}		
}

//返回直线端点的世界坐标
void CDxfObj::GetPoint(int ptNumber, double& x, double& y)
{
	ASSERT(ptNumber <=2);
	switch(ptNumber)
	{
	case 1:
		x = m_LeftX;
		y = m_LeftY;
		break;
	case 2:
		x = m_RightX;
		y = m_RightY;
		break;
	}
}

//计算外接矩形，以逻辑坐标表示
CRect CDxfObj::CalcBounds(CStl3DLasetView* pView)
{
	CRect rect;
	CPoint ltPoint, rbPoint;

	pView->WorldToClient(ltPoint,m_LeftX,m_LeftY);
	pView->WorldToClient(rbPoint,m_RightX,m_RightY);

	rect.TopLeft() = ltPoint;
	rect.BottomRight() = rbPoint;	

	m_position = rect;

	return rect;
}

double CDxfObj::PointToLine(CPoint nStartPt,CPoint nEndPt, CPoint pt)
{
	int A,B,C;
	double distance;

	//计算直线参数
	A = nStartPt.y - nEndPt.y;
	B = nEndPt.x - nStartPt.x;
	C = nStartPt.x*nEndPt.y - nEndPt.x*nStartPt.y;

	//计算点到直线距离
	distance = (A*pt.x + B*pt.y + C)*(A*pt.x + B*pt.y + C)/(A*A + B*B);
	distance = sqrt(distance);
	return distance;
}

BOOL CDxfObj::IsSelected(CStl3DLasetView* pView, const CPoint& point)
{
	return true;	
}

//返回手柄个数
int CDxfObj::GetHandleCount()
{
	ASSERT_VALID(this);

	//如果图元类型为直线，手柄个数为3个
	//否则图元为矩形，手柄个数调用基类成员函数得到
	return 	CFigureObj::GetHandleCount() ;
}

// 返回手柄中心逻辑坐标
CPoint CDxfObj::GetHandle(CStl3DLasetView* pView, int nHandle)
{
	ASSERT_VALID(this);

	//调整手柄号后调用基类成员函数

	return CFigureObj::GetHandle(pView, nHandle);
}

// point 为逻辑坐标
void CDxfObj::MoveHandleTo(int nHandle, CPoint point, CStl3DLasetView* pView)
{
	ASSERT_VALID(this);

	//把鼠标逻辑坐标转化为世界坐标
	double pointx,pointy,pointxy;float b;
	double temp,point11;
	double temp1,point22;
	pView->ClientToWorld(point,pointx,pointy);

	switch (nHandle)
	{
	default:
		ASSERT(FALSE);

	case 1:
		//SetPoint(1,pointx,pointy);		
		temp=(m_RightY-m_LeftY)/(m_LeftX-m_RightX);
        temp=(m_RightX-pointx)*temp;
		point11=m_RightY+temp;
		SetPoint(1,pointx,point11);		
		break;

	case 2:
		SetPoint(1,m_LeftX,pointy);		
		break;

	case 3:
		//SetPoint(1,m_LeftX,pointy);
		//SetPoint(2,pointx,m_RightY);		
		temp=(m_RightX-m_LeftX)/(m_RightY-m_LeftY);
		temp=(pointy-m_LeftY)*temp;
		point11=m_LeftX+temp;
		SetPoint(1,point11,pointy);		
		break;

	case 4:
		if(mr_RATE)
		{
		b=(m_RightY-m_LeftY)/(m_LeftX-m_RightX);
        b=(m_RightX-pointx)*b;
		pointxy=m_RightY+b;
		SetPoint(2,pointx,pointxy);		
		}else
		SetPoint(2,pointx,m_RightY);		
		break;

	case 5:
		//SetPoint(2,pointx,pointy);		
		temp=(m_RightY-m_LeftY)/(m_LeftX-m_RightX);
        temp=(m_RightX-pointx)*temp;
		point11=m_RightY+temp;
		SetPoint(2,pointx,point11);	
		break;

	case 6:
		if(mr_RATE)
		{
		b=(m_LeftX-m_RightX)/(m_RightY-m_LeftY);
        b=(m_RightY-pointy)*b;
		pointxy=m_RightX+b;
		SetPoint(2,pointxy,pointy);		
		}else
		SetPoint(2,m_RightX,pointy);		
		break;

	case 7:
		//SetPoint(1,pointx,m_LeftY);
		//SetPoint(2,m_RightX,pointy);		
		temp=(m_RightX-m_LeftX)/(m_RightY-m_LeftY);
		temp=(pointy-m_LeftY)*temp;
		point11=m_LeftX+temp;
		SetPoint(2,point11,pointy);		
		break;

	case 8:
		SetPoint(1,pointx,m_LeftY);		
		break;

	case 9:
		break;
	}

	//重新计算边界矩形
	CalcBounds(pView);
	//修改文档标志	
	m_pDocument->SetModifiedFlag();
}

// delta为逻辑坐标
void CDxfObj::MoveTo(CPoint delta, CStl3DLasetView* pView)
{
	ASSERT_VALID(this);	
	//把delta转化为世界坐标
	double pointx,pointy;
	pointx = pView->ClientToWorld(delta.x);
	pointy = -pView->ClientToWorld(delta.y);
	//修改矩形两顶点坐标
	m_LeftX = m_LeftX + pointx;
	m_LeftY = m_LeftY + pointy;
    m_RightX = m_RightX + pointx;
	m_RightY = m_RightY + pointy;
	//重新计算边界矩形
	CalcBounds(pView);
	//修改文档标志	
	m_pDocument->SetModifiedFlag();
}

void CDxfObj::MoveTo(int x,int y, CStl3DLasetView* pView)
{
	ASSERT_VALID(this);	
	double pointx,pointy;
 	pointx = pView->ClientToWorld(x);
	pointy = -pView->ClientToWorld(y);
	m_RightX = m_RightX + pointx;
	m_RightY = m_RightY + pointy;
	//重新计算边界矩形
	CalcBounds(pView);
	//修改文档标志	
	m_pDocument->SetModifiedFlag();
}
//添加新对象,向右视加入列表
///////////////////////////////////////////////////////////////////////////////////////////////////////////////
//PLT图操作
///////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CDxfObj::Serialize1(CArchive& ar)
{
	if( ar.IsStoring() )
	{
		ar << m_nPoly << m_nPointNum << m_topX << m_topY << m_bottomX << m_bottomY;
		ar.Write (m_lineT,sizeof(CPoint)*m_nPoly);
		ar.Write (m_floatpoints,sizeof(CPoint)*m_nPointNum);
	}
	else
	{
		ar >> m_nPoly >> m_nPointNum >> m_topX >> m_topY >> m_bottomX >> m_bottomY;
		m_lineT = new CPoint[m_nPoly];
		TRY	
		{
			ar.Read(m_lineT, sizeof(CPoint)*m_nPoly); 
		}
		CATCH(CFileException, e)
		{
			AfxMessageBox("读文件错误");
			THROW_LAST();
		}
		END_CATCH

		m_floatpoints = new CPoint[m_nPointNum];
		TRY	
		{
			ar.Read(m_floatpoints, sizeof(CPoint)*m_nPointNum); 
		}
		CATCH(CFileException, e)
		{
			AfxMessageBox("读文件错误");
			THROW_LAST();
		}
		END_CATCH
	InsertList();
	}
}
//添加多边形节点
void CDxfObj::AddPoint(const int pointx,const int pointy)
{
	ASSERT_VALID(this);

	m_floatpoints[m_nPointNum].x  = pointx;
	m_floatpoints[m_nPointNum].y  = pointy;
	m_nPointNum ++;
	m_lineT[m_nPoly-1].y += 1;
	if (m_topX > pointx)	m_topX = pointx;
	if (m_topY > pointy)	m_topY = pointy;
	if (m_bottomX < pointx)	m_bottomX = pointx;
	if (m_bottomY < pointy)	m_bottomY = pointy;
	//modify
	m_Max1.x = m_topX;
	m_Max1.y = m_topY;
	m_Max2.x = m_bottomX;
	m_Max2.y = m_bottomY;
}

void CDxfObj::InsertList(void)
{
	CMainFrame* pFrame =  (CMainFrame*) AfxGetMainWnd();//获得主框架
	pFrame->m_DlgBar.GetObj(m_strIndex);
}

void CDxfObj::DelObjItem(int i)
{
	CMainFrame* pFrame =  (CMainFrame*) AfxGetMainWnd();//获得主框架
	pFrame->m_DlgBar.m_List.GetSelectedCount();
	LVFINDINFO info;int nIndex;
	info.flags = LVFI_PARTIAL|LVFI_STRING;
	CString kl;
	kl=m_strIndex.Right(1);
	info.psz = m_strIndex;//lpszmyString;
	while ((nIndex=pFrame->m_DlgBar.m_List.FindItem(&info)) != -1)
	{
	pFrame->m_DlgBar.m_List.DeleteItem(nIndex);
	}
}

CString CDxfObj::GetObjStr()
{
	return m_strIndex;
}
//添加多边形节点
void CDxfObj::AddLine(const int lineType)
{
	ASSERT_VALID(this);

	//添加线型和点数m_nPoly
	m_lineT[m_nPoly].x = lineType;
	m_lineT[m_nPoly].y = 0;
	m_nPoly++;
}

//***********************************************************
//           读图像文件 
//***********************************************************
BOOL CDxfObj::ReadImageFromFile(LPCTSTR lpszFileName)
{
 //   CFile * pReadFile;
 //   TRY {  pReadFile = new CFile( lpszFileName, CFile::modeRead | CFile::shareCompat); }
 //   CATCH( CFileException, e )
 //   {
	//	return false;
 //   }
 //   END_CATCH

	//if( pReadFile == NULL || pReadFile->GetLength( )<54)
	//{
	//	AfxMessageBox("文件类指针或文件格式错误!!!");        
	//	if( pReadFile != NULL )
	//	{
	//		pReadFile->Close(); delete pReadFile;  pReadFile = NULL;
	//	}
	//	return false;
	//}
	//else
	//{
	//	m_floatpoints = new CPoint[pReadFile->GetLength( )/2];
	//	m_lineT = new CPoint[pReadFile->GetLength( )/4];

	//	int m_lType = 0;
	//	bool m_bStart=false,m_bPdNum = false;//PU后有数据
	//	int m_fileLength = pReadFile->GetLength();
	//	char* szBuffer =new CHAR[m_fileLength]; 
	//	long pointx=0,pointy=0;
	//	CString m_str="";

	//	pReadFile->Read((LPSTR)szBuffer,m_fileLength);
	//	for (int i=0;i<m_fileLength;i++)
	//	{
	//		switch(szBuffer[i])
	//		{
	//		case 'I'://IN
	//			i+=2;
	//			break;
	//		case 'P'://PU,PD,PA
	//			i++;
	//			if(szBuffer[i]=='U')
	//			{
	//				if (m_bStart && m_bPdNum)
	//					AddPoint(pointx,pointy);

	//				i++;
	//				if (szBuffer[i]==';')
	//				{
	//					m_bStart = false;
	//					break;
	//				}
	//				m_str +=szBuffer[i];
	//				i++;
	//				while(szBuffer[i]!=' '&& szBuffer[i]!='-'&& szBuffer[i]!='+' && szBuffer[i]!=',')
	//				{
	//					m_str +=szBuffer[i];
	//					i++;
	//				}
	//				pointx=atol(m_str);
	//				m_str="";
	//				if (szBuffer[i]=='-'|| szBuffer[i]=='+')
	//				{
	//					m_str = szBuffer[i];
	//					i++;
	//				}
	//				else i++;

	//				while(szBuffer[i]!=';')
	//				{
	//					m_str +=szBuffer[i];
	//					i++;
	//				}
	//				pointy=atol(m_str);
	//				m_str="";
	//				m_bPdNum =true;
	//				m_bStart = false;
	//				break;
	//			}

	//			if(szBuffer[i]=='D')
	//			{
	//				if (m_bStart && m_bPdNum)
	//					AddPoint(pointx,pointy);
	//				else if (m_bPdNum)
	//				{
	//					AddLine(m_lType);
	//					AddPoint(pointx,pointy);
	//				}
	//				else if(m_bStart);
	//				else
	//					AddLine(m_lType);
	//					

	//				i++;
	//				if (szBuffer[i]==';')
	//				{
	//					m_bStart = true;
	//					m_bPdNum = false;
	//					break;
	//				}
	//				m_str +=szBuffer[i];
	//				i++;
	//				while(szBuffer[i]!=' '&& szBuffer[i]!='-'&& szBuffer[i]!='+' && szBuffer[i]!=',')
	//				{
	//					m_str +=szBuffer[i];
	//					i++;
	//				}
	//				pointx=atol(m_str);
	//				m_str="";
	//				if (szBuffer[i]=='-'|| szBuffer[i]=='+')
	//				{
	//					m_str = szBuffer[i];
	//					i++;
	//				}
	//				else i++;

	//				while(szBuffer[i]!=';')
	//				{
	//					m_str +=szBuffer[i];
	//					i++;
	//				}
	//				pointy=atol(m_str);
	//				m_str="";
	//				m_bPdNum = true;
	//				m_bStart = true;
	//				break;
	//			}

	//			if(szBuffer[i]=='A')
	//			{
	//				if (m_bStart && m_bPdNum)
	//					AddPoint(pointx,pointy);

	//				i++;
	//				if (szBuffer[i]==';')
	//					break;
	//				m_str +=szBuffer[i];
	//				i++;
	//				while(szBuffer[i]!=' '&& szBuffer[i]!='-'&& szBuffer[i]!='+' && szBuffer[i]!=',')
	//				{
	//					m_str +=szBuffer[i];
	//					i++;
	//				}
	//				pointx=atol(m_str);
	//				m_str="";
	//				if (szBuffer[i]=='-'|| szBuffer[i]=='+')
	//				{
	//					m_str = szBuffer[i];
	//					i++;
	//				}
	//				else i++;

	//				while(szBuffer[i]!=';')
	//				{
	//					m_str +=szBuffer[i];
	//					i++;
	//				}
	//				pointy=atol(m_str);
	//				m_str="";
	//				m_bPdNum=true;
	//				break;
	//			}
	//		case 'L'://LT
	//			i++;
	//			i++;
	//			if (szBuffer[i]==';')
	//				break;

	//			while(szBuffer[i]!=';')
	//			{
	//				m_str +=szBuffer[i];
	//				i++;
	//			}
	//			m_lType=atol(m_str);
	//			m_str="";
	//			break;

	//		case 'S'://SP,SC
	//			while(szBuffer[i] != ';')i++;
	//			break;
	//		case 'V'://VS
	//			while(szBuffer[i] != ';')i++;
	//			break;
	//		case 27://[ESC]
	//			while(szBuffer[i] != ':')i++;
	//			break;
	//		default:
	//			break;
	//		}
	//	}
	//	if (m_bStart)
	//	{
	//		AddPoint(pointx,pointy);
	//		m_bStart=false;
	//	}
	//	delete []szBuffer;

	//	CPoint* m_Temp1 = new CPoint[m_nPointNum*sizeof(CPoint)];
	//	memcpy(m_Temp1,m_floatpoints,m_nPointNum*sizeof(CPoint));
	//	delete m_floatpoints;
	//	m_floatpoints = m_Temp1;
	//	//modify
	//	//m_Max1 = m_Temp1;

	//	CPoint*  m_Temp2 = new CPoint[m_nPoly*sizeof(int)*2];
	//	memcpy(m_Temp2,m_lineT,m_nPoly*sizeof(int)*2);
	//	delete m_lineT;
	//	m_lineT = m_Temp2;
	//	//modify
	//	//m_Max2 = m_Temp2;

	//	pReadFile->Close(); delete pReadFile;  pReadFile = NULL;
		return true;
	//}
}

BOOL CDxfObj::BestBlt( CDC *pMpDc, CRect ClientRect)
{
	CPoint m_lPoint,m_drowPoint;
	double scaleX,scaleY;//缩放比例
	double tx,ty;
	ClientRect.NormalizeRect();

	tx = (double)(m_bottomX-m_topX)/40;
	ty = (double)(m_bottomY-m_topY)/40;  //图象宽度实际坐标
	if (tx==0)
		scaleX = 1;
	else
		scaleX=(double)ClientRect.Width()/tx;

	if (ty==0)
		scaleY = 1;
	else
		scaleY=(double)ClientRect.Height()/ty;//实际坐标比例

	int m_PointDraw=0;
	if (m_nPoly==0)return false;

	for (int i=0;i<m_nPoly;i++)
	{
		m_lPoint=m_lineT[i];
		tx = (m_floatpoints[m_PointDraw].x-m_topX)*scaleX/40 + ClientRect.left;
		ty = -(m_floatpoints[m_PointDraw].y-m_topY)*scaleY/40 + ClientRect.bottom;//点的实际坐标
		pMpDc->MoveTo (tx,ty);
		m_PointDraw++;
		for (int k = 1; k<m_lPoint.y; k++)
		{
			tx = (m_floatpoints[m_PointDraw].x-m_topX)*scaleX/40 + ClientRect.left;
			ty =  -(m_floatpoints[m_PointDraw].y-m_topY)*scaleY/40 + ClientRect.bottom;//点的实际坐标
			pMpDc->LineTo (tx,ty);
			m_PointDraw++;
		}
	}
	
	return true;
}


