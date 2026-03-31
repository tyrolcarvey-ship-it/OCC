//#include "pch.h"
#include "stdafx.h"
#include "AddCoord.h"

enum AddCoordID {
	ID_COMBOX=134,ID_INPUT,ID_BTNPOINT,IDB_BTNRAY1,IDB_BTNRAY2,IDB_BTNROTATE,IDB_DONE,
	//原点
	IDB_POINTUNDO,
	ID_POINTX,
	ID_POINTY,
	ID_POINTZ,
	ID_SPINPX,
	ID_SPINPY,
	ID_SPINPZ,
	//轴1
	IDB_FIRSTUNDO,
	IDB_BTNRAY1X,
	IDB_BTNRAY1Y,
	IDB_BTNRAY1Z,
	IDB_BTNRAY1RVS,
	ID_EDITFIRSTX,
	ID_EDITFIRSTY,
	ID_EDITFIRSTZ,
	ID_SPINX1,
	ID_SPINY1,
	ID_SPINZ1,
//轴2
	IDB_SECONDUNDO,
	IDB_BTNRAY2X,
	IDB_BTNRAY2Y,
	IDB_BTNRAY2Z,
	IDB_BTNRAY2RVS,
	ID_EDITSECONDX,
	ID_EDITSECONDY,
	ID_EDITSECONDZ,
	ID_SPINX2,
	ID_SPINY2,
	ID_SPINZ2,
	//回转
	ID_EDITROTATEX,
	ID_EDITROTATEY,
	ID_EDITROTATEZ,
	ID_SPINX3,
	ID_SPINY3,
	ID_SPINZ3,
};

IMPLEMENT_DYNCREATE(AddCoord, CView)

BEGIN_MESSAGE_MAP(AddCoord, CView)
	ON_WM_CREATE()
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINPX, &AddCoord::OnDeltaSpinPointX)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINPY, &AddCoord::OnDeltaSpinPointY)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINPZ, &AddCoord::OnDeltaSpinPointZ)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINX1, &AddCoord::OnDeltaSpinFirstrayX)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINY1, &AddCoord::OnDeltaSpinFirstrayY)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINZ1, &AddCoord::OnDeltaSpinFirstrayZ)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINX2, &AddCoord::OnDeltaSpinSecondrayX)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINY2, &AddCoord::OnDeltaSpinSecondrayY)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINZ2, &AddCoord::OnDeltaSpinSecondrayZ)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINX3, &AddCoord::OnDeltaSpinRotateX)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINY3, &AddCoord::OnDeltaSpinRotateY)
	ON_NOTIFY(UDN_DELTAPOS, ID_SPINZ3, &AddCoord::OnDeltaSpinRotateZ)

	ON_BN_CLICKED(IDB_DONE, CoordDone)
	ON_BN_CLICKED(ID_BTNPOINT,OnButtonPoint)
	ON_BN_CLICKED(IDB_BTNRAY1, OnButtonFirstAxis)
	ON_BN_CLICKED(IDB_BTNRAY2, OnButtonSecondAxis)
	ON_BN_CLICKED(IDB_POINTUNDO, OnButtonPointUndo)
	ON_BN_CLICKED(IDB_FIRSTUNDO, OnButtonFirstAxisUndo)
	ON_BN_CLICKED(IDB_SECONDUNDO, OnButtonSecondAxisUndo)
	ON_BN_CLICKED(IDB_BTNRAY1RVS, OnButtonFirstAxisRVS)
	ON_BN_CLICKED(IDB_BTNRAY2RVS, OnButtonSecondAxisRVS)
	ON_BN_CLICKED(IDB_BTNRAY1X, OnButtonFirstrayX)
	ON_BN_CLICKED(IDB_BTNRAY1Y, OnButtonFirstrayY)
	ON_BN_CLICKED(IDB_BTNRAY1Z, OnButtonFirstrayZ)
	ON_BN_CLICKED(IDB_BTNRAY2X, OnButtonSecondrayX)
	ON_BN_CLICKED(IDB_BTNRAY2Y, OnButtonSecondrayY)
	ON_BN_CLICKED(IDB_BTNRAY2Z, OnButtonSecondrayZ)
	ON_EN_CHANGE(ID_POINTX, &AddCoord::OnEnChangeEditPointX)
	ON_EN_CHANGE(ID_POINTY, &AddCoord::OnEnChangeEditPointY)
	ON_EN_CHANGE(ID_POINTZ, &AddCoord::OnEnChangeEditPointZ)
	ON_EN_CHANGE(ID_EDITFIRSTX, &AddCoord::OnEnChangeEditXrayX)
	ON_EN_CHANGE(ID_EDITFIRSTY, &AddCoord::OnEnChangeEditXrayY)
	ON_EN_CHANGE(ID_EDITFIRSTZ, &AddCoord::OnEnChangeEditXrayZ)
	ON_EN_CHANGE(ID_EDITSECONDX, &AddCoord::OnEnChangeEditYrayX)
	ON_EN_CHANGE(ID_EDITSECONDY, &AddCoord::OnEnChangeEditYrayY)
	ON_EN_CHANGE(ID_EDITSECONDZ, &AddCoord::OnEnChangeEditYrayZ)
	ON_EN_CHANGE(ID_EDITROTATEX, &AddCoord::OnEnChangeEditAngleX)
	ON_EN_CHANGE(ID_EDITROTATEY, &AddCoord::OnEnChangeEditAngleY)
	ON_EN_CHANGE(ID_EDITROTATEZ, &AddCoord::OnEnChangeEditAngleZ)
	ON_CBN_SELCHANGE(ID_COMBOX, ComboxChange)
END_MESSAGE_MAP()

CStl3DLasetDoc* AddCoord::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStl3DLasetDoc)));
	return (CStl3DLasetDoc*)m_pDocument;
}

