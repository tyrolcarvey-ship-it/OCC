// Stl3DLasetView.cpp : CStl3DLasetView 类的实现
#include "stdafx.h"
#include "Stl3DLaset.h"
#include "Stl3DLasetView.h"
#include "MainFrm.h"
#include "Camera.h"
#include "grid_coord.h"
#include "agp.h"
//#include<algorithm>
#include<unordered_set>

//#ifdef _DEBUG
//#define new DEBUG_NEW
//#endif
#define IDC_PROGRESS 513

#define BUFSIZE 512

constexpr int ImgDataSize = 3200000;
// CStl3DLasetView

#define WM_RECV_CUT_DATA		(WM_USER + 100)
#define WM_RECV_NIHE_DATA		(WM_USER + 101)
#define WM_PCL_MESSAGE		(WM_USER + 102)
//SphereCamera camera(glm::vec3(0.0f, 0.0f, 10.0f), glm::vec3(0.0f, 1.0f, 0.0f));
//arcball g_arc;

//float g_posCamra[3] = { 0,0,10 };
//float g_posUp[3] = { 0,1,0 };
//float g_posCenter[3] = { 0,0,0 };
//float g_up_vec[3] = { 0.0, 1.0, 0.0 };

IMPLEMENT_DYNCREATE(CStl3DLasetView, CGLView)

BEGIN_MESSAGE_MAP(CStl3DLasetView, CGLView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_KEYDOWN()
	ON_WM_MBUTTONDOWN()
	ON_WM_MBUTTONUP()
	ON_WM_SIZE()
	ON_MESSAGE(WM_RECV_CUT_DATA, &CStl3DLasetView::OnRecvCutDlgData)
	ON_MESSAGE(WM_RECV_NIHE_DATA, &CStl3DLasetView::OnRecvNiHeDlgData)
	ON_MESSAGE(WM_PCL_MESSAGE, &CStl3DLasetView::OnRecvPclMessage)

	ON_COMMAND(ID_SECTION_CUT, &CStl3DLasetView::OnSectionCut)
	ON_COMMAND(ID_FIT_ALIGN, &CStl3DLasetView::OnFitAlign)

	ON_WM_TIMER()
	ON_COMMAND(ID_CREATE_REPORT, &CStl3DLasetView::OnCreateReport)
	ON_COMMAND(ID_HANDUP, &CStl3DLasetView::OnHandupInterface)
	ON_WM_ERASEBKGND()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_CREATE()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

// CStl3DLasetView 构造/析构

HGLRC SetUpOpenGL(HWND hWnd)
{
	static PIXELFORMATDESCRIPTOR pfd = {
		sizeof(PIXELFORMATDESCRIPTOR), // struct size 
		1,                              // Version number
		PFD_DRAW_TO_WINDOW |    // Flags, draw to a window,
		PFD_SUPPORT_OPENGL |
		PFD_DOUBLEBUFFER,
		PFD_TYPE_RGBA,          // RGBA pixel values
		24,                     // 24-bit color
		0, 0, 0,                // RGB bits & shift sizes.
		0, 0, 0,                // Don't care about them
		0, 0,                   // No alpha buffer info
		0, 0, 0, 0, 0,          // No accumulation buffer
		32,                     // 32-bit depth buffer
		0,                      // No stencil buffer
		0,                      // No auxiliary buffers
		PFD_MAIN_PLANE,         // Layer type
		0,                      // Reserved (must be 0)
		0,                      // No layer mask
		0,                      // No visible mask
		0                       // No damage mask
	};
	int nMyPixelFormatID;
	HDC hDC;
	HGLRC hRC;

	hDC = ::GetDC(hWnd);
	nMyPixelFormatID = ChoosePixelFormat(hDC, &pfd);

	if (!nMyPixelFormatID)
	{
		MessageBox(hWnd, "May be you do not install OpenGL!", "Error!", MB_ICONERROR | MB_OK);
		exit(1);
	}
	if (!SetPixelFormat(hDC, nMyPixelFormatID, &pfd))
	{
		MessageBox(hWnd, "Can not set pixel format for OpenGL!", "Error!", MB_ICONERROR | MB_OK);
		exit(1);
	}

	glCullFace(GL_BACK);

	hRC = wglCreateContext(hDC);
	::ReleaseDC(hWnd, hDC);

	return hRC;
}

CStl3DLasetView::CStl3DLasetView() : m_pDC(nullptr) // 初始化为nullptr
{

	m_bRecvfromNiHe = FALSE;
	//dlgHandUp = NULL;
	CroPnt1 = NULL;
	CroPnt2 = NULL;
	//ReceiveData();
	m_bRecvfromNiHe = FALSE;
	CroPnt1 = NULL;
	CroPnt2 = NULL;
	//ReceiveData();
	// 这里的delete就安全了
	if (m_pDC) {
		delete m_pDC;
		m_pDC = nullptr;
	}
}
CStl3DLasetView::~CStl3DLasetView()
{
}

BOOL CStl3DLasetView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改 CREATESTRUCT cs 来修改窗口类或
	// 样式

	return CView::PreCreateWindow(cs);
}

// CStl3DLasetView 绘制
BOOL CStl3DLasetView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CStl3DLasetView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 打印前添加额外的初始化
}

void CStl3DLasetView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 打印后添加清除过程
}


// CStl3DLasetView 诊断

#ifdef _DEBUG
void CStl3DLasetView::AssertValid() const
{
	CView::AssertValid();
}

void CStl3DLasetView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CStl3DLasetDoc* CStl3DLasetView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStl3DLasetDoc)));
	return (CStl3DLasetDoc*)m_pDocument;
}

#endif //_DEBUG
///////////////////////////
void CStl3DLasetView::initRotate()
{
	m_yRotate = 0;
	m_xRotate = 0;
}



