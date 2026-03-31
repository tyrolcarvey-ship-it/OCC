//#include "pch.h"
#include "stdafx.h"
#include "grid_coord.h"
#include "../../OpenGL/glutdlls37/OpenGL/include/glut.h"


namespace {
	const int MAX_CHAR = 256;  // 最大字符列表数
	const int COORD_LEN_DEFAULT = 50;  // 原点坐标x y z 显示的长度
	const int SCALE_NUM = 10;  // 显示的坐标点数
	GLYPHMETRICSFLOAT GMF_STATE[MAX_CHAR];  // 记录字符状态
}

GridCoord::GridCoord(HDC hdc, HGLRC hrc)
	:m_hDc(hdc), m_hRc(hrc)
{
}

GridCoord::~GridCoord()
{
	glDeleteLists(m_listStr, MAX_CHAR);
}

bool GridCoord::Init()
{
	auto ret = wglMakeCurrent(m_hDc, m_hRc);
	HFONT font;
	m_listStr = glGenLists(MAX_CHAR);  // 创建显示列表
	font = CreateFont(0,			// 字体高度
		0,					// 字体宽度
		0,					// 字体旋转度
		0,					// 字体底线的旋转角度
		FW_DONTCARE /*FW_NORMAL*/,		// 字体重量
		FALSE,				// 是否斜体
		FALSE,				// 是否使用下划线
		FALSE,				// 是否使用删除线
		GB2312_CHARSET /*ANSI_CHARSET*/,		// 设置字符集
		OUT_TT_PRECIS,		// 输出精度
		CLIP_DEFAULT_PRECIS, // 裁剪精度
		ANTIALIASED_QUALITY, // 输出质量
		FF_DONTCARE | DEFAULT_PITCH, // family and pitch
		LPCSTR("宋体")
	/*"Arial"*/); // 字体名称
	SelectObject(m_hDc, font);

	ret = wglUseFontOutlines(wglGetCurrentDC(),  // 当前hdc
		0,				// 第一个字符开始
		MAX_CHAR,		// 字符数
		m_listStr,		// 第一个显示列表名称
		0.0f,			//  字体光滑度，越小越光滑
		0.1f,			// 字体厚度
		WGL_FONT_POLYGONS, // 使用多边形生成字体，每个顶点具有独立法线
		GMF_STATE);

	return ret > 0;

	//ret = wglMakeCurrent(m_hDc, m_hRc);
	//// 申请MAX_CHAR个连续的显示列表编号
	//m_listStr = glGenLists(MAX_CHAR);  // 只用一次
	//// 把每个字符的绘制命令都装到对应的显示列表中
	//wglUseFontBitmaps(wglGetCurrentDC(), 0, MAX_CHAR, m_listStr);
	//return ret > 0;
}

void GridCoord::DrawLine(const CPoint3D& sp, const CPoint3D& ep)
{
	glBegin(GL_LINES);
	glVertex3f(sp.x, sp.y, sp.z);
	glVertex3f(ep.x, ep.y, ep.z);
	glEnd();
}

void GridCoord::DrawLineStipple(const CPoint3D& sp, const CPoint3D& ep)
{
	glEnable(GL_LINE_STIPPLE);
	const GLushort patten = 0x6666;   // 0110 0110 0110 0110
	glLineStipple(1, patten);

	glBegin(GL_LINES);
	glVertex3f(sp.x, sp.y, sp.z);
	glVertex3f(ep.x, ep.y, ep.z);
	glEnd();

	glDisable(GL_LINE_STIPPLE);
}