void AddCoord::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
	//基于坐标系的输入调整按钮灰化情况
	if (FirstAxis.size() > 1)
	{
		m_firstrayrvs.EnableWindow(true);
		m_firstrayUndo.EnableWindow(true);
	}
	else
	{
		m_firstrayrvs.EnableWindow(false);
		m_firstrayUndo.EnableWindow(false);
	}

	if (SecondAxis.size() > 1)
	{
		m_secondrayrvs.EnableWindow(true);
		m_secondrayUndo.EnableWindow(true);
	}
	else
	{
		m_secondrayrvs.EnableWindow(false);
		m_secondrayUndo.EnableWindow(false);
	}

	if (originpoint.size() > 1)
		m_pointUndo.EnableWindow(true);
	else
		m_pointUndo.EnableWindow(false);
}

//控件和变量数据交换
void AddCoord::DoDataExchange(CDataExchange* pDX)
{
	// TODO: 在此添加专用代码和/或调用基类
	DDX_Text(pDX, ID_POINTX, pointx); DDX_Text(pDX, ID_POINTY, pointy); DDX_Text(pDX, ID_POINTZ, pointz);
	DDX_Text(pDX, ID_EDITFIRSTX, firstray_x); DDX_Text(pDX, ID_EDITFIRSTY, firstray_y); DDX_Text(pDX, ID_EDITFIRSTZ, firstray_z);
	DDX_Text(pDX, ID_EDITSECONDX, secondray_x); DDX_Text(pDX, ID_EDITSECONDY, secondray_y); DDX_Text(pDX, ID_EDITSECONDZ, secondray_z);
	DDX_Text(pDX, ID_EDITROTATEX, rotate_x); DDX_Text(pDX, ID_EDITROTATEY, rotate_y); DDX_Text(pDX, ID_EDITROTATEZ, rotate_z);
	CView::DoDataExchange(pDX);
}

int AddCoord::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	BtnCreate();
	ReSize();
	ShowAxisCtrl(SW_SHOWNORMAL); ShowPointCtrl(SW_SHOWNORMAL);
	ShowAngleCtrl(SW_HIDE);
	return 0;
}

//combox控件改变选项
void AddCoord::ComboxChange()
{
	int item = m_combox.GetCurSel();
	switch (item)
	{
	case 0:
		ShowAxisCtrl(SW_SHOWNORMAL);
		ShowAngleCtrl(SW_HIDE);
		break;
	case 1:
		ShowAxisCtrl(SW_HIDE);
		ShowAngleCtrl(SW_SHOWNORMAL);
		break;
	}
}

//edit控件数值调整
void AddCoord::SetPosEditContent(LPNMUPDOWN pNMUpDown, CString& strEdit)
{
	double dCurValue = _tstof(strEdit);
	double dStep = 0.1f;
	double border = pow(10, 15);
	if (pNMUpDown->iDelta == 1)                    // 如果此值为-1 , 说明点击了Spin的往下箭头
	{
		dCurValue -= dStep;
		dCurValue = dCurValue < -border ? -border : dCurValue;
	}
	else if (pNMUpDown->iDelta == -1)    // 如果此值为1 , 说明点击了Spin的往上箭头
	{
		dCurValue += dStep;
		dCurValue = dCurValue > border ? border : dCurValue;
	}
	strEdit.Format(_T("%.4f"), dCurValue);
}

//edit控件数值调整
void AddCoord::SetAngleEditContent(LPNMUPDOWN pNMUpDown, CString& strEdit, glm::vec3 rotateaxis)
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	float dCurValue = _tstof(strEdit);
	float dStep = 1.0f;
	glm::mat4 trans = glm::mat4(1.0f);
	if (pNMUpDown->iDelta == 1 && dCurValue > -360)                 // 如果此值为-1 , 说明点击了Spin的往下箭头
	{
		dCurValue -= dStep;
		//dCurValue = dCurValue < -border ? -border : dCurValue;
		dStep = -(float)dStep * PI / 180;
		trans = trans * glm::rotate(glm::mat4(1.0f), dStep, rotateaxis);
	}
	else if (pNMUpDown->iDelta == -1 && dCurValue < 360)   // 如果此值为1 , 说明点击了Spin的往上箭头
	{
		dCurValue += dStep;
		//dCurValue = dCurValue > border ? border : dCurValue;
		dStep = (float)dStep * PI / 180;
		trans = trans * glm::rotate(glm::mat4(1.0f), dStep, rotateaxis);
	}
	trans_all = trans * trans_all;
	glm::vec3 xray = trans_all * glm::vec4(x, 1.0f);
	glm::vec3 yray = trans_all * glm::vec4(y, 1.0f);
	UpdateXrayData(xray); UpdateYrayData(yray);
	strEdit.Format(_T("%.4f"), dCurValue);
}