/*******************************************/
//裁剪平面
/*******************************************/
void CStl3DLasetView::CutPlane(COpenGLDC* pDC)
{
	CStl3DLasetDoc* pDoc = GetDocument();
	ASSERT(pDoc);
	bool ret;
	if (m_stlTriReadBool)//判断已经读取了stl文件
	{
		if (m_clickCutFlag)//点击分层按钮
		{

			ret = pDoc->pSTLModel->GetSection(realTimeData);	//计算交点，并将点存储在交点列表中，为画分层线做准备

		}
		/*if(ret)*/
		drawIF.DrawSection(pDoc, pDC);
	}
	else
	{
		AfxMessageBox("Stl文件尚未读入!");
	}
}

///////////////////////////////////////////////////////////////////////////
// CSTLViewerView message handlers
//调用opengl库函数，对视图旋转渲染，并调用画图函数
//从父类重载过来的函数,将被反复执行
void CStl3DLasetView::RenderScene(COpenGLDC* pDC)
{
	CStl3DLasetDoc* pDoc = GetDocument();
	if (m_First)
	{
		hRC = pDC->m_hRC;
		m_pDC = pDC;
		update_map.emplace(DrawType::stl, false); update_map.emplace(DrawType::cut, false); update_map.emplace(DrawType::quad, false);
		update_map.emplace(DrawType::line, false); update_map.emplace(DrawType::point, false); update_map.emplace(DrawType::coord, true);
		m_First = FALSE;
	}
	if (m_bRenderScene && (!pDoc->m_Part.IsEmpty()))
	{
		activenum = pDoc->activeNum;//当前显示的stl所在索引

		if (pDoc->switchflag)//切换即清空数据
		{
			((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(0, 0)->Invalidate();
			pDoc->switchflag = false;
			UpdateFunction();
			//切换统一刷新当前界面选择
			((CMainFrame*)AfxGetMainWnd())->MenuSwitch(0); ((CMainFrame*)AfxGetMainWnd())->SwitchFunction(0);
			Get3DPoints(pDC);
		}


		CBox3D box3D;
		auto ret = GetBox(box3D);

		/*glRotatef(m_yRotate,0,1,0);
		glRotatef(m_xRotate,1,0,0);*/
		/*GLfloat lightPos[] = { camera.Position.x, camera.Position.y, camera.Position.z, 0.0f };
		glLightfv(GL_LIGHT0, GL_POSITION, lightPos);*/

		//gluLookAt(camera.Position.x, camera.Position.y, camera.Position.z, camera.Center.x, camera.Center.y, camera.Center.z, camera.Up.x, camera.Up.y, camera.Up.z);

	/*	float maxiTmp[16];
		g_arc.ViewProjMatrix(maxiTmp);
		gluLookAt(g_arc.camera_pos[0], g_arc.camera_pos[1], g_arc.camera_pos[2],
			g_arc.center_pos[0], g_arc.center_pos[1], g_arc.center_pos[2], g_arc.up_vec[0], g_arc.up_vec[1], g_arc.up_vec[2]);

		CPoint3D viewPos(g_arc.camera_pos[0], g_arc.camera_pos[1], g_arc.camera_pos[2]);

		*/
		///////////////////////////////////////网格////////////////////////////////////////
		if (pDoc->m_Part.GetEntitySize() > activenum)
		{
			if (m_bMove)
			{
				pDoc->pSTLModel_Probe->ProbeTranslate(m_xPos, m_yPos);//控制探针位置变化
				m_bMove = FALSE;
			}
			//pDoc->m_Part.SelectMode(GL_RENDER);
			//pDoc->m_Part.GetEntity(activenum)->Draw(pDC);
			if (m_clickCutFlag)//判断分层按钮是否被点击
			{

				CutPlane(pDC);//裁切
				CPoint3D vertex[4];

				/// 这里pstlmodel已经更改要考虑使用！！！！！/////////////////////////////////////////////
				pDoc->pSTLModel->PlaneVertexs(vertex, realTimeData);
				m_pDC->DrawPlane(vertex);

			}
		}
		//更新缓冲区
		{
			CRect rect; GetClientRect(&rect); pDC->UpdateRect(rect);
			vector<float> line; vector<float> point;
			glm::vec3 x = glm::vec3(1.0, 0.0, 0.0); glm::vec3 y = glm::vec3(0.0, 1.0, 0.0); glm::vec3 z = glm::vec3(0.0, 0.0, 1.0);
			vector<float> tempdata; static int collectedcount = 0; int collectedsize = 0;
			collectedpoints.size();//static int index = -1;
			for (auto& status : update_map)
			{
				vector<float> updatedata;
				if (status.second)
				{
					switch (status.first)
					{
					case DrawType::stl:
						Get3DPoints(pDC);
						status.second = FALSE;
						break;
					case DrawType::cut:
						GetCutTri(ActiveCut.cut_index);
						status.second = FALSE;
						break;
					case DrawType::quad:
						updatedata = COpenGLDC::GetVertexBuffer(ActiveSelect.GetShowPlane(), glm::vec3(1.0, 1.0, 1.0), glm::vec4(0.0, 0.0, 1.0, 0.6));
						pDC->UpdateBuffer(DrawType::quad, updatedata);
						status.second = FALSE;
						break;
					case DrawType::line:
						line = COpenGLDC::GetVertexBuffer(ActiveSelect.GetShowLine(), glm::vec3(1.0, 1.0, 1.0), glm::vec4(1.0, 0.0, 0.0, 1.0));
						//point = line;
						point.insert(point.end(), line.begin(), line.end());
						pDC->UpdateBuffer(DrawType::point, point);
						//pDC->UpdateBuffer(DrawType::point, point);
						if (line.size() % 20 == 0)
							pDC->UpdateBuffer(DrawType::line, line);
						status.second = FALSE;
						break;
					case DrawType::point:
						tempdata = COpenGLDC::GetVertexBuffer(ActiveSelect.worldpoints, glm::vec3(1.0, 1.0, 1.0), glm::vec4(1.0, 0.0, 0.0, 1.0));
						point.insert(point.end(), tempdata.begin(), tempdata.end());
						status.second = FALSE;
						break;
					case DrawType::sphere:
						if (collectedsize)
						{
							for (int i = collectedsize - 1; i >= collectedcount; i--)
							{
								m_pDC->UpdateSphereBuffer(pDoc->m_Scanvertex, TRUE, collectedpoints[i]);
							}
						}
						else
						{
							pDC->UpdateSphereBuffer(pDoc->m_Scanvertex);
						}
						/*if (collectedsize == (pDoc->m_Scanvertex.size() / 3))
						{
							collectedpoints.clear(); collectedsize = 0;
						}*/
						collectedcount = collectedsize;
						status.second = FALSE;
						break;
					case DrawType::coord:
						pDC->AddCoord(updatedata, glm::vec3(0.0, 0.0, 0.0), x, y, z);
						if (m_addcoord)
							pDC->AddCoord(updatedata, add_coord.centerpos, add_coord.GetAxis(0), add_coord.GetAxis(1), add_coord.GetAxis(2));
						else if (m_Benchmark)
						{
							pDC->AddCoord(updatedata, ActiveCoord->centerpos, ActiveCoord->GetAxis(0), ActiveCoord->GetAxis(1), ActiveCoord->GetAxis(2));
							tempdata = SwitchSelectedPoint();
							if (tempdata.size())
								point.insert(point.end(), tempdata.begin(), tempdata.end());
						}
						pDC->UpdateBuffer(DrawType::point, point);
						pDC->UpdateBuffer(DrawType::coord, updatedata);
						break;
					default:break;
					}

				}
			}
		}

		pDC->Draw_ALL();
		DrawString();
		glPopMatrix();
		GLint curmemory = 0;
		glGetIntegerv(GL_GPU_MEMORY_INFO_CURRENT_AVAILABLE_VIDMEM_NVX, &curmemory);
		curmemory = curmemory / 1024;
		GLint MemoryKb = 0;
		glGetIntegerv(GL_GPU_MEMORY_INFO_TOTAL_AVAILABLE_MEMORY_NVX, &MemoryKb);
		MemoryKb = MemoryKb / 1024;
	}
	else
		pDC->UpdateMap(DrawType::stl, 0);
}


/*******************************************/
//接收来自CSectionCutDlg对话框的信息
/*******************************************/
LRESULT CStl3DLasetView::OnRecvCutDlgData(WPARAM wparam, LPARAM lparam)
{
	int m_Msg = 0;
	m_Msg = (int)lparam;
	if (m_Msg == 1)
	{
		/*if (dlgCut != NULL)
		{
			delete dlgCut;
			dlgCut = NULL;
		}*/
		m_clickCutFlag = FALSE;;

		RedrawWindow();
	}
	else
	{
		realTimeData = (struct TransData*)wparam;
		m_clickCutFlag = TRUE;

		RedrawWindow();
	}
	return TRUE;
}

/*******************************************/
//接收来自CNiHeDlg对话框的信息
/*******************************************/
LRESULT CStl3DLasetView::OnRecvNiHeDlgData(WPARAM wparam, LPARAM lparam)
{
	CStl3DLasetDoc* pDoc = GetDocument();
	ASSERT(pDoc);
	CRect rectColor;
	GetClientRect(rectColor);
	colorRecHeight = (rectColor.bottom - rectColor.top) / 2;
	int m_Msg = 0;
	m_color_msg = (CColorMsg*)wparam;
	m_Msg = (int)lparam;
	switch (m_Msg)
	{
	case 0:
		m_ColorCnt = m_color_msg->m_ColorNum;
		m_DecimalCnt = m_color_msg->m_DecimalCount;
		m_bRecvfromNiHe = TRUE;

		//pDoc->pSTLModel->Alignment(m_ColorCnt);
		//pDoc->pSTLModel->Alignment(colorRecHeight);
		//pDoc->pSTLModel->FindStandVector();
		RedrawWindow();
		SetTimer(1, 200, NULL);
		break;
	case 1:
		m_ColorCnt = m_color_msg->m_ColorNum;
		m_DecimalCnt = m_color_msg->m_DecimalCount;

		//pDoc->pSTLModel->Alignment(m_ColorCnt);
		//pDoc->pSTLModel->Alignment(colorRecHeight);
		//pDoc->pSTLModel->FindStandVector();
		RedrawWindow();
		SetTimer(1, 200, NULL);
		/*if (dlgNiHe != NULL)
		{
			delete dlgNiHe;
			dlgNiHe = NULL;
		}*/
		break;
	case 2:
		/*if (dlgNiHe != NULL)
		{
			delete dlgNiHe;
			dlgNiHe = NULL;
			KillTimer(1);
		}*/
		break;
	default:
		break;
	}


	return TRUE;
}

/*******************************************/
//接收来自Pcl数据加载完成信息
/*******************************************/
LRESULT CStl3DLasetView::OnRecvPclMessage(WPARAM wparam, LPARAM lparam)
{
	int m_Msg = 0;
	m_Msg = (int)wparam;

	if (m_Msg == 1)
	{

	}
	else if (m_Msg == 2)
	{
		/*if (dlgHandUp != NULL)
		{
			delete dlgHandUp;
			dlgHandUp = NULL;
		}*/
	}
	else if (m_Msg == 3)
	{
		KillTimer(1);//关闭显示STL颜色对比的定时器
	}
	else if (m_Msg == 4)
	{
		SetTimer(1, 200, NULL);
	}

	return TRUE;
}

//获取模型包围盒大小
BOOL CStl3DLasetView::GetBox(CBox3D& rangeBox)
{
	CStl3DLasetDoc* pDoc = GetDocument();
	if (!pDoc) {
		return FALSE;
	}
	CBox3D box;
	if (pDoc->m_Part.GetEntitySize() > activenum)
	{
		pDoc->m_Part.GetEntity(activenum)->GetBox(box);
		rangeBox = box;
		return TRUE;
	}
	//}
	return FALSE;
}
//获取模型包围盒大小
BOOL CStl3DLasetView::GetBox(double& x0, double& y0, double& z0, double& x1, double& y1, double& z1)
{
	CStl3DLasetDoc* pDoc = GetDocument();
	ASSERT(pDoc);

	if (!pDoc->m_Part.IsEmpty()) {
		CBox3D box;
		if (pDoc->m_Part.GetBox(box)) {
			x0 = box.x0; y0 = box.y0;	z0 = box.z0;
			x1 = box.x1; y1 = box.y1;   z1 = box.z1;
			return TRUE;
		}
	}

	return FALSE;
}


// CStl3DLasetView 消息处理程序

void CStl3DLasetView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_LeftButtonDown = TRUE;
	m_LeftDownPos = point;
	/////////////////////////////////////////
	CGLView::OnLButtonDown(nFlags, point);
}

void CStl3DLasetView::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_LeftButtonDown = FALSE;
	CGLView::OnLButtonUp(nFlags, point);
}
void CStl3DLasetView::OnMButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_MiddleButtonDown = TRUE;
	m_MiddleDownPos = point;

	CGLView::OnMButtonDown(nFlags, point);
}