void GridCoord::DrawGridCoord(const CBox3D& box3d, double rotateX, double rotateY)
{
	glPushMatrix();
	/*glLoadIdentity();*/

	//glRotatef(-11, 1.0f, 0.0f, 0.0f); // Roll X
	//glRotatef(11, 0.0f, 1.0f, 0.0f); // Rock Y
	//glRotatef(75, 0.0f, 0.0f, 1.0f); // Rock Z

	if (m_isScrnCentre) {
		//MoveToScreenCentre(box3d);
	}

	SetColor(RGB(0, 235, 0));  // 白杏仁色
	auto accuracyZ = (box3d.z1 - box3d.z0) / SCALE_NUM;
	auto accuracyY = (box3d.y1 - box3d.y0) / SCALE_NUM;
	auto accuracyX = (box3d.x1 - box3d.x0) / SCALE_NUM;
	double step = 0.0;

	CBox3D newbox; newbox.z0 = box3d.z0 - 1.0f; newbox.z1 = box3d.z1 + 1.0f;
	newbox.x0 = box3d.x0 - 1.0f; newbox.x1 = box3d.x1 + 1.0f;
	newbox.y0 = box3d.y0 - 1.0f; newbox.y1 = box3d.y1 + 1.0f;

	if (rotateX >= 0 && rotateX <= 90)
	{
		if (rotateY >= 0 && rotateY <= 90)
		{
			// 上面  
			DrawGridUp(newbox);
			// 左侧面 
			DrawGridLeft(newbox);
			// 后面 
			DrawGridBack(newbox);
			// 刻度
			/*DrawScaleX(box3d);
			DrawScaleY(box3d);
			DrawScaleZ(box3d);*/
		}
		if (90 < rotateY && rotateY <= 180)
		{
			// 上面
			DrawGridUp(newbox);
			// 左侧面 
			DrawGridRight(newbox);
			// 前面 
			DrawGridFront(newbox);
		
		}
		if (180 < rotateY && rotateY <= 270)
		{
			// 底面
			DrawGridDown(newbox);
			// 左侧面 
			DrawGridRight(newbox);
			// 前面 
			DrawGridFront(newbox);
		
		}
		if (270 < rotateY && rotateY < 360)
		{
			// 底面
			DrawGridDown(newbox);
			// 左侧面 
			DrawGridLeft(newbox);
			// 后面 
			DrawGridBack(newbox);
		
		}

	}

	if (90 < rotateX && rotateX <= 180)
	{
		if (rotateY >= 0 && rotateY <= 90)
		{
			// 底面  
			DrawGridUp(newbox);
			// 左侧面 
			DrawGridLeft(newbox);
			// 前面 
			DrawGridFront(newbox);
			
		}
		if (90 < rotateY && rotateY <= 180)
		{
			// 底面  
			DrawGridUp(newbox);
			// 左侧面 
			DrawGridRight(newbox);
			// 后面 
			DrawGridBack(newbox);
	
		}
		if (180 < rotateY && rotateY <= 270)
		{
			// 上面
			DrawGridDown(newbox);
			// 左侧面 
			DrawGridRight(newbox);
			// 后面 
			DrawGridBack(newbox);
			
		}
		if (270 < rotateY && rotateY < 360)
		{
			// 上面
			DrawGridDown(newbox);
			// 左侧面 
			DrawGridLeft(newbox);
			// 前面 
			DrawGridFront(newbox);
		
		}

	}
	if (180 < rotateX && rotateX <= 270)
	{
		if (rotateY >= 0 && rotateY <= 90)
		{
			// 底面  
			DrawGridUp(newbox);
			// 右侧面 
			DrawGridRight(newbox);
			// 前面 
			DrawGridFront(newbox);

		}
		if (90 < rotateY && rotateY <= 180)
		{
			// 底面
			DrawGridUp(newbox);
			// 右侧面 
			DrawGridLeft(newbox);
			// 后面 
			DrawGridBack(newbox);
		
		}
		if (180 < rotateY && rotateY <= 270)
		{
			// 上面
			DrawGridDown(newbox);
			// 右侧面 
			DrawGridLeft(newbox);
			// 后面 
			DrawGridBack(newbox);
		
		}
		if (270 < rotateY && rotateY < 360)
		{
			// 上面
			DrawGridDown(newbox);
			// 右侧面 
			DrawGridRight(newbox);
			// 前面 
			DrawGridFront(newbox);
		
		}

	}
	if (270 < rotateX && rotateX < 360)
	{
		if (rotateY >= 0 && rotateY <= 90)
		{
			// 上面
			DrawGridUp(newbox);
			// 右侧面 
			DrawGridRight(newbox);
			// 后面 
			DrawGridBack(newbox);

		}
		if (90 < rotateY && rotateY <= 180)
		{
			// 上面
			DrawGridUp(newbox);
			// 右侧面 
			DrawGridLeft(newbox);
			// 前面 
			DrawGridFront(newbox);
		
		}
		if (180 < rotateY && rotateY <= 270)
		{
			//底面
			DrawGridDown(newbox);
			// 右侧面 
			DrawGridLeft(newbox);
			// 前面 
			DrawGridFront(newbox);
		
		}
		if (270 < rotateY && rotateY < 360)
		{
			//底面
			DrawGridDown(newbox);
			// 右侧面 
			DrawGridRight(newbox);
			// 后面 
			DrawGridBack(newbox);

		}

	}
	/*glLoadIdentity();*/
	glPopMatrix();
}