//控件数值调整
void AddCoord::OnDeltaSpinPointX(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	SetPosEditContent(pNMUpDown, pointx);
	pView->add_coord.centerpos.x= _tstof(pointx);
	UpdateData(FALSE);
	pView->Invalidate();
}
//控件数值调整
void AddCoord::OnDeltaSpinPointY(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	SetPosEditContent(pNMUpDown, pointy);
	pView->add_coord.centerpos.y = _tstof(pointy);
	UpdateData(FALSE);
	pView->Invalidate();
}
//控件数值调整
void AddCoord::OnDeltaSpinPointZ(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	SetPosEditContent(pNMUpDown, pointz);
	pView->add_coord.centerpos.z = _tstof(pointz);
	UpdateData(FALSE);
	pView->Invalidate();
}
//控件数值调整
void AddCoord::OnDeltaSpinFirstrayX(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	SetPosEditContent(pNMUpDown, firstray_x);
	//更新
	glm::vec3 firstray = pView->add_coord.Xray;
	ModifyFirstray(glm::vec3(_tstof(firstray_x), firstray.y, firstray.z));
}
//控件数值调整
void AddCoord::OnDeltaSpinFirstrayY(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	glm::vec3 firstray = pView->add_coord.Xray;
	SetPosEditContent(pNMUpDown, firstray_y);
	//更新
	ModifyFirstray(glm::vec3(firstray.x, _tstof(firstray_y), firstray.z));
}
//控件数值调整
void AddCoord::OnDeltaSpinFirstrayZ(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	glm::vec3 firstray = pView->add_coord.Xray;
	SetPosEditContent(pNMUpDown, firstray_z);
	ModifyFirstray(glm::vec3(firstray.x, firstray.y, _tstof(firstray_z)));
}
//控件数值调整
void AddCoord::OnDeltaSpinSecondrayX(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	glm::vec3 secondray = pView->add_coord.Yray;
	//更新
	SetPosEditContent(pNMUpDown, secondray_x);	
	ModifySecondray(glm::vec3(_tstof(secondray_x), secondray.y, secondray.z));
}
//控件数值调整
void AddCoord::OnDeltaSpinSecondrayY(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	glm::vec3 secondray = pView->add_coord.Yray;
	//更新
	SetPosEditContent(pNMUpDown, secondray_y);
	ModifySecondray(glm::vec3(secondray.z, _tstof(secondray_y), secondray.z));
}
//控件数值调整
void AddCoord::OnDeltaSpinSecondrayZ(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	glm::vec3 secondray = pView->add_coord.Yray;
	//更新
	SetPosEditContent(pNMUpDown, secondray_z);
	ModifySecondray(glm::vec3(secondray.y, secondray.y, _tstof(secondray_z)));
}
//数据初始化
void AddCoord::InitializeData()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	FirstAxis.clear(); SecondAxis.clear(); originpoint.clear();
	if (pView->m_Benchmark)
	{
		glm::vec3 xray = pView->ActiveCoord->Xray; glm::vec3 yray = pView->ActiveCoord->Yray;
		FirstAxis.push_back(xray); SecondAxis.push_back(yray);
		originpoint.push_back(pView->ActiveCoord->centerpos);

		glm::mat4 trans= CSelectType::rotate(x, xray,y,yray);
		UpdateAngleData(trans);
		//glm::mat4 RotateX = SelectType::rotate(x,xray);//旋转
		//glm::vec3 ray = glm::vec3(RotateX * glm::vec4(y, 1.0f));
		//if ( ray== yray)
		//	UpdateAngleData(RotateX);
		//else
		//{
		//	glm::mat4 RotateY = SelectType::rotate(ray, yray);//旋转
		//	UpdateAngleData(RotateY * RotateX);
		//}
		pView->UpdateFunction();
		
	}
	else
	{
		//暂定
		FirstAxis.push_back(x); SecondAxis.push_back(y);
		originpoint.push_back({ 0.0,0.0,0.0 });
		UpdateAngleData(glm::mat4(1.0f));
	}
	ActivePoint = PointType::center;
	UpdateOriginData(originpoint.back());
	UpdateXrayData(FirstAxis.back());
	UpdateYrayData(SecondAxis.back());
	UpdateData(false);
}
//控件数值调整
void AddCoord::OnDeltaSpinRotateX(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	SetAngleEditContent(pNMUpDown, rotate_x, x);
	angle_x = _tstof(rotate_x);
	/*int Pos = rotate_x.Find('.');
	rotate_x = rotate_x.Left(Pos);*/
	UpdateData(FALSE);
}
//控件数值调整
void AddCoord::OnDeltaSpinRotateY(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	SetAngleEditContent(pNMUpDown, rotate_y, y);
	angle_y = _tstof(rotate_y);
	/*int Pos = rotate_y.Find('.');
	rotate_y = rotate_y.Left(Pos);*/
	UpdateData(FALSE);
}
//控件数值调整
void AddCoord::OnDeltaSpinRotateZ(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	UpdateData();
	SetAngleEditContent(pNMUpDown, rotate_z,z);
	angle_z = _tstof(rotate_z);
	/*int Pos = rotate_z.Find('.');
	rotate_z = rotate_z.Left(Pos);*/
	UpdateData(FALSE);
}
//以下都是更新新坐标系数据显示
void AddCoord::UpdateOriginData(glm::vec3 point)
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->add_coord.centerpos = point;
	pointx.Format(_T("%.4f"), point.x); pointy.Format(_T("%.4f"), point.y); pointz.Format(_T("%.4f"), point.z);
	pView->Invalidate();
}

void AddCoord::UpdateYrayData(glm::vec3 yray)
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->add_coord.Yray = yray; pView->add_coord.SetAxis(2, glm::cross(pView->add_coord.GetAxis(0), yray));
	secondray_x.Format(_T("%.4f"), yray.x); secondray_y.Format(_T("%.4f"), yray.y); secondray_z.Format(_T("%.4f"), yray.z);
	pView->Invalidate();
}

void AddCoord::UpdateXrayData(glm::vec3 xray)
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->add_coord.Xray = xray; pView->add_coord.SetAxis(2, glm::cross(xray, pView->add_coord.GetAxis(1)));
	firstray_x.Format(_T("%.4f"), xray.x); firstray_y.Format(_T("%.4f"), xray.y); firstray_z.Format(_T("%.4f"), xray.z);
	pView->Invalidate();
}