void CStl3DLasetView::OnMButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_MiddleButtonDown = FALSE;
	CGLView::OnMButtonUp(nFlags, point);
}

void CStl3DLasetView::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_RightButtonDown = TRUE;
	m_RightDownPos = point;
	CStl3DLasetDoc* pDoc = GetDocument();
	if (pDoc->m_Part.IsEmpty())
	{
		return;
	}
	oldpoint = m_RightDownPos;
	newpoint = m_RightDownPos;
	auto cut_type = ActiveCut.GetActiveFlag();
	if (cut_type != STLCutType::None)
	{
		//剪裁类型
		switch (cut_type)
		{
		case STLCutType::LassoFlag:case STLCutType::SquareFlag:
			break;
		case STLCutType::PolyFlag:
			ActiveCut.cutpoint.push_back(point);
			break;
		case STLCutType::CircleFlag:case STLCutType::AnnularFlag:
			m_isDrawing = true;
			m_TimerID = SetTimer(2, 100, nullptr);
			break;
		default:
			break;
		}
	}
	else
	{
		glm::vec3 temp;
		m_pDC->Screen2World(point.x, point.y);
		temp = glm::vec3(m_pDC->m_worldxPos, m_pDC->m_worldyPos, m_pDC->m_worldzPos);
		vector<float> line; vector<float> point;
		if (boxpoint(temp))
		{
			//添加坐标系选点
			if (m_addcoord)
			{
				m_listupdate = false;
				CMainFrame* pFrame = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
				pFrame->m_AddCoordView->InputPoint(temp);
				//::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_AddCoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
			}
			else if (m_Benchmark)
			{
				m_listupdate = false;
				switch (GetActiveMethod())
				{
				case CoordMethod::method_3plane:
					coord_3plane.InputPoint(temp);
					break;
				case CoordMethod::method_321:
					coord_321.InputPoint(temp);
					break;
				case CoordMethod::method_xyz:
					coord_xyz.InputPoint(temp);
					break;
				}
			}
			else
			{
				m_listupdate = true;
				CBox3D box; GetBox(box);
				ActiveSelect.InputPoint(temp, box);
				switch (ActiveSelect.GetSelectFuc())
				{
				case SelectState::plane:
					SetUpdate(DrawType::quad);
					break;
				case SelectState::line:
					SetUpdate(DrawType::line);
					break;
				case SelectState::singlepoint:
					SwitchSelectFunc(SelectState::None);
					break;
				}
				if (GetActiveMenu() == MenuType::Measure)
				{
					Attribute* m_view = (Attribute*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(2, 0);
					m_view->Invalidate();
				}
				SetUpdate(DrawType::point);
			}
			::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_FeatureView->GetSafeHwnd(), WM_PAINT, 0, 0);
		}

	}
	Invalidate();
	CGLView::OnRButtonDown(nFlags, point);
}