void GridCoord::DrawCenterCoord(const CBox3D& box3d)
{
	CPoint3D centre((box3d.x1 + box3d.x0) * 0.5, (box3d.y1 + box3d.y0) * 0.5,
		(box3d.z1 + box3d.z0) * 0.5);
	// glLineWidth(10.0);

	SetColor(RGB(255, 0, 255));
	glRasterPos3f(centre.x, centre.y, centre.z);
	DrawString("0");

	//axis-x: red
	SetColor(RGB(255, 0, 0));
	CPoint3D xPoint(centre.x + COORD_LEN_DEFAULT, centre.y, centre.z);
	DrawLine(centre, xPoint);
	glRasterPos3f(xPoint.x, xPoint.y, xPoint.z);
	DrawString("x");

	//axis-y: green
	SetColor(RGB(0, 255, 0));
	CPoint3D yPoint(centre.x, centre.y + COORD_LEN_DEFAULT, centre.z);
	DrawLine(centre, yPoint);
	glRasterPos3f(yPoint.x, yPoint.y, yPoint.z);
	DrawString("y");

	//axis-z: blue
	SetColor(RGB(0, 0, 255));
	CPoint3D zPoint(centre.x, centre.y, centre.z + COORD_LEN_DEFAULT);
	DrawLine(centre, zPoint);
	glRasterPos3f(zPoint.x, zPoint.y, zPoint.z);
	DrawString("z");

	// glLineWidth(1.0);
}

void GridCoord::DrawString(const std::string& str)
{
	//for (auto& c : str) {
	//	glCallList(m_listStr + c);
	//}

	//float length = 0;
	//for (int i = 0; i < str.size(); ++i) {
	//	length += GMF_STATE[str[i]].gmfCellIncX;
	//}
	//glTranslatef(-length / 2, 0.0f, 0.0f);

	glClearDepth(1.0);
	glClear(GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);
	glPushAttrib(GL_LIST_BIT);
	glListBase(m_listStr);
	glCallLists(str.size(), GL_UNSIGNED_BYTE, str.c_str());
	glPopAttrib();

}

void GridCoord::SetColor(COLORREF color)
{
	BYTE r, g, b;
	r = GetRValue(color);
	g = GetGValue(color);
	b = GetBValue(color);
	glColor3ub(r, g, b);
}

void GridCoord::SetColor(BYTE r, BYTE g, BYTE b)
{
	glColor3ub(r, g, b);
}

void GridCoord::SetScrnCentreFlag(bool flag)
{
	m_isScrnCentre = flag;
}

void GridCoord::DrawGridUp(const CBox3D& box3d)
{
	auto accuracyZ = (box3d.z1 - box3d.z0) / SCALE_NUM;
	auto accuracyX = (box3d.x1 - box3d.x0) / SCALE_NUM;
	for (int i = 0; i < SCALE_NUM; ++i) {
		auto step = i * accuracyZ;
		CPoint3D p0(box3d.x0 , box3d.y1 , box3d.z0 + step);
		CPoint3D p1(box3d.x1 , box3d.y1 , box3d.z0 + step);
		DrawLineStipple(p0, p1);  // x

		step = i * accuracyX;
		CPoint3D a0(box3d.x0 + step, box3d.y1 , box3d.z0 );
		CPoint3D a1(box3d.x0 + step, box3d.y1 , box3d.z1 );
		DrawLineStipple(a0, a1);  // z
	}
}

void GridCoord::DrawGridDown(const CBox3D& box3d)
{
	auto accuracyZ = (box3d.z1 - box3d.z0) / SCALE_NUM;
	auto accuracyX = (box3d.x1 - box3d.x0) / SCALE_NUM;
	// 底面  
	for (int i = 0; i < SCALE_NUM; ++i) {
		auto step = i * accuracyZ;
		CPoint3D p0(box3d.x0 , box3d.y0 , box3d.z0 + step);
		CPoint3D p1(box3d.x1 , box3d.y0 , box3d.z0 + step);
		DrawLineStipple(p0, p1);  // x

		step = i * accuracyX;
		CPoint3D a0(box3d.x0 + step, box3d.y0 , box3d.z0);
		CPoint3D a1(box3d.x0 + step, box3d.y0 , box3d.z1);
		DrawLineStipple(a0, a1);  // z
	}
}