void AddCoord::UpdateAngleData(glm::mat4 trans)
{
	float sy = sqrt(trans[0][0] * trans[0][0] + trans[0][1] * trans[0][1]);
	
	//判断β是否为正负90°
	if (sy >= 1e-6)   //β不是正负90°
	{
		angle_x = atan2(trans[1][2], trans[2][2]);
		angle_y = atan2(-trans[0][2], sy);
		angle_z = atan2(trans[0][1], trans[0][0]);
	}
	else              //β是正负90°
	{
		angle_x = atan2(-trans[2][1], trans[1][1]);
		angle_y = atan2(-trans[0][2], sy);
		angle_z = 0;
	}
	//trans_x = glm::rotate(glm::mat4(1.0f), angle_x, x); trans_y = glm::rotate(glm::mat4(1.0f), angle_y, y); trans_z = glm::rotate(glm::mat4(1.0f), angle_z, z);
	angle_x = double(angle_x * 180.0) / PI; angle_y = double(angle_y * 180.0) / PI; angle_z = double(angle_z * 180.0) / PI;
	rotate_x.Format(_T("%.4f"), angle_x); rotate_y.Format(_T("%.4f"), angle_y); rotate_z.Format(_T("%.4f"), angle_z);
	trans_all = trans;
	//trans_all = trans_z * (trans_y * trans_x);
}
//开始调整原点
void AddCoord::OnButtonPoint()
{
	ActivePoint = PointType::center;
}
//开始调整轴1
void AddCoord::OnButtonFirstAxis()
{
	ActivePoint = PointType::FirstAxis;
}
//开始调整轴2
void AddCoord::OnButtonSecondAxis()
{
	ActivePoint = PointType::SecondAxis;
}
//以下为撤销和反向的响应函数
void AddCoord::OnButtonPointUndo()
{
	UpdateOriginData(originpoint.back());
	originpoint.erase(originpoint.end() - 1);
	SendMessage(WM_PAINT, 0, 0);
}
void AddCoord::OnButtonFirstAxisUndo()
{
	glm::vec3 active_x = FirstAxis.back(); glm::vec3 active_y = SecondAxis.back();
	glm::mat4 trans = CSelectType::rotate(x, active_x,y,active_y);
	UpdateXrayData(active_x); UpdateYrayData(active_y);
	FirstAxis.erase(FirstAxis.end() - 1); SecondAxis.erase(SecondAxis.end() - 1);
	//是否需要二步旋转
	UpdateAngleData(trans);
	UpdateData(false);
	SendMessage(WM_PAINT, 0, 0);
}
void AddCoord::OnButtonSecondAxisUndo()
{
	glm::vec3 active_x = FirstAxis.back(); glm::vec3 active_y = SecondAxis.back();
	glm::mat4 trans = CSelectType::rotate(y, active_y, x, active_x);
	UpdateXrayData(active_x); UpdateYrayData(active_y);
	SecondAxis.erase(SecondAxis.end() - 1); FirstAxis.erase(FirstAxis.end() - 1);
	UpdateAngleData(trans);
	UpdateData(false);
	SendMessage(WM_PAINT, 0, 0);
}
void AddCoord::OnButtonFirstAxisRVS()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	glm::vec3 xray = pView->add_coord.Xray;
	UpdateXrayData(-xray); 
	glm::mat4 trans = CSelectType::rotate(x, -xray, y, pView->add_coord.Yray);
	UpdateAngleData(trans);
	UpdateData(false);
}
void AddCoord::OnButtonSecondAxisRVS()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	glm::vec3 yray = pView->add_coord.Yray;
	UpdateYrayData(-yray);
	glm::mat4 trans = CSelectType::rotate(y, -yray, x, pView->add_coord.Xray);
	UpdateAngleData(trans); 
	UpdateData(false);
}

//鼠标点选输入点
void AddCoord::InputPoint(glm::vec3 point)
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	glm::vec3 newx;//点对应的三角片面法向量
	glm::vec3 newy;
	glm::mat4 trans;
	auto& add_coord = pView->add_coord;
	glm::vec3 activeorigin = add_coord.centerpos;
	glm::vec3 activeX = add_coord.Xray;
	glm::vec3 activeY = add_coord.Yray;
	switch (ActivePoint)
	{
	case PointType::center:
		originpoint.push_back(activeorigin);
		UpdateOriginData(point);
		//add_coord.centerpos = temp;
		break;
	case PointType::FirstAxis:
		if (pView->boxpoint(point))
		{
			FirstAxis.push_back(activeX);
			SecondAxis.push_back(activeY);
			newx = pView->ActiveSelect.SearchNormal(point);
			trans = CSelectType::rotate(activeX, newx);
			newy = glm::vec3(trans * glm::vec4(activeY, 1.0f));
			trans = trans * trans_all;
			UpdateXrayData(newx); UpdateYrayData(newy); UpdateAngleData(trans);
			//add_coord.Xray = ActiveSelect.SearchNormal(temp);
		}
		break;
	case PointType::SecondAxis:
		if (pView->boxpoint(point))
		{
			FirstAxis.push_back(activeX);
			SecondAxis.push_back(activeY);
			newy = pView->ActiveSelect.SearchNormal(point);
			trans = CSelectType::rotate(activeY, newy);
			newx = glm::vec3(trans * glm::vec4(activeX, 1.0f));
			trans = trans * trans_all;
			UpdateXrayData(newx); UpdateYrayData(newy); UpdateAngleData(trans);
			//add_coord.Yray = ActiveSelect.SearchNormal(temp);
		}		
		break;
	default:
		break;
	}	
	UpdateData(false);
	SendMessage(WM_PAINT, 0, 0);
}
//控件数据调整响应函数
void AddCoord::OnEnChangeEditPointX()
{
	UpdateData();
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->add_coord.centerpos.x = _tstof(pointx);
}

void AddCoord::OnEnChangeEditPointY()
{
	UpdateData();
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->add_coord.centerpos.y = _tstof(pointy);
}

void AddCoord::OnEnChangeEditPointZ()
{
	UpdateData();
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->add_coord.centerpos.z = _tstof(pointz);
}