void CStl3DLasetView::OnRButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_RightButtonDown = FALSE;

	CStl3DLasetDoc* pDoc = GetDocument();
	vector<CPoint>& cutpoint = ActiveCut.cutpoint;
	if (ActiveCut.GetActiveFlag() != STLCutType::None)
	{
		switch (ActiveCut.GetActiveFlag())
		{
		case STLCutType::LassoFlag:
			ActiveCut.lassocut(m_pDC); SetUpdate(DrawType::cut);
			break;
		case STLCutType::SquareFlag:
			ActiveCut.squarecut(m_RightDownPos, point, m_pDC); SetUpdate(DrawType::cut);
			break;
		case STLCutType::CircleFlag:
			ActiveCut.CircleCut(m_RightDownPos, point, m_pDC);
			R = 0.0; m_isDrawing = false;
			KillTimer(m_TimerID); SetUpdate(DrawType::cut);
			break;
		case STLCutType::AnnularFlag:
			cutpoint.emplace_back(m_RightDownPos);
			cutpoint.emplace_back(point);
			m_isDrawing = false;
			if (cutpoint.size() == 4)
			{
				ActiveCut.AnnularCut(m_pDC);
				KillTimer(m_TimerID);
				R = 0.0; SetUpdate(DrawType::cut);
			}
			break;
		}
	}
	CGLView::OnRButtonUp(nFlags, point);
}


void CStl3DLasetView::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CStl3DLasetDoc* pDoc = GetDocument();
	if (m_LeftButtonDown)
	{
		CSize rotateR = m_LeftDownPos - point;//计算出鼠标按下的时刻与现在，鼠标坐标点的差
		m_LeftDownPos = point;

		//camera.ProcessMouseRotate(-rotateR.cx, rotateR.cy);

		m_yRotate -= rotateR.cx;
		m_xRotate += rotateR.cy;

		m_pDC->m_Camera.Rotate(-rotateR.cx, -rotateR.cy);
		InvalidateRect(NULL, FALSE);

	}
	if (m_RightButtonDown)
	{
		//右键剪裁范围画图
		CClientDC dc(this);
		dc.SetROP2(R2_NOT);//画两次清除
		switch (ActiveCut.GetActiveFlag())
		{
		case STLCutType::LassoFlag:
			ActiveCut.cutpoint.push_back(point);
			dc.MoveTo(newpoint);
			dc.LineTo(point);
			newpoint = point;
			break;
		case STLCutType::SquareFlag:
			dc.SelectStockObject(NULL_BRUSH);
			Rectangle(dc, oldpoint.x, m_RightDownPos.y, m_RightDownPos.x, oldpoint.y);
			oldpoint = point;
			Rectangle(dc, point.x, m_RightDownPos.y, m_RightDownPos.x, point.y);
			break;
		default:
			break;
		}
		if (ActiveSelect.line.size())
		{
			CPen newPen;
			newPen.CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
			CPen* pOldPen = dc.SelectObject(&newPen);
			dc.SelectStockObject(NULL_BRUSH);
			m_RightDownPos = point;
			dc.MoveTo(m_RightDownPos);
			dc.LineTo(oldpoint);
			dc.MoveTo(m_RightDownPos);
			dc.LineTo(point);
			oldpoint = point;
			dc.SelectObject(pOldPen);
		}
		//InvalidateRect(NULL, FALSE);
	}
	if (m_MiddleButtonDown)
	{
		CSize rotate = m_MiddleDownPos - point;//计算出鼠标按下的时刻与现在，鼠标坐标点的差
		m_MiddleDownPos = point;

		MoveView(-0.0001 * rotate.cx, 0.0001 * rotate.cy);
		InvalidateRect(NULL, FALSE);
	}

	CGLView::OnMouseMove(nFlags, point);
}

