// Stl3DLasetView.h : CStl3DLasetView 类的接口
#pragma once
//#include "..\inc\GeomCalc\CadBase.h"
//#include "..\..\inc\glContext\OpenGLDC.h"
#include "..\..\inc\Report.h"
#include <stack>
#include "Stl3DLasetDoc.h"
#include "DrawInterface.h"
#include "ShareData.h"
#include"..\..\inc\Coordinate\CCoordinate.h"
#include"..\..\inc\StlCut\CStlCut.h"
//#include"..\..\inc\SelectType\CSelecttype.h"
#include<unordered_map>
//#include "..\..\inc\CInteractionBase.h"
//#pragma comment(lib,"..\..\lib\CIPCTransport.lib")
//#pragma comment(lib,"include/release/CIPCTransport.lib")

enum class CoordMethod {
	method_3plane=0,method_321,method_xyz
};
enum class MenuType
{
	FileOpen=0,Scan,Edit,Measure,Compare,Analysis,Report,View,Feature
};

class CP3d : public CObject
{
public:
	CPoint3D a1,a2,a3;
};


#pragma once
//typedef struct 

class CStl3DLasetView :  public CGLView
{
public: // 仅从序列化创建

	CStl3DLasetView();
	DECLARE_DYNCREATE(CStl3DLasetView)

// 属性
private:
	GLdouble gldAspect;
	//GLsizei glnWidth, glnHeight;
	HGLRC hRC;

	//接收数据
	/*CInteractionBase* m_ibase;
	MSGSIGNAL_T m_signal;
	std::shared_ptr<char> m_signalStr;
	std::shared_ptr<char> m_dataStr;*/
	vector<glm::vec3> collectedpoints;

	
public:
	CStl3DLasetDoc* GetDocument() const;
	CTypedPtrArray<CObArray,CP3d*>	m_p3d;//存储已排序过的交点
	CTypedPtrArray<CObArray,CP3d*>	m_a3;//补加的点

	virtual void RenderScene(COpenGLDC* pDC);
	float m_xRotate = 0.0;
	float m_yRotate = 0.0;
	GLsizei glnWidth, glnHeight;
	
	CPoint m_LeftDownPos;
	CPoint m_RightDownPos;
	CPoint newpoint;
	CPoint oldpoint;


	CPoint m_MiddleDownPos;
	BOOL m_bRenderScene = 0;
	BOOL m_LeftButtonDown = FALSE;
	BOOL m_RightButtonDown = FALSE;
	BOOL m_MiddleButtonDown = FALSE;
	BOOL m_stlTriReadBool = FALSE, m_stlScanReadBool = FALSE, m_stlProbeReadBool = FALSE,m_clickCutFlag = FALSE;//第一个用来和doc类产生互锁，达到标记文件打开的目的
	//第二、三个用来标记点击了哪个，分层按钮

	CROSSPNT* CroPnt1;
	CROSSPNT* CroPnt2;

	BOOL m_bMove = FALSE;

	//打开文件进度条
	CProgressCtrl ProCtr;
	CStatic showprogress;
	void StartUpdateProgress();
public:
	
	BOOL m_First = TRUE;
	void clearAll();
	void viewClear();
	void CutPlane(COpenGLDC* pDC);
	void initRotate();//自己加的，在变换显示方向时，将视图归正
	float m_xPos = 0.0;
	float m_yPos = 0.0;
	float m_zPos = 0.0;
	
	int m_ColorCnt = 0;
	int m_DecimalCnt = 0;
	int colorRecHeight;
	BOOL m_bRecvfromNiHe;
	float scale;
	PCLMSG* pclmsg;
	ScreenPara screenPara;

	COpenGLDC* m_pDC;
	
// 操作
public:
	//HandUpInterfaceDlg* dlgHandUp;
	CStl3DLasetDoc doc;
	LRESULT OnRecvCutDlgData(WPARAM wparam, LPARAM lparam);
	LRESULT OnRecvNiHeDlgData(WPARAM wparam, LPARAM lparam);
	LRESULT OnRecvPclMessage(WPARAM wparam, LPARAM lparam);
	
	
	struct TransData* realTimeData;
	CColorMsg* m_color_msg;
	void DrawLine();

	
	
public:
	//Autorotate manualrotate;//
	std::unordered_map<DrawType, int> map;
	int activenum = -1;
	glm::mat4 trans = glm::mat4(1.0f);//第一个面的旋转矩阵
	CSize Rotatetrans;
	
	vector<glm::vec2> Frontpoint;
	vector<glm::vec2> Sidepoint;
	vector<glm::vec2> Uppoint;//三种视图存储点

	//bool m_distance = false;//距离测量标识
	bool m_listupdate = false;
	bool m_Benchmark = false;//基准面
	bool m_addcoord = false;

	unordered_map<DrawType, BOOL> update_map;

	//bool Frontview = false;//三视图
	//bool Sideview = false;
	//bool Upview = false;

	CCoordinateThreePlane coord_3plane; CCoordinateXYZ coord_xyz; CCoordinate321 coord_321;
	CCoordinate* ActiveCoord; CoordMethod ActiveMethod; CCoordinate add_coord;
	CStlCut ActiveCut;
	CSelectType ActiveSelect;

	CPoint Annularcenter = CPoint(0, 0);
	float R=0.0f;//圆形选择及圆环选择半径
	bool m_isDrawing=false;
	UINT_PTR m_TimerID;//计时器id

	bool boxpoint(glm::vec3 point);

// 重写
	public:
	//virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 实现
public:
	virtual ~CStl3DLasetView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	DrawInterface drawIF;
// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL	GetBox(double& x0,double& y0,double& z0,double& x1,double& y1,double& z1);
	//BOOL GetBox(CBox3D& rangeBox);
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnMButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	
	
	afx_msg void OnSectionCut();
	afx_msg void OnFitAlign();
	
	
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	virtual void OnInitialUpdate();
	afx_msg void OnCreateReport();
	afx_msg void OnHandupInterface();

	BOOL GetBox(CBox3D& rangeBox);
	void ShowView();
	void UpdateFunction();//切换功能时更新
	void Get3DPoints(COpenGLDC* pDC);
	//void Delete_CutArea();
	//void UpdateMap(DrawType type, int count);
	void GetCutTri(vector<int> index);
	void SwitchCoord(CoordMethod method);
	void SetUpdate(DrawType type, const bool flag = TRUE);
	//建立不同坐标系时需要切换到个资选择的点集
	vector<float> SwitchSelectedPoint();
	CCoordinate* GetActiveCoord();
	CoordMethod GetActiveMethod();
	MenuType GetActiveMenu();
	void SwitchSelectFunc(SelectState state);
	void DrawString();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	COpenGLDC* GetGLDC() const { return m_pGLDC; }
	void ReceiveData();
	void StartCollectingPoints();
	void OverCollectingPoints();
	
	void ClearImage();

};

#ifndef _DEBUG  // Stl3DLasetView.cpp 的调试版本
inline CStl3DLasetDoc* CStl3DLasetView::GetDocument() const
   { return reinterpret_cast<CStl3DLasetDoc*>(m_pDocument); }
#endif