void AddCoord::OnEnChangeEditXrayX()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	UpdateData();
	glm::vec3 firstray = pView->add_coord.Xray;
	ModifyFirstray(glm::vec3(_tstof(firstray_x), firstray.y, firstray.z));
	//firstray_x.Format("%.4f", _tstof(firstray_x));
}

void AddCoord::OnEnChangeEditXrayY()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	UpdateData();
	glm::vec3 firstray = pView->add_coord.Xray;
	ModifyFirstray(glm::vec3(firstray.x, _tstof(firstray_y), firstray.z));
	//firstray_y.Format("%.4f", _tstof(firstray_y));
}

void AddCoord::OnEnChangeEditXrayZ()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	UpdateData();
	glm::vec3 firstray = pView->add_coord.Xray;
	ModifyFirstray(glm::vec3(firstray.x, firstray.y, _tstof(firstray_z)));
	//firstray_z.Format("%.4f", _tstof(firstray_z));
}

void AddCoord::OnEnChangeEditYrayX()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	UpdateData();
	glm::vec3 secondray = pView->add_coord.Yray;
	ModifySecondray(glm::vec3(_tstof(secondray_x), secondray.y, secondray.z));
	//secondray_x.Format("%.4f", _tstof(secondray_x));
}

void AddCoord::OnEnChangeEditYrayY()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	UpdateData();
	glm::vec3 secondray = pView->add_coord.Yray;
	ModifySecondray(glm::vec3(secondray.z, _tstof(secondray_y), secondray.z));
	//secondray_y.Format("%.4f", _tstof(secondray_y));
}

void AddCoord::OnEnChangeEditYrayZ()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	UpdateData();
	glm::vec3 secondray = pView->add_coord.Yray;
	ModifySecondray(glm::vec3(secondray.y, secondray.y, _tstof(secondray_z)));
	//secondray_z.Format("%.4f", _tstof(secondray_z));
}

void AddCoord::OnEnChangeEditAngleX()
{
	UpdateData();
	//glm::vec3 xray = pView->add_coord.Xray;
	float angle = _tstof(rotate_x) - angle_x;
	angle = (float)angle * PI / 180 ;
	trans_all = glm::rotate(glm::mat4(1.0f), angle, x) * trans_all;
	angle_x = _tstof(rotate_x);
	//glm::mat4 trans = trans_z * trans_y * trans_x;
	//rotate_x.Format("%.4f", _tstof(rotate_x));
	glm::vec3 yray = trans_all * glm::vec4(y, 1.0f);
	glm::vec3 xray = trans_all * glm::vec4(x, 1.0f);
	UpdateXrayData(xray); UpdateYrayData(yray);
	UpdateData(false);
}

void AddCoord::OnEnChangeEditAngleY()
{
	UpdateData();
	//glm::vec3 yray = pView->add_coord.Yray;
	float angle = _tstof(rotate_y) - angle_y;
	angle = (float)angle * PI / 180;
	trans_all = glm::rotate(glm::mat4(1.0f), angle, y) * trans_all;
	angle_y = _tstof(rotate_y);
	//trans_y = glm::rotate(glm::mat4(1.0f), angle, y);
	//glm::mat4 trans = trans_z * trans_y * trans_x;
	//rotate_y.Format("%.4f", _tstof(rotate_y));
	glm::vec3 xray = trans_all * glm::vec4(x, 1.0f);
	glm::vec3 yray = trans_all * glm::vec4(y, 1.0f);
	UpdateXrayData(xray); UpdateYrayData(yray);
	UpdateData(false);
}

void AddCoord::OnEnChangeEditAngleZ()
{
	UpdateData();
	//glm::vec3 zray = pView->add_coord.Zray;
	float angle = _tstof(rotate_z) - angle_z;
	angle = (float)angle * PI / 180;
	//trans_z = glm::rotate(glm::mat4(1.0f), angle, z);
	//rotate_z.Format("%.4f", _tstof(rotate_z));
	//glm::mat4 trans = trans_z * trans_y * trans_x;
	trans_all= glm::rotate(glm::mat4(1.0f), angle, z) * trans_all;
	angle_z = _tstof(rotate_z);
	glm::vec3 xray = trans_all * glm::vec4(x, 1.0f);
	glm::vec3 yray = trans_all * glm::vec4(y, 1.0f);
	UpdateXrayData(xray); UpdateYrayData(yray);
	UpdateData(false);
}

//更新坐标系原点和轴向
void AddCoord::UpdateCoord()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	pView->add_coord.SetAxis(0, FirstAxis.back());
	pView->add_coord.SetAxis(1, SecondAxis.back()); 
	pView->add_coord.SetAxis(2, glm::cross(FirstAxis.back(), SecondAxis.back()));
}
void AddCoord::OnButtonFirstrayX()
{
	ModifyFirstray(x);
}
void AddCoord::OnButtonFirstrayY()
{
	ModifyFirstray(y);
}
void AddCoord::OnButtonFirstrayZ()
{
	ModifyFirstray(z);
}
void AddCoord::OnButtonSecondrayX()
{
	ModifySecondray(x);
}
void AddCoord::OnButtonSecondrayY()
{
	ModifySecondray(y);
}
void AddCoord::OnButtonSecondrayZ()
{
	ModifySecondray(z);
}

void AddCoord::ModifyFirstray(glm::vec3 norm)
{
	//CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	//glm::mat4 trans = SelectType::rotate(pView->add_coord.Xray, norm);
	glm::mat4 trans = CSelectType::rotate(x, norm);
	UpdateXrayData(norm);
	//glm::vec3 yray = trans * glm::vec4(pView->add_coord.Yray, 1.0f);
	glm::vec3 yray = trans * glm::vec4(y, 1.0f);
	UpdateYrayData(yray);
	UpdateAngleData(trans);
	UpdateData(false);
}