BOOL CStl3DLasetView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (zDelta > 100) {
		Zoom(0.9);

		Invalidate();
	}
	if (zDelta < -100) {
		Zoom(1.1);
		Invalidate();
	}

	return CGLView::OnMouseWheel(nFlags, zDelta, pt);
}

void CStl3DLasetView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	switch (nChar) {
	case VK_UP:

		m_yPos = +10.0f;
		m_xPos = 0.0;
		MoveView(0.0, 0.0);
		m_bMove = TRUE;
		break;
	case VK_DOWN:

		m_yPos = -10.0f;
		m_xPos = 0.0;
		MoveView(0.0, 0.0);
		m_bMove = TRUE;
		break;
	case VK_RIGHT:

		m_xPos = +10.0f;
		m_yPos = 0.0;
		MoveView(0.0, 0.0);
		m_bMove = TRUE;
		break;
	case VK_LEFT:

		m_xPos = -10.0f;
		m_yPos = 0.0;
		MoveView(0.0, 0.0);
		m_bMove = TRUE;
		break;
	}

	CGLView::OnKeyDown(nChar, nRepCnt, nFlags);
}
void CStl3DLasetView::clearAll()
{
	CStl3DLasetDoc* pDoc = GetDocument();
	pDoc->m_Part.RemoveAllEntity();
	//pDoc->pSTLModel = NULL;
	//delete pDoc->pSTLModel ;

	for (int i = 0; i < m_p3d.GetSize(); i++)
		delete m_p3d[i];
	m_p3d.RemoveAll();

	for (int i = 0; i < m_a3.GetSize(); i++)
		delete m_a3[i];
	m_a3.RemoveAll();

	m_stlTriReadBool = 0;//文件是否打开

	m_clickCutFlag = 0;//点击分层按钮2
	m_stlScanReadBool = 0;
	m_stlProbeReadBool = 0;



	Invalidate();

}


void CStl3DLasetView::viewClear()
{
	m_stlTriReadBool = 0;//文件是否打开

	m_clickCutFlag = 0;//点击分层按钮2
	m_stlScanReadBool = 0;
	m_stlProbeReadBool = 0;
	Invalidate();
}

/*******************************************/
//弹出裁剪对话框
/*******************************************/
void CStl3DLasetView::OnSectionCut()
{
	// TODO: 在此添加命令处理程序代码
	/*if (m_stlTriReadBool )
	{
		dlgCut = new CSectionCutDlg;
		dlgCut->GetHwnd(this->GetSafeHwnd());
		if (dlgCut->Create(IDD_CUT_SECTION))
		{
			dlgCut->ShowWindow(SW_SHOW);
		}
		Invalidate();

	}*/
}


//显示拟合界面
void CStl3DLasetView::OnFitAlign()
{
	// TODO: 在此添加命令处理程序代码

	if (m_stlScanReadBool)
	{
		/*dlgNiHe = new CNiHeDlg;
		dlgNiHe->GetHwnd(this->GetSafeHwnd());
		if (dlgNiHe->Create(IDD_NIHE))
		{
			dlgNiHe->ShowWindow(SW_SHOW);
		}
		Invalidate();*/
	}
}

void CStl3DLasetView::DrawLine()
{
	CClientDC dc(this);

	CPen pen;
	pen.CreatePen(0, 3, RGB(255, 0, 0));

	SelectObject(dc, &pen);

}

void CStl3DLasetView::OnSize(UINT nType, int cx, int cy)
{
	CGLView::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码

	glnWidth = (GLsizei)cx;
	glnHeight = (GLsizei)cy;
	gldAspect = (GLdouble)glnWidth / (GLdouble)glnHeight;

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glViewport(0, 0, glnWidth, glnHeight);
	gluPerspective(45.0, gldAspect, 1.0, 4000.0);

}

//计时器
void CStl3DLasetView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (nIDEvent == 1)
	{
		CClientDC pDC(this);
		CRect rectCol;
		GetClientRect(rectCol);
		m_ColorCnt = 14; m_DecimalCnt = 4;
		drawIF.DrawReference(&pDC, rectCol, screenPara, ShareData::tolerance, m_ColorCnt, m_DecimalCnt);
	}
	if (nIDEvent == 2)
	{
		static CPoint center = CPoint(0, 0);
		if (m_isDrawing)
		{
			CDC* pDC = GetDC();
			//CClientDC dc(this);
			pDC->SetROP2(R2_NOT);//画两次清除
			pDC->SelectStockObject(NULL_BRUSH);
			pDC->Ellipse(center.x - R, center.y + R, center.x + R, center.y - R);
			CPoint point;
			GetCursorPos(&point);
			ScreenToClient(&point);
			R = (double)CStlCut::Distance_2d(m_RightDownPos, point) / 2;
			center = CPoint((m_RightDownPos.x + point.x) / 2, (m_RightDownPos.y + point.y) / 2);
			//dc.Ellipse(CRect(m_RightDownPos.x, m_RightDownPos.y, point.x, point.y));
			pDC->Ellipse(center.x - R, center.y + R, center.x + R, center.y - R);
			ReleaseDC(pDC);
		}
	}
	//计时器更新进度条
	if (nIDEvent == 3)
	{
		CStl3DLasetDoc* pDoc = GetDocument();
		if (pDoc->pSTLModel)
		{
			int progress = pDoc->pSTLModel->progress;
			ProCtr.SetPos(progress);
			if (pDoc->switchflag)
			{
				ProCtr.ShowWindow(SW_HIDE);
				pDoc->pSTLModel->progress = 0;
				//::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(0, 0)->GetSafeHwnd(), WM_PAINT, 0, 0);
				//((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(0, 0)->Invalidate();
				KillTimer(3);
				Invalidate();
			}
		}
	}

	CGLView::OnTimer(nIDEvent);
}
//开启进度条
void CStl3DLasetView::StartUpdateProgress()
{
	SetTimer(3, 200, NULL);
}


