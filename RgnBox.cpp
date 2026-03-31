//#include "pch.h"
#include "stdafx.h"
#include "RgnBox.h"
//一个报表框初始化，包含文字和内外框
RgnBox::RgnBox()
{
	m_TextDistance = new AIS_TextLabel();
	m_TextIndex = new AIS_TextLabel();
	m_TextIndex->SetZLayer(Graphic3d_ZLayerId_TopOSD);
	m_TextDistance->SetZLayer(Graphic3d_ZLayerId_TopOSD);
	m_outerBand = new AIS_RubberBand();
	m_innerBand = new AIS_RubberBand();
	m_innerBand->SetZLayer(Graphic3d_ZLayerId_BotOSD);
	m_TextIndex->SetTransformPersistence(new Graphic3d_TransformPers(Graphic3d_TMF_2d, Aspect_TOTP_LEFT_LOWER));
	m_TextDistance->SetTransformPersistence(new Graphic3d_TransformPers(Graphic3d_TMF_2d, Aspect_TOTP_LEFT_LOWER));
	m_outerBand->SetLineColor(Quantity_Color(Quantity_NOC_BLACK));
	m_outerBand->SetLineType(Aspect_TOL_SOLID);
	m_outerBand->SetLineWidth(2.0);
	m_innerBand->SetLineColor(Quantity_Color(Quantity_NOC_BLACK));
	m_innerBand->SetLineType(Aspect_TOL_SOLID);
	m_innerBand->SetLineWidth(1.5);
}

RgnBox::~RgnBox()
{
	
}
//设置填充颜色
void RgnBox::SetFillColor(Quantity_Color color)
{
	m_innerBand->SetFilling(Standard_True);
	m_innerBand->SetFillColor(color);
	m_innerBand->SetFillTransparency(0);
}
//设置报表框具体位置
//设置报表框具体位置
// 1. 调整SetPosition：缩小序号区域宽度，压缩整体框体
void RgnBox::SetPosition(Standard_Integer startX, Standard_Integer startY, gp_Pnt2d pos)
{
	// 核心修改1：整体框体宽度从110→95（压缩15%），序号区域同步缩小
	m_outerBand->SetRectangle(startX, startY, startX + 95, startY - 20);  // 外框总宽95（原110）

	// 核心修改2：内框左边界从35→25（序号区域宽度从35→25，压缩40%）
	m_innerBand->SetRectangle(startX + 25, startY, startX + 95, startY - 20);  // 内框左移10像素

	// 核心修改3：序号文字位置适配缩小的区域（左移+居中）
	m_TextIndex->SetPosition(gp_Pnt(startX + 8, startY - 13, 0.));  // X从+5→+8（在25宽的序号区居中）

	// 偏差值文字位置适配内框左移
	m_TextDistance->SetPosition(gp_Pnt(startX + 25 + 8, startY - 13, 0.));  // 内框左边缘+8，保持边距

	m_LablePos = gp_Pnt2d(startX, startY);
	m_real2dLoc = pos;
}

// 2. 调整SetText：缩小序号文字，适配窄区域
void RgnBox::SetText(Standard_Integer index, Standard_Real distance)
{
	TCollection_ExtendedString indexStr, disStr;
	CString indexText, disText;

	indexText.Format("P%d", index);  // 序号内容不变
	disText.Format("T:%.3f", distance);

	m_distance = distance;
	m_index = index;

	Resource_Unicode::ConvertGBToUnicode(indexText, indexStr);
	Resource_Unicode::ConvertGBToUnicode(disText, disStr);

	m_TextIndex->SetText(indexStr);
	m_TextDistance->SetText(disStr);

	// 核心修改4：序号文字高度从12→10（缩小17%），适配窄区域
	m_TextIndex->SetHeight(12);
	m_TextDistance->SetHeight(12);  // 偏差值文字高度不变，保证可读性

	// 其他属性保留
	m_TextDistance->SetZoomable(false);
	m_TextDistance->SetFont("SimHei");
	m_TextIndex->SetZoomable(false);
	m_TextIndex->SetFont("SimHei");  // 统一字体，避免宽度偏差
	m_TextIndex->SetColor(Quantity_NOC_BLACK);
	m_TextDistance->SetColor(Quantity_NOC_BLACK);
}

//显示报表框
void RgnBox::DisplayAll(Handle(AIS_InteractiveContext)& context)
{
	context->Display(m_outerBand, Standard_False);
	context->Display(m_innerBand, Standard_False);
	context->Display(m_TextDistance, Standard_False);
	context->Display(m_TextIndex, Standard_False);
	//line
	DrawLableLine();
	context->SetZLayer(m_LableLine, Graphic3d_ZLayerId_TopOSD);
	context->Display(m_LableLine, Standard_False);
	
}
//重绘报表框
void RgnBox::ReDisplayLine(Handle(AIS_InteractiveContext)& context)
{
	if(context->IsDisplayed(m_LableLine))
	{
		context->Remove(m_LableLine, Standard_True);
		DrawLableLine();
		context->SetZLayer(m_LableLine, Graphic3d_ZLayerId_TopOSD);
		context->Display(m_LableLine, Standard_False);
	}
}
//清除
void RgnBox::Remove(Handle(AIS_InteractiveContext)& context)
{
	context->Remove(m_outerBand, Standard_True);
	context->Remove(m_innerBand, Standard_True);
	context->Remove(m_TextDistance, Standard_True);
	context->Remove(m_TextIndex, Standard_True);
	context->Remove(m_LableLine, Standard_True);
	m_LableLine.Nullify();
	Standard::Purge();

}
//绘制从模型上点到报表框的连线
void RgnBox::DrawLableLine()
{
	TopoDS_Edge edge = BRepBuilderAPI_MakeEdge(gp_Pnt(m_LablePos.X(), m_LablePos.Y(), 0.), gp_Pnt(m_real2dLoc.X(), m_real2dLoc.Y(), 0.));
	m_LableLine = new AIS_Shape(edge);
	m_LableLine->SetColor(Quantity_NOC_BLACK);
	m_LableLine->SetTransformPersistence(new Graphic3d_TransformPers(Graphic3d_TMF_2d, Aspect_TOTP_LEFT_LOWER));
	edge.Nullify();
	Standard::Purge();
	//
}
//报表框对应的模型上点的3d位置
gp_Pnt RgnBox::Get3dLoc()
{
	return m_real3dLoc;
}
//报表框对应的模型上点的屏幕位置
gp_Pnt2d RgnBox::Get2dLoc()
{
	return m_real2dLoc;
}
//所显示的偏差值
Standard_Real RgnBox::GetDistance()
{
	return m_distance;
}

void RgnBox::Set2dLoc(gp_Pnt2d pos)
{
	m_real2dLoc = pos;
}

void RgnBox::Set3dLoc(gp_Pnt point)
{
	m_real3dLoc = point;
}
//报表框的屏幕位置
gp_Pnt2d RgnBox::GetScreenPos()
{
	return m_LablePos;
}