void AddCoord::ModifySecondray(glm::vec3 norm)
{
	//CStl3DLasetView* pView = (CStl3DLasetView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1);
	//glm::mat4 trans = SelectType::rotate(pView->add_coord.Yray, norm);
	glm::mat4 trans = CSelectType::rotate(y, norm);
	UpdateYrayData(norm);
	//glm::vec3 xray = trans * glm::vec4(pView->add_coord.Xray, 1.0f);
	glm::vec3 xray = trans * glm::vec4(x, 1.0f);
	UpdateXrayData(xray);
	UpdateAngleData(trans);
	UpdateData(false);
}

//控件初始化
void AddCoord::BtnCreate()
{
	CreateBtn(m_point, ID_BTNPOINT, _T("原点"), _T("原点"), _T(""));
	CreateBtn(m_pointUndo, IDB_POINTUNDO, _T(""), _T("原点 RESET"), _T("reset.png"));
	CreateBtn(m_Done, IDB_DONE, _T("OK"), _T("OK"), _T(""));

	CreateBtn(m_firstray, IDB_BTNRAY1, _T("轴1"), _T("轴1"), _T(""));
	CreateBtn(m_firstrayX, IDB_BTNRAY1X, _T("X"), _T("X"), _T(""));
	CreateBtn(m_firstrayY, IDB_BTNRAY1Y, _T("Y"), _T("Y"), _T(""));
	CreateBtn(m_firstrayZ, IDB_BTNRAY1Z, _T("Z"), _T("Z"), _T(""));
	CreateBtn(m_firstrayrvs, IDB_BTNRAY1RVS, _T(""), _T("REVERSE 轴1"), _T("reverse.png"));
	CreateBtn(m_firstrayUndo, IDB_FIRSTUNDO, _T(""), _T("轴1 RESET"), _T("reset.png"));

	CreateBtn(m_secondray, IDB_BTNRAY2, _T("轴2"), _T("轴2"), _T(""));
	CreateBtn(m_secondrayX, IDB_BTNRAY2X, _T("X"), _T("X"), _T(""));
	CreateBtn(m_secondrayY, IDB_BTNRAY2Y, _T("Y"), _T("Y"), _T(""));
	CreateBtn(m_secondrayZ, IDB_BTNRAY2Z, _T("Z"), _T("Z"), _T(""));
	CreateBtn(m_secondrayrvs, IDB_BTNRAY2RVS, _T(""), _T("REVERSE 轴2"), _T("reverse.png"));
	CreateBtn(m_secondrayUndo, IDB_SECONDUNDO, _T(""), _T("轴2 RESET"), _T("reset.png"));
	////////////////////////////////////////////
	m_combox.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, CRect(60, 10, 170, 30), this, ID_COMBOX);
	m_combox.InsertString(0, _T("原点&轴")); m_combox.InsertString(1, _T("原点&回转"));
	m_combox.SetCurSel(0);
	m_Input.Create(_T("输入"), WS_CHILD | WS_VISIBLE, CRect(5, 14, 55, 30), this);
	
	m_showpointx.Create(_T("X"), WS_CHILD | WS_VISIBLE, CRect(15, 70, 25, 90), this);
	m_showpointy.Create(_T("Y"), WS_CHILD | WS_VISIBLE, CRect(15, 95, 25, 115), this);
	m_showpointz.Create(_T("Z"), WS_CHILD | WS_VISIBLE, CRect(15, 120, 25, 140), this);
	m_pointx.Create(WS_CHILD | WS_VISIBLE, CRect(45, 70, 145, 90), this, ID_POINTX);
	m_pointy.Create(WS_CHILD | WS_VISIBLE, CRect(45, 95, 145, 115), this, ID_POINTY);
	m_pointz.Create(WS_CHILD | WS_VISIBLE, CRect(45, 120, 145, 140), this, ID_POINTZ);
	m_Spinpointx.Create(WS_CHILD | WS_VISIBLE, CRect(145, 70, 185, 90), this, ID_SPINPX);
	m_Spinpointy.Create(WS_CHILD | WS_VISIBLE, CRect(145, 95, 220, 115), this, ID_SPINPY);
	m_Spinpointz.Create(WS_CHILD | WS_VISIBLE, CRect(145, 120, 220, 140), this, ID_SPINPZ);
	m_Spinpointx.SetBuddy(GetDlgItem(ID_POINTX)); m_Spinpointy.SetBuddy(GetDlgItem(ID_POINTY)); m_Spinpointz.SetBuddy(GetDlgItem(ID_POINTZ));

	//GetDlgItem(IDB_POINTUNDO)->EnableWindow(false);

	m_showFirstrayx.Create(_T("X"), WS_CHILD | WS_VISIBLE, CRect(15, 175, 25, 195), this);
	m_showFirstrayy.Create(_T("Y"), WS_CHILD | WS_VISIBLE, CRect(15, 200, 25, 220), this);
	m_showFirstrayz.Create(_T("Z"), WS_CHILD | WS_VISIBLE, CRect(15, 225, 25, 245), this);
	m_Firstrayx.Create(WS_CHILD | WS_VISIBLE, CRect(45, 175, 135, 195), this, ID_EDITFIRSTX);
	m_Firstrayy.Create(WS_CHILD | WS_VISIBLE, CRect(45, 200, 135, 220), this, ID_EDITFIRSTY);
	m_Firstrayz.Create(WS_CHILD | WS_VISIBLE, CRect(45, 225, 135, 245), this, ID_EDITFIRSTZ);
	m_SpinFirstrayx.Create(WS_CHILD | WS_VISIBLE, CRect(135, 175, 175, 195), this, ID_SPINX1);
	m_SpinFirstrayy.Create(WS_CHILD | WS_VISIBLE, CRect(135, 200, 175, 220), this, ID_SPINY1);
	m_SpinFirstrayz.Create(WS_CHILD | WS_VISIBLE, CRect(135, 225, 175, 245), this, ID_SPINZ1);
	m_SpinFirstrayx.SetBuddy(GetDlgItem(ID_EDITFIRSTX)); m_SpinFirstrayy.SetBuddy(GetDlgItem(ID_EDITFIRSTY)); m_SpinFirstrayz.SetBuddy(GetDlgItem(ID_EDITFIRSTZ));
	//GetDlgItem(IDB_FIRSTUNDO)->EnableWindow(false); GetDlgItem(IDB_BTNRAY1RVS)->EnableWindow(false);

	m_showSecondrayx.Create(_T("X"), WS_CHILD | WS_VISIBLE, CRect(15, 280, 25, 300), this);
	m_showSecondrayy.Create(_T("Y"), WS_CHILD | WS_VISIBLE, CRect(15, 305, 25, 325), this);
	m_showSecondrayz.Create(_T("Z"), WS_CHILD | WS_VISIBLE, CRect(15, 330, 25, 350), this);
	m_Secondrayx.Create(WS_CHILD | WS_VISIBLE, CRect(45, 280, 135, 300), this, ID_EDITSECONDX);
	m_Secondrayy.Create(WS_CHILD | WS_VISIBLE, CRect(45, 305, 135, 325), this, ID_EDITSECONDY);
	m_Secondrayz.Create(WS_CHILD | WS_VISIBLE, CRect(45, 330, 135, 350), this, ID_EDITSECONDZ);
	m_SpinSecondrayx.Create(WS_CHILD | WS_VISIBLE, CRect(135, 280, 175, 300), this, ID_SPINX2);
	m_SpinSecondrayy.Create(WS_CHILD | WS_VISIBLE, CRect(135, 305, 175, 325), this, ID_SPINY2);
	m_SpinSecondrayz.Create(WS_CHILD | WS_VISIBLE, CRect(135, 330, 175, 350), this, ID_SPINZ2);
	m_SpinSecondrayx.SetBuddy(GetDlgItem(ID_EDITSECONDX)); m_SpinSecondrayy.SetBuddy(GetDlgItem(ID_EDITSECONDY)); m_SpinSecondrayz.SetBuddy(GetDlgItem(ID_EDITSECONDZ));
	//GetDlgItem(IDB_SECONDUNDO)->EnableWindow(false); GetDlgItem(IDB_BTNRAY2RVS)->EnableWindow(false);

	m_rotate.Create(_T("回转"), WS_CHILD | WS_VISIBLE, CRect(10, 140, 90, 160), this);
	m_showRotatex.Create(_T("X"), WS_CHILD | WS_VISIBLE, CRect(15, 165, 25, 185), this);
	m_showRotatey.Create(_T("Y"), WS_CHILD | WS_VISIBLE, CRect(15, 190, 25, 210), this);
	m_showRotatez.Create(_T("Z"), WS_CHILD | WS_VISIBLE, CRect(15, 215, 25, 235), this);
	m_Rotatex.Create(WS_CHILD | WS_VISIBLE, CRect(45, 165, 135, 185), this, ID_EDITROTATEX);
	m_Rotatey.Create(WS_CHILD | WS_VISIBLE, CRect(45, 190, 135, 210), this, ID_EDITROTATEY);
	m_Rotatez.Create(WS_CHILD | WS_VISIBLE, CRect(45, 215, 135, 235), this, ID_EDITROTATEZ);
	m_SpinRotatex.Create(WS_CHILD | WS_VISIBLE, CRect(135, 165, 175, 185), this, ID_SPINX3);
	m_SpinRotatey.Create(WS_CHILD | WS_VISIBLE, CRect(135, 190, 175, 210), this, ID_SPINY3);
	m_SpinRotatez.Create(WS_CHILD | WS_VISIBLE, CRect(135, 215, 175, 235), this, ID_SPINZ3);
	m_SpinRotatex.SetBuddy(GetDlgItem(ID_EDITROTATEX)); m_SpinRotatey.SetBuddy(GetDlgItem(ID_EDITROTATEY)); m_SpinRotatez.SetBuddy(GetDlgItem(ID_EDITROTATEZ));

	double upper = 1 * pow(10, 15);
	m_SpinFirstrayx.SetBase(10); m_SpinFirstrayy.SetBase(10); m_SpinFirstrayz.SetBase(10);
	m_SpinSecondrayx.SetBase(10); m_SpinSecondrayy.SetBase(10); m_SpinSecondrayz.SetBase(10);
	m_Spinpointx.SetBase(10); m_Spinpointy.SetBase(10); m_Spinpointz.SetBase(10); 
	m_SpinRotatex.SetBase(10); m_SpinRotatey.SetBase(10); m_SpinRotatez.SetBase(10);

	ComboxChange();
}
//控件排列
void AddCoord::ReSize()
{
	if (!m_secondrayZ.GetSafeHwnd())
	{
		return;
	}
	float amplify = 0.68;
	SetAmplify(amplify);

	CRect rcBtn;
	m_point.GetWindowRect(rcBtn);
	int SbtnWidth = int(rcBtn.Width() * amplify / 2.0);
	int SbtnHeight = int(rcBtn.Height() * amplify / 2.8);

	CPoint start = CPoint(1, 35);
	CRect rc = CRect(start, CSize(SbtnWidth, SbtnHeight));
	m_point.MoveWindow(rc);

	int btnDist = SbtnWidth + 1;
	rc.OffsetRect(btnDist, 0);
	m_pointUndo.MoveWindow(rc);
	rc.OffsetRect(btnDist * 3, 0);
	m_Done.MoveWindow(rc);

	start = CPoint(1, 140);
	//SbtnWidth /= 1.4;
	rc = CRect(start, CSize(SbtnWidth, SbtnHeight));
	m_firstray.MoveWindow(rc);

	btnDist = SbtnWidth + 1;
	rc.OffsetRect(btnDist, 0);
	m_firstrayX.MoveWindow(rc);
	rc.OffsetRect(btnDist, 0);
	m_firstrayY.MoveWindow(rc);
	rc.OffsetRect(btnDist, 0);
	m_firstrayZ.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_firstrayrvs.MoveWindow(rc);
	rc.OffsetRect(btnDist, 0);
	m_firstrayUndo.MoveWindow(rc);

	start = CPoint(1, 245);
	//SbtnWidth /= 1.4;
	rc = CRect(start, CSize(SbtnWidth, SbtnHeight));
	m_secondray.MoveWindow(rc);

	btnDist = SbtnWidth + 1;
	rc.OffsetRect(btnDist, 0);
	m_secondrayX.MoveWindow(rc);
	rc.OffsetRect(btnDist, 0);
	m_secondrayY.MoveWindow(rc);
	rc.OffsetRect(btnDist, 0);
	m_secondrayZ.MoveWindow(rc);

	rc.OffsetRect(btnDist, 0);
	m_secondrayrvs.MoveWindow(rc);
	rc.OffsetRect(btnDist, 0);
	m_secondrayUndo.MoveWindow(rc);

}