void CStl3DLasetView::OnInitialUpdate()
{
	CRect rect, proRect, showRect;
	GetClientRect(&rect);
	CGLView::OnInitialUpdate();
	if (m_pDC == nullptr) {
		m_pDC = new COpenGLDC(this->GetSafeHwnd());
		// 这里可根据需要进一步初始化 m_pDC
	}
	proRect.left = rect.right - 230;
	proRect.top = rect.bottom - 30;
	proRect.right = rect.right - 30;
	proRect.bottom = rect.bottom - 10;
	showRect.left = rect.right - 30;
	showRect.top = rect.bottom - 30;
	showRect.right = rect.right - 5;
	showRect.bottom = rect.bottom - 10;
	ProCtr.Create(WS_CHILD | WS_VISIBLE, proRect, this, IDC_PROGRESS);
	//showprogress.Create(_T("输入"), WS_CHILD | WS_VISIBLE, CRect(5, 14, 55, 30), this);
	//showprogress.Create(WS_VISIBLE,proRect,this)
	// TODO:  在此添加您专用的创建代码
	ProCtr.ShowWindow(SW_SHOWNORMAL);
	ProCtr.SetRange(0, 100);
	ProCtr.SetPos(0);

	/*showprogress.Create("0%", WS_CHILD | WS_VISIBLE, showRect, this);
	showprogress.ShowWindow(SW_SHOWNORMAL);*/
	CGLView::OnInitialUpdate();
	doc.GetHwnd(this->GetSafeHwnd());
}

//创建报告pdf
void CStl3DLasetView::OnCreateReport()
{
	// TODO: 在此添加命令处理程序代码
	Report report;
	report.GeneratePDF();
}

//挂起界面
void CStl3DLasetView::OnHandupInterface()
{
	// TODO: 在此添加命令处理程序代码

	/*if (dlgHandUp != NULL)
	{
		dlgHandUp->ShowWindow(SW_SHOW);

		Invalidate();
	}*/

}

//检查该三维点是否在模型包围盒内
bool CStl3DLasetView::boxpoint(glm::vec3 point)
{
	// TODO: 在此处添加实现代码.
	CBox3D box;
	GetBox(box);
	if (point.x > box.x1 + 1.0f || point.x<box.x0 - 1.0f || point.y>box.y1 + 1.0f || point.y < box.y0 - 1.0f || point.z>box.z1 + 1.0f || point.z < box.z0 - 1.0f)
		return false;
	else
		return true;
}