void GridCoord::DrawGridLeft(const CBox3D& box3d)
{
	auto accuracyZ = (box3d.z1 - box3d.z0) / SCALE_NUM;
	auto accuracyY = (box3d.y1 - box3d.y0) / SCALE_NUM;
	// 左侧面 
	for (int i = 0; i < SCALE_NUM; ++i) {
		auto step = i * accuracyZ;
		CPoint3D p0(box3d.x0, box3d.y0, box3d.z0 + step);
		CPoint3D p1(box3d.x0, box3d.y1, box3d.z0 + step);
		DrawLineStipple(p0, p1);  // y

		step = i * accuracyY;
		CPoint3D a0(box3d.x0, box3d.y0 + step, box3d.z0);
		CPoint3D a1(box3d.x0, box3d.y0 + step, box3d.z1);
		DrawLineStipple(a0, a1);  // z
	}
}

void GridCoord::DrawGridRight(const CBox3D& box3d)
{
	auto accuracyZ = (box3d.z1 - box3d.z0) / SCALE_NUM;
	auto accuracyY = (box3d.y1 - box3d.y0) / SCALE_NUM;
	for (int i = 0; i < SCALE_NUM; ++i) {
		auto step = i * accuracyZ;
		CPoint3D p0(box3d.x1, box3d.y0, box3d.z0 + step);
		CPoint3D p1(box3d.x1, box3d.y1, box3d.z0 + step);
		DrawLineStipple(p0, p1);  // y

		step = i * accuracyY;
		CPoint3D a0(box3d.x1, box3d.y0 + step, box3d.z0);
		CPoint3D a1(box3d.x1, box3d.y0 + step, box3d.z1);
		DrawLineStipple(a0, a1);  // z
	}
}

void GridCoord::DrawGridFront(const CBox3D& box3d)
{
	auto accuracyY = (box3d.y1 - box3d.y0) / SCALE_NUM;
	auto accuracyX = (box3d.x1 - box3d.x0) / SCALE_NUM;
	for (int i = 0; i < SCALE_NUM; ++i) {
		auto step = i * accuracyY;
		CPoint3D p0(box3d.x0, box3d.y0 + step, box3d.z0);
		CPoint3D p1(box3d.x1, box3d.y0 + step, box3d.z0);
		DrawLineStipple(p0, p1);  // x

		step = i * accuracyX;
		CPoint3D a0(box3d.x0 + step, box3d.y0, box3d.z0);
		CPoint3D a1(box3d.x0 + step, box3d.y1, box3d.z0);
		DrawLineStipple(a0, a1);  // y
	}
}

void GridCoord::DrawGridBack(const CBox3D& box3d)
{
	auto accuracyY = (box3d.y1 - box3d.y0) / SCALE_NUM;
	auto accuracyX = (box3d.x1 - box3d.x0) / SCALE_NUM;
	// 后面 
	for (int i = 0; i < SCALE_NUM; ++i) {
		auto step = i * accuracyY;
		CPoint3D p0(box3d.x0, box3d.y0 + step, box3d.z1);
		CPoint3D p1(box3d.x1, box3d.y0 + step, box3d.z1);
		DrawLineStipple(p0, p1);  // x

		step = i * accuracyX;
		CPoint3D a0(box3d.x0 + step, box3d.y0, box3d.z1);
		CPoint3D a1(box3d.x0 + step, box3d.y1, box3d.z1);
		DrawLineStipple(a0, a1);  // y
	}
}

void GridCoord::MoveToScreenCentre(const CBox3D& box3d)
{
	auto x = -(box3d.x1 + box3d.x0) * 0.5;  // 中心除以2，使用乘法
	auto y = -(box3d.y1 + box3d.y0) * 0.5;
	auto z = -(box3d.z1 + box3d.z0) * 0.5;
	glTranslated(x, y, z);
}

