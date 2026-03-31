#pragma once

// #pragma once
#ifndef _GRID_COORD_H_
#define _GRID_COORD_H_

#include <string>

#include "../../inc/GeomCalc/CadBase.h"

enum PlaneIdx {
	PLANE_UP = 0,
	PLANE_DOWN = 1,
	PLANE_LEFT = 2,
	PLANE_RIGHT = 3,
	PLANE_FRONT = 4,
	PLANE_BACK = 5
};
// 画网格坐标类
class GridCoord
{
public:
	GridCoord(HDC hdc, HGLRC hrc);
	~GridCoord();
	bool Init();
	void DrawGridCoord(const CBox3D& box3d, double rotateX = 0, double rotateY = 0);  // 画虚线网格坐标
	void SetScrnCentreFlag(bool flag);

private:
	void DrawLine(const CPoint3D& sp, const CPoint3D& ep);  // 画实线
	void DrawLineStipple(const CPoint3D& sp, const CPoint3D& ep);  // 画虚线
	void DrawCenterCoord(const CBox3D& box3d);  // 画中心点坐标
	void DrawString(const std::string& str);   // 画字符
	void SetColor(COLORREF color);
	void SetColor(BYTE r, BYTE g, BYTE b);

	void DrawGridUp(const CBox3D& box3d);    // 顶面虚线网格
	void DrawGridDown(const CBox3D& box3d);  // 底面虚线网格
	void DrawGridLeft(const CBox3D& box3d);
	void DrawGridRight(const CBox3D& box3d);
	void DrawGridFront(const CBox3D& box3d);
	void DrawGridBack(const CBox3D& box3d);
	void MoveToScreenCentre(const CBox3D& box3d);

	void DrawScaleX(const CBox3D& box3d); // x 画刻度 
	void DrawScaleY(const CBox3D& box3d); // y 画刻度 
	void DrawScaleZ(const CBox3D& box3d); // z 画刻度 

	void DrawScaleByBitMap(const CBox3D& box3d);  // 画刻度 一般在wglUseFontBitmaps下使用

private:

	HDC m_hDc;    // hdc 设备
	HGLRC m_hRc;  // hrc 上下文
	GLuint m_listStr;  // 字符串显示列表编号
	bool m_isScrnCentre{ true };  // 是否将物体放在屏幕中心
public:
	void drawstring(const char* str);
	int isFirstCall = 1;
};

#endif