void AddCoord::SetAmplify(float amplify)
{
	m_point.SetAmplify(amplify); m_Done.SetAmplify(amplify); m_firstray.SetAmplify(amplify); m_secondray.SetAmplify(amplify);
	m_firstrayX.SetAmplify(amplify); m_secondrayX.SetAmplify(amplify);
	m_firstrayY.SetAmplify(amplify); m_secondrayY.SetAmplify(amplify);
	m_firstrayZ.SetAmplify(amplify); m_secondrayZ.SetAmplify(amplify);
	amplify /= 3.8;
	m_pointUndo.SetAmplify(amplify); m_firstrayUndo.SetAmplify(amplify); m_secondrayUndo.SetAmplify(amplify);
	m_firstrayrvs.SetAmplify(amplify); m_secondrayrvs.SetAmplify(amplify);
}

void AddCoord::CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon)
{
	btn.Create(ctrlid, CPoint(0, 0), this);
	btn.SetToolTip(tooltip);
	btn.SetWindowText(text);
	btn.SetIcon(icon);
}
//不同坐标系建立方式对应不同控件显示，以下为控件显示切换
void AddCoord::ShowAngleCtrl(int flag)
{
	m_showRotatex.ShowWindow(flag); m_showRotatey.ShowWindow(flag); m_showRotatez.ShowWindow(flag);
	m_rotate.ShowWindow(flag);
	m_Rotatex.ShowWindow(flag); m_Rotatey.ShowWindow(flag); m_Rotatez.ShowWindow(flag);
	m_SpinRotatex.ShowWindow(flag); m_SpinRotatey.ShowWindow(flag); m_SpinRotatez.ShowWindow(flag);
}