void GridCoord::DrawScaleX(const CBox3D& box3d)
{

	auto accuracyX = (box3d.x1 - box3d.x0) / SCALE_NUM;
	// auto accuracyZ = (box3d.z1 - box3d.z0) / SCALE_NUM;
	auto step = accuracyX;
	std::string str;

	for (int i = 1; i < SCALE_NUM; ++i) {
		step = i * accuracyX;
		glPushMatrix();
		glTranslated(box3d.x0 + step, box3d.y0, box3d.z0);
		str = std::to_string((int)step);
		//drawstring(str.c_str()); // x
		//DrawString(str);
		glPopMatrix();
	}

	glPushMatrix();
	glTranslated(box3d.x1, box3d.y0, box3d.z0 - accuracyX);
	//DrawString("um");
	//drawstring("um"); // x
	glPopMatrix();
}

void GridCoord::DrawScaleY(const CBox3D& box3d)
{
	auto accuracyY = (box3d.y1 - box3d.y0) / SCALE_NUM;
	// auto accuracyZ = (box3d.z1 - box3d.z0) / SCALE_NUM;
	auto step = accuracyY;
	std::string str;
	for (int i = 1; i < SCALE_NUM; ++i) {
		step = i * accuracyY;
		glPushMatrix();
		glTranslated(box3d.x0, box3d.y0 + step, box3d.z0);
		str = std::to_string((int)step);
		//DrawString(str);//y
		glPopMatrix();
	}
	// 单位
	glPushMatrix();
	glTranslated(box3d.x0, box3d.y1, box3d.z0 - accuracyY);
	//DrawString("um"); // y
	glPopMatrix();
}

void GridCoord::DrawScaleZ(const CBox3D& box3d)
{
	// auto accuracyX = (box3d.x1 - box3d.x0) / SCALE_NUM;
	auto accuracyZ = (box3d.z1 - box3d.z0) / SCALE_NUM;
	auto step = accuracyZ;
	std::string str;
	for (int i = 1; i < SCALE_NUM; ++i) {
		step = i * accuracyZ;
		glPushMatrix();
		glTranslated(box3d.x1, box3d.y0, box3d.z0 + step);
		str = std::to_string((int)step);
		//DrawString(str); // z
		glPopMatrix();
	}

	glPushMatrix();
	glTranslated(box3d.x1 + accuracyZ, box3d.y0, box3d.z1);
	//DrawString("um"); // z
	glPopMatrix();
}

void GridCoord::DrawScaleByBitMap(const CBox3D& box3d)
{
	//for (int i = 0; i < SCALE_NUM; ++i) {
//	step = i * accuracyX;
//	std::string str;
//	glRasterPos3f(box3d.x0 + step, box3d.y0, box3d.z0);
//	str = std::to_string((int)step);
//	DrawString(str); // x

//	step = i * accuracyY;
//	glRasterPos3f(box3d.x0, box3d.y0 + step, box3d.z0);
//	str = std::to_string((int)step);
//	DrawString(str); // y

//	step = i * accuracyZ;
//	glRasterPos3f(box3d.x0, box3d.y0, box3d.z0 + step);
//	str = std::to_string((int)step);
//	DrawString(str); // z
//}

//// 单位
//// glRasterPos3f(box3d.x1, box3d.y0, box3d.z0 - accuracyZ);
//DrawString("um"); // x

//// glRasterPos3f(box3d.x0, box3d.y1, box3d.z0 - accuracyZ);
//DrawString("um"); // y

//// glRasterPos3f(box3d.x0 - accuracyX, box3d.y0, box3d.z1);
//DrawString("um"); // z
}


void GridCoord::drawstring(const char* str)
{
	// TODO: 在此处添加实现代码.
	glPushAttrib(GL_LIST_BIT);
	glListBase(m_listStr);
	static GLuint lists = 0;
	if (isFirstCall) {
		// 如果是第一次调用，执行初始化
			// 为每一个ASCII字符产生一个显示列表
		isFirstCall = 0;
		// 申请MAX_CHAR个连续的显示列表编号
		lists = glGenLists(MAX_CHAR);
		// 把每个字符的绘制命令都装到对应的显示列表中
		wglUseFontBitmaps(wglGetCurrentDC(), 0, MAX_CHAR, lists);
	}
	// 调用每个字符对应的显示列表，绘制每个字符
	for (; *str != '\0'; ++str)
		glCallList(lists + *str);
	glPopAttrib();
}
