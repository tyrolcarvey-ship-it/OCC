#pragma once
#include"Occ.h"
class RgnBox
{
private:
	//内外框
	Handle(AIS_RubberBand) m_outerBand, m_innerBand;
	//字符显示
	Handle(AIS_TextLabel) m_TextIndex, m_TextDistance;
	Handle(AIS_Shape) m_LableLine;
	Standard_Real m_distance; Standard_Integer m_index;
	//字符位置
	gp_Pnt2d m_LablePos; 
	//报表对应模型上的点的3d位置
	gp_Pnt m_real3dLoc;
	//报表对应模型上的点的2d位置
	gp_Pnt2d m_real2dLoc;

public:
	RgnBox();
	~RgnBox();
	void SetFillColor(Quantity_Color color);
	void Set2dLoc(gp_Pnt2d pos);
	void Set3dLoc(gp_Pnt point);
	void SetPosition(Standard_Integer startX, Standard_Integer startY, gp_Pnt2d pos);
	void SetText(Standard_Integer index, Standard_Real distance);
	void DisplayAll(Handle(AIS_InteractiveContext)& context);
	//报表移动重新绘制线
	void ReDisplayLine(Handle(AIS_InteractiveContext)& context);
	void Remove(Handle(AIS_InteractiveContext)& context);
	void DrawLableLine();
	gp_Pnt2d GetScreenPos();
	gp_Pnt Get3dLoc();
	gp_Pnt2d Get2dLoc();
	Standard_Real GetDistance();
};

