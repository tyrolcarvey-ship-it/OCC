//#include "pch.h"
#include "stdafx.h"
#include "NewView.h"
#include "ShareData.h"


NewView::NewView(void)
{
	
}

NewView::~NewView(void)
{
    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(hglrc);//删除渲染描述表  
    ::ReleaseDC(m_hWnd, hdc);//释放设备描述表  
}



BEGIN_MESSAGE_MAP(NewView, CWnd)
ON_WM_CREATE()
ON_WM_PAINT()
ON_WM_CLOSE()
END_MESSAGE_MAP()


int NewView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	if (MySetPixelFormat(::GetDC(m_hWnd)) == FALSE)
		return 0;

	// 获得绘图描述表  
	hdc = ::GetDC(m_hWnd);
	// 创建渲染描述表  
	hglrc = wglCreateContext(hdc);
	// 使绘图描述表为当前调用现程的当前绘图描述表   
	wglMakeCurrent(hdc, hglrc);
	glClearColor(1.0, 1.0, 1.0, 0.0f);//设置背景为白色
	return 0;
}


void NewView::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 在此处添加消息处理程序代码
					   // 不为绘图消息调用 CWnd::OnPaint()
	glClearColor(1.0, 1.0, 1.0, 0.0f);//设置背景为白色
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //清除颜色缓存和深度缓存  
	Rendercene();
	glPopMatrix();
	glFlush();
	SwapBuffers(hdc);
}


int NewView::MySetPixelFormat(HDC hDC)
{
	PIXELFORMATDESCRIPTOR pixelDesc;

	pixelDesc.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pixelDesc.nVersion = 1;

	pixelDesc.dwFlags = PFD_DRAW_TO_WINDOW |
		PFD_SUPPORT_OPENGL |
		PFD_DOUBLEBUFFER |
		PFD_TYPE_RGBA;

	pixelDesc.iPixelType = PFD_TYPE_RGBA;
	pixelDesc.cColorBits = 32;
	pixelDesc.cRedBits = 0;
	pixelDesc.cRedShift = 0;
	pixelDesc.cGreenBits = 0;
	pixelDesc.cGreenShift = 0;
	pixelDesc.cBlueBits = 0;
	pixelDesc.cBlueShift = 0;
	pixelDesc.cAlphaBits = 0;
	pixelDesc.cAlphaShift = 0;
	pixelDesc.cAccumBits = 0;
	pixelDesc.cAccumRedBits = 0;
	pixelDesc.cAccumGreenBits = 0;
	pixelDesc.cAccumBlueBits = 0;
	pixelDesc.cAccumAlphaBits = 0;
	pixelDesc.cDepthBits = 0;
	pixelDesc.cStencilBits = 1;
	pixelDesc.cAuxBuffers = 0;
	pixelDesc.iLayerType = PFD_MAIN_PLANE;
	pixelDesc.bReserved = 0;
	pixelDesc.dwLayerMask = 0;
	pixelDesc.dwVisibleMask = 0;
	pixelDesc.dwDamageMask = 0;

	int iPixelFormat;

	// 为设备描述表得到最匹配的像素格式 
	if ((iPixelFormat = ChoosePixelFormat(hDC, &pixelDesc)) == 0)
	{
		MessageBox("ChoosePixelFormat Failed", NULL, MB_OK);
		return FALSE;
	}

	// 设置最匹配的像素格式为当前的像素格式 
	if (SetPixelFormat(hDC, iPixelFormat, &pixelDesc) == FALSE)
	{
		MessageBox("SetPixelFormat Failed", NULL, MB_OK);
		return FALSE;
	}
	return TRUE;
}


void NewView::Rendercene()
{
	int num = ShareData::PntCount;
	double scale = 20.0;
	double drawX1, drawY1, drawX2, drawY2;
	for (int i = 0; i < num; i++)
	{
		
		switch (ShareData::XYZsectionId)
		{
		case 0:
			drawX1 = ShareData::CrossoverPoint[i].pot1.x / scale;
			drawY1 = ShareData::CrossoverPoint[i].pot1.y / scale;
			drawX2 = ShareData::CrossoverPoint[i].pot2.x / scale;
			drawY2 = ShareData::CrossoverPoint[i].pot2.y / scale;
			break;
		case 1:
			drawX1 = ShareData::CrossoverPoint[i].pot1.x / scale;
			drawY1 = ShareData::CrossoverPoint[i].pot1.z / scale;
			drawX2 = ShareData::CrossoverPoint[i].pot2.x / scale;
			drawY2 = ShareData::CrossoverPoint[i].pot2.z / scale;
			break;
		case 2:
			drawX1 = ShareData::CrossoverPoint[i].pot1.y / scale;
			drawY1 = ShareData::CrossoverPoint[i].pot1.z / scale;
			drawX2 = ShareData::CrossoverPoint[i].pot2.y / scale;
			drawY2 = ShareData::CrossoverPoint[i].pot2.z / scale;
			break;
		default:
			break;
		}

		glBegin(GL_LINES);
		
		glColor3f(0.0, 0.0, 1.0);

	
		glVertex2f(drawX1, drawY1);
		glVertex2f(drawX2, drawY2);
		glEnd();
	}

	 num = ShareData::PntCountScan;
	for (int i = 0; i < num; i++)
	{
		switch (ShareData::XYZsectionId)
		{
		case 0:
			drawX1 = ShareData::CrossoverPointScan[i].pot1.x / scale;
			drawY1 = ShareData::CrossoverPointScan[i].pot1.y / scale;
			drawX2 = ShareData::CrossoverPointScan[i].pot2.x / scale;
			drawY2 = ShareData::CrossoverPointScan[i].pot2.y / scale;
			break;
		case 1:
			drawX1 = ShareData::CrossoverPointScan[i].pot1.x / scale;
			drawY1 = ShareData::CrossoverPointScan[i].pot1.z / scale;
			drawX2 = ShareData::CrossoverPointScan[i].pot2.x / scale;
			drawY2 = ShareData::CrossoverPointScan[i].pot2.z / scale;
			break;
		case 2:
			drawX1 = ShareData::CrossoverPointScan[i].pot1.y / scale;
			drawY1 = ShareData::CrossoverPointScan[i].pot1.z / scale;
			drawX2 = ShareData::CrossoverPointScan[i].pot2.y / scale;
			drawY2 = ShareData::CrossoverPointScan[i].pot2.z / scale;
			break;
		default:
			break;
		}
		glBegin(GL_LINES);
		
		glColor3f(0.0, 1.0, 0.0);

		glVertex2f(drawX1, drawY1);
		glVertex2f(drawX2, drawY2);
		glEnd();
	}
	
}

void NewView::OnClose()
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	//::SendMessage(h_pOwnHand1, WM_RECV_NIHE_DATA, (WPARAM)1, (LPARAM)0);
	CWnd::OnClose();
}