//三视图
void CStl3DLasetView::ShowView()
{
	CStl3DLasetDoc* pDoc = GetDocument();
	CSTLModel* model = pDoc->m_Part.GetEntity(activenum);
	int size = model->m_TriList.GetSize();
	if (!pDoc->m_Part.IsEmpty())
	{
		Frontpoint.clear(); Sidepoint.clear(); Uppoint.clear();
		Frontpoint.reserve(size * 3); Sidepoint.reserve(size * 3); Uppoint.reserve(size * 3);
		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < 3; j++)
				Frontpoint.push_back(glm::vec2(-model->m_TriList[i]->vex[j].x, -model->m_TriList[i]->vex[j].y));
		}
		for (int i = 0; i < model->m_TriList.GetSize(); i++)
		{
			for (int j = 0; j < 3; j++)
				Sidepoint.push_back(glm::vec2(-model->m_TriList[i]->vex[j].z, -model->m_TriList[i]->vex[j].y));
		}
		for (int i = 0; i < model->m_TriList.GetSize(); i++)
		{
			for (int j = 0; j < 3; j++)
				Uppoint.push_back(glm::vec2(-model->m_TriList[i]->vex[j].x, -model->m_TriList[i]->vex[j].z));
		}
	}
}
//切换坐标系建立方法
void CStl3DLasetView::SwitchCoord(CoordMethod method)
{
	ActiveMethod = method;
	switch (method)
	{
	case CoordMethod::method_3plane:
		ActiveCoord = &coord_3plane;
		break;
	case CoordMethod::method_321:
		ActiveCoord = &coord_321;
		break;
	case CoordMethod::method_xyz:
		ActiveCoord = &coord_xyz;
		break;
	default:break;
	}
	Invalidate();
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_FeatureView->GetSafeHwnd(), WM_PAINT, 0, 0);
}
//获取当前建立坐标系的选择方式
CCoordinate* CStl3DLasetView::GetActiveCoord()
{
	return ActiveCoord;
}
//设置该type为需要刷新，窗口重绘后刷新屏幕渲染
void CStl3DLasetView::SetUpdate(DrawType type, const bool flag)
{
	update_map[type] = flag;
	Invalidate();
}
CoordMethod CStl3DLasetView::GetActiveMethod()
{
	return ActiveMethod;
}
//重置所有数据和状态
void CStl3DLasetView::UpdateFunction()
{
	//worldpoints.clear();
	//Frontpoint.clear(); Sidepoint.clear(); Uppoint.clear(); 
	m_Benchmark = false; m_addcoord = false;
	ActiveSelect.SwitchSelectFuc(SelectState::Null);
	//Frontview = false; Sideview = false; Upview = false;
	ActiveCut.SetActiveFlag(STLCutType::None);
	coord_3plane.ClearAllData(); coord_321.ClearAllData(); coord_xyz.ClearAllData(); add_coord.ClearAllData();
	//显示切换清空
	if (m_bRenderScene)
	{
		m_pDC->UpdateMap(DrawType::line, 0); m_pDC->UpdateMap(DrawType::point, 0);
		m_pDC->UpdateMap(DrawType::quad, 0); m_pDC->UpdateMap(DrawType::cut, 0); m_pDC->UpdateMap(DrawType::sphere, 0);
	}
	CStl3DLasetDoc* pDoc = GetDocument(); pDoc->m_Scanvertex.clear();
	Invalidate();
	((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(1, 0)->Invalidate();
	Attribute* m_view = (Attribute*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(2, 0);
	//m_view->Invalidate();
}
//更新模型的三角形数据并更新vbo
void CStl3DLasetView::Get3DPoints(COpenGLDC* pDC)
{
	CStl3DLasetDoc* pDoc = GetDocument();
	vector<CVector3D> normal; vector<CPoint3D> verts;
	ActiveSelect.verts.clear(); ActiveCut.verts.clear();
	CSTLModel* model = pDoc->m_Part.GetEntity(activenum);
	int size = model->m_TriList.GetSize() * 3;
	normal.reserve(size); verts.reserve(size); ActiveSelect.verts.reserve(size); ActiveCut.verts.reserve(size);
	for (int i = 0; i < size; i++)
	{
		CVector3D& normal3d = model->m_TriList[(i / 3)]->normal;
		CPoint3D& point3d = model->m_TriList[(i / 3)]->vex[(i % 3)];
		glm::vec3 point(point3d.x, point3d.y, point3d.z);
		verts.push_back(std::move(point3d));
		///////////////
		ActiveSelect.verts.push_back(point);
		ActiveCut.verts.push_back(point);
		normal3d.Normalize();
		normal.push_back(normal3d);// normal.push_back(normal3d); normal.push_back(normal3d);
	}
	ActiveCut.normal = normal;
	//更新BufferData
	vector<float> stl_data = COpenGLDC::GetVertexBuffer(verts, normal, glm::vec4(0.33, 0.33, 0.55, 0.8));
	pDC->UpdateBuffer(DrawType::stl, stl_data);
}


//清除扫描点数据
//void CStl3DLasetView::UpdateScanPoint()
//{
//	CStl3DLasetDoc* pDoc = GetDocument();
//	pDoc->Scan_vertex.clear();
//	SetUpdate(DrawType::point);
//}

//更新剪裁部分三角形的渲染，并更新至vbo刷新
void CStl3DLasetView::GetCutTri(vector<int> index)
{
	//cuttriangle.clear();
	CStl3DLasetDoc* pDoc = GetDocument();
	CSTLModel* model = pDoc->m_Part.GetEntity(activenum);
	vector<CVector3D> normal;
	sort(index.begin(), index.end());
	vector<CPoint3D> cut_tri;
	if (index.size())
	{
		//vector<CPoint3D>& tri = ActiveCut.cuttriangle; tri.clear();
		int size = 0;
		if (!ActiveCut.m_reverse)
		{
			size = index.size();
			cut_tri.reserve(size * 3); normal.reserve(size * 3);
			for (int i = 0; i < size; i++)
			{
				int a = index[i];
				cut_tri.push_back(model->m_TriList[a]->vex[0]);
				cut_tri.push_back(model->m_TriList[a]->vex[1]);
				cut_tri.push_back(model->m_TriList[a]->vex[2]);
				normal.push_back(model->m_TriList[a]->normal);
				normal.push_back(model->m_TriList[a]->normal);
				normal.push_back(model->m_TriList[a]->normal);
			}
		}
		else
		{
			size = model->m_TriList.GetSize() - index.size();
			cut_tri.reserve(size * 3); normal.reserve(size * 3);
			for (int j = model->m_TriList.GetSize() - 1; j >= 0; j--)
			{
				if (find(index.begin(), index.end(), j) == index.end())
				{
					cut_tri.push_back(model->m_TriList[j]->vex[0]);
					cut_tri.push_back(model->m_TriList[j]->vex[1]);
					cut_tri.push_back(model->m_TriList[j]->vex[2]);
					normal.push_back(model->m_TriList[j]->normal);
					normal.push_back(model->m_TriList[j]->normal);
					normal.push_back(model->m_TriList[j]->normal);
				}
			}
		}
	}
	vector<float> cut_data = COpenGLDC::GetVertexBuffer(cut_tri, normal, glm::vec4(1.0, 0.0, 0.0, 1.0));
	m_pDC->UpdateBuffer(DrawType::cut, cut_data);
	//eleteInvalidate();
}
//获取当前菜单栏的选中项
MenuType CStl3DLasetView::GetActiveMenu()
{
	CStl3DLasetDoc* pDoc = GetDocument();
	switch (pDoc->ActiveMenu)
	{
	case 0: return MenuType::FileOpen;
	case 1: return MenuType::Scan;
	case 2:	return MenuType::View;
	case 3: return MenuType::Edit;
	case 4:return MenuType::Feature;
	case 5:return MenuType::Measure;
	case 6: return MenuType::Compare;
	case 7: return MenuType::Analysis;
	case 8: return MenuType::Report;
	}
}
//
void CStl3DLasetView::SwitchSelectFunc(SelectState state)
{
	ActiveSelect.SwitchSelectFuc(state);
	SetUpdate(DrawType::quad); SetUpdate(DrawType::line); SetUpdate(DrawType::point);
}
//绘制字符
void CStl3DLasetView::DrawString()
{
	if (ActiveSelect.m_distance)
	{
		vector<glm::vec3> line = ActiveSelect.line;
		for (int k = 0; k < line.size() / 2; k++)
		{
			glm::vec3 p1, p2; p1 = line[k * 2 + 1]; p2 = line[k * 2];
			float d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y) + (p1.z - p2.z) * (p1.z - p2.z));
			CString str1; str1.Format(_T("%f"), d);
			//char* dis = str.GetBuffer();
			CString str2; str2.Format(_T("Line%d的直线距离:"), ActiveSelect.linelist[k].index);
			CString strr = str2 + str1;
			glColor3f(0.0f, 0.0f, 0.0f);
			m_pDC->drawString(CPoint3D(p2.x, p2.y, p2.z), strr);
		}
	}
	else
		m_pDC->DrawString(ActiveSelect.planelist, ActiveSelect.linelist);
}
//切换坐标系建立方式时，需要切换各自对应状态和点集
vector<float> CStl3DLasetView::SwitchSelectedPoint()
{
	vector<glm::vec3> activepoint;
	switch (GetActiveMethod())
	{
	case CoordMethod::method_3plane:
		switch (coord_3plane.GetActive())
		{
		case 0:
			activepoint = coord_3plane.Firstplane;
			break;
		case 1:
			activepoint = coord_3plane.Secondplane;
			break;
		case 2:
			activepoint = coord_3plane.Thirdplane;
			break;
		}
		break;
	case CoordMethod::method_321:
		switch (coord_321.GetActive())
		{
		case 2:
			activepoint = coord_321.Thirdplane;
			break;
		case 1:
			activepoint = coord_321.Firstline;
			break;
		case 3:
			activepoint = coord_321.Centerpoint;
			break;
		}
		break;
	case CoordMethod::method_xyz:
		switch (coord_xyz.GetActive())
		{
		case 0:
			activepoint = coord_xyz.Firstline;
			break;
		case 1:
			activepoint = coord_xyz.Secondline;
			break;
		case 2:
			activepoint = coord_xyz.Thirdline;
			break;
		case 3:
			activepoint = coord_xyz.Centerpoint;
			break;
		}
		break;
	default:
		break;
	}
	vector<float> updatepoint;
	updatepoint = COpenGLDC::GetVertexBuffer(activepoint, glm::vec3(1.0, 1.0, 1.0), glm::vec4(1.0, 0.0, 0.0, 1.0));
	return updatepoint;
	//m_pDC->UpdateBuffer(DrawType::point, COpenGLDC::GetVertexBuffer(activepoint, glm::vec3(1.0, 1.0, 1.0), glm::vec4(1.0, 0.0, 0.0, 1.0)));
	//pDC->DrawNewCoord(ActiveCoord->centerpos, ActiveCoord->GetAxis(0), ActiveCoord->GetAxis(1), ActiveCoord->GetAxis(2));
}

int CStl3DLasetView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	// 检查hInstance是否为DLL自身的实例句柄
	if (lpCreateStruct->hInstance != AfxGetInstanceHandle())
	{
		AfxMessageBox(_T("模块句柄不匹配！可能是MFC模块状态错误。"));
		return -1;
	}

	if (CGLView::OnCreate(lpCreateStruct) == -1)
		return -1;

	return 0;
}

