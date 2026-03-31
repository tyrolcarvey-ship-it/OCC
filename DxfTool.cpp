//////////位图
#include "pch.h"
#include "StdAfx.h"
#include "DxfTool.h"
#include "DxfFileDialog.h"

#include "DxfObj.h"
#include "Stl3DLasetdoc.h"
#include "Stl3DLasetView.h"
#include "DrawDXF.h"

static CDxfTool CDxfObjTool(pDxfTool);

CDxfTool::CDxfTool(void)
{
}

CDxfTool::CDxfTool(DrawShape drawShape)
	: CDrawTool(drawShape)
{
	pObj = NULL;
}

CDxfTool::~CDxfTool(void)
{
}

void CDxfTool::OnLButtonDown(CStl3DLasetView* pView, UINT nFlags, const CPoint& point)
{		
	CPoint local = point;

	double x, y;
	////////////////////////

	//把设备坐标转化为逻辑坐标
	pView->ClientToDoc(local);

	//把逻辑坐标转化为世界坐标
	pView->ClientToWorld(local,x,y);

	//申请与视图窗口相关的设备描述表
	CDC* dc=pView->GetDC();

    //用用笔的颜色绘图
	dc->SetROP2(R2_NOT);
	
	//选用空画刷
	dc->SelectStockObject(NULL_BRUSH);

	m_LMouseDownStep++;
	CStl3DLasetDoc* pDoc=pView->GetDocument();
	switch(m_LMouseDownStep)
	{
	default:
		break;
	case 1:					//第一次按下鼠标
		//创建矩形对象
		//pObj = new CDxfObj(CRect(local, CSize(0, 0)));
		////
		if (!GetBitmapFile(/*pObj,*/pDoc))
		{
			m_LMouseDownStep = 0;
			c_drawShape = selectTool;
			return;
		}
		//////把第一次按下的鼠标点设置矩形左上角
		//pObj->SetPoint(1,x,y);
		//pObj->CalcBounds(pView);
		//pView->GetDocument()->Add(pObj);
		//pObj->InsertList();
		break;

	case 2:					//第二次按下鼠标		
		CRect rect;

		//删除以前一个鼠标点为矩形右下角的矩形
		//rect.TopLeft() = lastPoint;
		////rect.BottomRight() = prePoint;
		////double m_Height11 = pObj->m_Max2.y-pObj->m_Max1.y;
		////double m_Width11 = pObj->m_Max2.x-pObj->m_Max1.x;
		//rect.BottomRight().x = lastPoint.x;// + m_Width11/7.99;
		//rect.BottomRight().y = lastPoint.y;// + m_Height11/7.99;
		//prePoint.x = rect.BottomRight().x;
		//prePoint.y = rect.BottomRight().y;
		////point.x = rect.BottomRight().x;
		////point.y = rect.BottomRight().y;
		////dc->Rectangle(rect);
		//pView->ClientToDoc(prePoint);
		//pView->ClientToWorld(prePoint,x,y);

		////绘制以当前鼠标点为矩形右下角的矩形
		////rect.BottomRight() = point;
		rect.top=0;rect.left=0;
		rect.bottom=1000;rect.right=1000;
		////绘制以当前鼠标点为矩形右下角的矩形
		dc->SetROP2(R2_COPYPEN);
		dc->BeginPath();
		DrawDXFInRect(pDoc->m_Filename, dc, YDIR_DOWN, rect);
		dc->EndPath();
		int DXF_COUNT=dc->GetPath(NULL,NULL,0);
		CPoint* Dxf_point=new CPoint[DXF_COUNT];
		BYTE*   DXF_Byte=new BYTE[DXF_COUNT];
		dc->GetPath(Dxf_point,DXF_Byte,DXF_COUNT);
		//pObj->BestBlt (dc, rect);
		pView->AddCurveBiz(Dxf_point,DXF_Byte,DXF_COUNT,true,0,rect);
		//modify
		CPoint point;
		point.x=0;point.y=0;

		//pObj->SetPoint(2,x,y);
		//pObj->CalcBounds(pView);

		//pObj =NULL;
		m_LMouseDownStep = 0;
		CDrawTool::c_drawShape = selectTool;//画完后直接跳到选择模块上
	}
	//lastPoint = point;
	//prePoint = point;
	//释放设备描述表
    pView->Invalidate();
	pView->ReleaseDC(dc);
}

//
void CDxfTool::OnLButtonUp(CStl3DLasetView* pView, UINT nFlags, const CPoint& point)
{
}

void CDxfTool::OnMouseMove(CStl3DLasetView* pView, UINT nFlags, const CPoint& point)
{
	
	CPoint local;
	local = point;
	//把设备坐标转化为逻辑坐标
	pView->ClientToDoc(local);
	if(!m_LMouseDownStep) return;
	//申请与视图窗口相关的设备描述表
	CDC* dc=pView->GetDC();
	//用屏幕颜色的反色绘图
	dc->SetROP2(R2_NOT);
	dc->SelectStockObject(NULL_BRUSH);

	CRect rect;
	rect.TopLeft() = lastPoint;
	rect.BottomRight() = prePoint;
	//dc->Rectangle(rect);			
	rect.BottomRight() = point;
	//dc->Rectangle(rect);
	pView->ReleaseDC(dc);
	prePoint = point;
}

void CDxfTool::OnLButtonDblClk(CStl3DLasetView* pView, UINT nFlags, const CPoint& point)
{

}

void CDxfTool::CreateObj(CStl3DLasetView* pView, const CPoint& point)
{
	
}

bool CDxfTool::GetBitmapFile( /*CDxfObj* pObj,*/CStl3DLasetDoc* pDoc)
{
	CDxfFileDialog dlg(TRUE,NULL,NULL,NULL,"矢量图形文件(*.DXF)|*.dxf||");
    CString m_PATH;
	INT Result=dlg.DoModal();
	if(Result==IDOK)
	{
		//pObj->ReadImageFromFile(dlg.GetPathName());
		pDoc->m_Filename=dlg.GetPathName();
		return true;
	}
	else if(Result==IDCANCEL)
		return false;
}