void AddCoord::ShowAxisCtrl(int flag)
{
	m_showFirstrayx.ShowWindow(flag); m_showFirstrayy.ShowWindow(flag); m_showFirstrayz.ShowWindow(flag);
	m_firstray.ShowWindow(flag); m_firstrayX.ShowWindow(flag); m_firstrayY.ShowWindow(flag); m_firstrayZ.ShowWindow(flag);
	m_firstrayrvs.ShowWindow(flag); m_firstrayUndo.ShowWindow(flag); m_Firstrayx.ShowWindow(flag);
	m_Firstrayx.ShowWindow(flag); m_Firstrayy.ShowWindow(flag); m_Firstrayz.ShowWindow(flag);
	m_SpinFirstrayx.ShowWindow(flag); m_SpinFirstrayy.ShowWindow(flag); m_SpinFirstrayz.ShowWindow(flag);
	//////
	m_showSecondrayx.ShowWindow(flag); m_showSecondrayy.ShowWindow(flag); m_showSecondrayz.ShowWindow(flag);
	m_secondray.ShowWindow(flag); m_secondrayX.ShowWindow(flag); m_secondrayY.ShowWindow(flag); m_secondrayZ.ShowWindow(flag);
	m_secondrayrvs.ShowWindow(flag); m_secondrayUndo.ShowWindow(flag);
	m_Secondrayx.ShowWindow(flag); m_Secondrayy.ShowWindow(flag); m_Secondrayz.ShowWindow(flag);
	m_SpinSecondrayx.ShowWindow(flag); m_SpinSecondrayy.ShowWindow(flag); m_SpinSecondrayz.ShowWindow(flag);
}

void AddCoord::ShowPointCtrl(int flag)
{
	m_point.ShowWindow(flag); m_pointUndo.ShowWindow(flag);
	m_showpointx.ShowWindow(flag); m_showpointy.ShowWindow(flag); m_showpointz.ShowWindow(flag);
	m_pointx.ShowWindow(flag); m_pointy.ShowWindow(flag); m_pointz.ShowWindow(flag);
	m_Spinpointx.ShowWindow(flag); m_Spinpointy.ShowWindow(flag); m_Spinpointz.ShowWindow(flag);
}

//激活坐标系
void AddCoord::CoordDone()
{
	CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
	CStl3DLasetDoc* pDoc = GetDocument();
	glm::mat4 trans = pView->add_coord.SaveCoord();
	pDoc->pSTLModel->rotate(trans);
	pView->add_coord.ClearAllData(); pView->m_addcoord = false;
	pView->ActiveSelect.SwitchSelectFuc(SelectState::Null);
	CMainFrame* pFrame = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
	pFrame->SwitchFunction(1);
	//::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_AddCoordView->GetSafeHwnd(), WM_PAINT, 0, 0);
	::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->GetSafeHwnd(), WM_PAINT, 0, 0);
	pView->SetUpdate(DrawType::stl);
}