void CStl3DLasetView::OnDestroy()
{

	/*CStl3DLasetDoc* pDoc = GetDocument();
	if(pDoc->pSTLModel_Pcd)
	pDoc->pSTLModel_Pcd->CloseCT();*/
	CGLView::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
}
//stl和标准软件的交互收点程序，已停用
void CStl3DLasetView::ReceiveData()
{
	//m_ibase = nullptr;
	//m_ibase = GetInteractionInstance(true, 1, ImgDataSize);
	//m_signalStr = std::shared_ptr<char>(new char[sizeof(MSGSIGNAL_T) + 1] {0});
	//m_dataStr = std::shared_ptr<char>(new char[sizeof(POINT3D_T) + 1] {0});
	////信号处理函数
	//auto signalBack = [this](char* str, int res) {
	//	if (res == -1)
	//		return;
	//	//信号转换
	//	memcpy_s(&m_signal, sizeof(MSGSIGNAL_T), str, sizeof(MSGSIGNAL_T));
	//	//有数据
	//	if (m_signal.dataType == 1)
	//		m_ibase->setReadData(true);
	//	else if (m_signal.dataType == 2) //新一轮采点
	//	{
	//		//发送再次打标信号
	//		collectedpoints.clear();
	//		SetUpdate(DrawType::sphere);
	//		m_ibase->notificateStart();
	//	}
	//	Sleep(50);
	//};

	////数据处理函数
	//auto dataBack = [this](char* str, int res) {
	//	if (res == -1)
	//		return;
	//	//数据转换
	//	POINT3D_T point{ 0 };
	//	memcpy_s(&point, sizeof(POINT3D_T), str, sizeof(POINT3D_T));
	//	/*memcpy_s(&point.Xcoordinate, sizeof(POINT3D_T) / 3, str, sizeof(POINT3D_T) / 3);
	//	memcpy_s(&point.Ycoordinate, sizeof(POINT3D_T) / 3, str + 8, sizeof(POINT3D_T) / 3);
	//	memcpy_s(&point.Zcoordinate, sizeof(POINT3D_T) / 3, str + 16, sizeof(POINT3D_T) / 3);*/
	//	//将数据存入容器On
	//	//glm::vec3 vertex = { point.Xcoordinate,point.Ycoordinate,point.Zcoordinate };
	//	collectedpoints.push_back({ point.Xcoordinate,point.Ycoordinate,point.Zcoordinate });
	//	//Invalidate();
	//	SetUpdate(DrawType::sphere);
	//};
	//m_ibase->setCallBackSignal(signalBack, m_signalStr.get(), sizeof(MSGSIGNAL_T));
	//m_ibase->setCallBackData(dataBack, m_dataStr.get(), sizeof(POINT3D_T));
}

void CStl3DLasetView::StartCollectingPoints()
{
	//m_ibase->startCollectingPoints();
}

void CStl3DLasetView::OverCollectingPoints()
{
	/*m_ibase->overCollectingPoints();
	collectedpoints.clear();
	SetUpdate(DrawType::sphere);*/
}

void CStl3DLasetView::ClearImage()
{
	// 获取设备上下文
	CDC* pDC = GetDC();

	// 使用白色清空图像区域
	CRect rect;
	GetClientRect(&rect);
	pDC->FillSolidRect(rect, RGB(255, 255, 255));

	ReleaseDC(pDC);
}