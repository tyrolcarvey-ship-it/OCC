#include "stdafx.h"
#include "OpenFileView.h"
#include "MainFrm.h"
#include "Stl3DLasetDoc.h"
#include "COccView.h"
#include <STEPCAFControl_Reader.hxx>
#include <XCAFApp_Application.hxx>
#include <XCAFDoc_DocumentTool.hxx>
#include <XCAFDoc_ShapeTool.hxx>
#include <TDocStd_Document.hxx>
#include <TDataStd_Name.hxx>
#include <AIS_Shape.hxx>
#include <Quantity_Color.hxx>
#include <BRepPrimAPI_MakeSphere.hxx>
#include <BRepExtrema_ExtPC.hxx>
#include <BRepIntCurveSurface_Inter.hxx>
#include "Stl3DLaset.h"

IMPLEMENT_DYNCREATE(OpenFileView, CView)

void OpenFileView::OnDraw(CDC* /*pDC*/)
{
    // TODO: 在此添加专用代码和/或调用基类
}

BEGIN_MESSAGE_MAP(OpenFileView, CView)
    ON_WM_CREATE()
    ON_BN_CLICKED(IDC_BTN_OPEN_SCAN, OnButtonScan)
    ON_BN_CLICKED(IDC_BTN_OPEN_3D, OnButton3D)
    ON_BN_CLICKED(IDC_BTN_PROBE, OnButtonProbe)
    ON_BN_CLICKED(IDC_BTN_SAVE, OnButtonSaveSTL)
    ON_BN_CLICKED(IDC_BTN_PCD2STL, OnButtonPCD2STL)
    //ON_BN_CLICKED(IDC_BTN_COMPARE, OnButtonCompare)
    ON_BN_CLICKED(IDC_BTN_START, OnButtonStartCollecting)
    ON_BN_CLICKED(IDC_BTN_CANCEL, OnButtonCancelCollecting)
    //ON_BN_CLICKED(IDC_BTN_PAUSE,OnButtonDelProbe)
    ON_BN_CLICKED(IDC_BTN_PAUSE, OnButtonPause)
    ON_BN_CLICKED(IDC_BTN_REPORT, OnButtonReport)
    ON_BN_CLICKED(IDC_BTN_CLEAR, OnButtonClear)
    ON_WM_TIMER()
END_MESSAGE_MAP()

OpenFileView::OpenFileView()
{
    m_bProbeMoving
        = false;
    m_nMoveIndex
        = 0;
    m_nAnimationTimer
        = 0;
    m_fMoveProgress
        = 0.0f;

    // 硬编码6个点的坐标（单位：毫米）
    // 示例坐标，可以根据实际情况修改
    m_MovePoints
        .clear();
    m_MovePoints
        .push_back(gp_Pnt(0, 0, 0));       // 点1
    m_MovePoints
        .push_back(gp_Pnt(100, 0, 0));     // 点2
    m_MovePoints
        .push_back(gp_Pnt(100, 100, 0));   // 点3
    m_MovePoints
        .push_back(gp_Pnt(0, 100, 0));     // 点4
    m_MovePoints
        .push_back(gp_Pnt(0, 0, 50));      // 点5 - 向上移动
    m_MovePoints
        .push_back(gp_Pnt(50, 50, 50));    // 点6 - 对角线移动

    // 或者使用更复杂的路径
    // m_MovePoints.push_back(gp_Pnt(0, 0, 0));
    // m_MovePoints.push_back(gp_Pnt(50, 0, 0));
    // m_MovePoints.push_back(gp_Pnt(50, 50, 0));
    // m_MovePoints.push_back(gp_Pnt(0, 50, 0));
    // m_MovePoints.push_back(gp_Pnt(0, 0, 25));
    // m_MovePoints.push_back(gp_Pnt(25, 25, 25));
}

//标准软件停止后，3d软件按钮置灰及恢复
void BtnCallBack()
{
    //SelectedFeature* pList = (SelectedFeature*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(1, 0);
    OpenFileView* pView = (OpenFileView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd.GetPane(0, 0);
    pView->m_btnStartCollecting.EnableWindow(TRUE);
    pView->m_btnCancelCollecting.EnableWindow(FALSE);
    pView->m_btnPause.EnableWindow(FALSE);
    //pView->m_btnReport.EnableWindow(FALSE);
    pView->m_btnOpenScan.EnableWindow(TRUE);
    pView->m_btnOpen3D.EnableWindow(TRUE);
    pView->m_btnProbe.EnableWindow(TRUE);
    pView->m_btnSave.EnableWindow(TRUE);
    pView->m_btnPCD2STL.EnableWindow(TRUE);
}

//标准软件开始打点，3d软件开始接收并显示后设置数据可清除
void ClrCallBack()
{
    OpenFileView* pView = (OpenFileView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd.GetPane(0, 0);
    pView->m_btnClear.EnableWindow(TRUE);
}
//标准软件和3d软件切换显示
void Switch2d3d(BOOL isOver)
{
    //((CMainFrame*)AfxGetMainWnd())->OnSwitch3D2D();
    OpenFileView* pView = (OpenFileView*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd.GetPane(0, 0);
    if (!isOver)
    {
        SetTimer(pView->GetSafeHwnd(), 2, 1000, NULL);
    }
}
int OpenFileView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CView::OnCreate(lpCreateStruct) == -1)
        return -1;

    // TODO:  在此添加您专用的创建代码

    BtnCreate();
    ReSize();
    m_btnPause.EnableWindow(FALSE);
    m_btnCancelCollecting.EnableWindow(FALSE);
    //m_btnReport.EnableWindow(FALSE);
    //m_btnCompare.EnableWindow(FALSE);
    m_btnClear.EnableWindow(FALSE);

    return 0;
}

void OpenFileView::BtnCreate()
{
    // 修改按钮创建代码，添加BS_OWNERDRAW样式
    DWORD dwStyle = WS_CHILD | WS_VISIBLE | BS_OWNERDRAW;
    m_btnOpenScan.Create(IDC_BTN_OPEN_SCAN, CPoint(0, 0), this);
    m_btnOpenScan.SetToolTip(_T("导入扫描文件\r\n"));
    //m_btnOpenScan.SetWindowText(_T("导入扫描文件"));
    m_btnOpenScan.SetIcon(_T("9350879.png"));
    m_btnOpen3D.Create(IDC_BTN_OPEN_3D, CPoint(0, 0), this);
    m_btnOpen3D.SetToolTip(_T("导入3D文件"));
    //m_btnOpen3D.SetWindowText(_T("导入3D文件"));
    m_btnOpen3D.SetIcon(_T("8945510.png"));
    m_btnProbe.Create(IDC_BTN_PROBE, CPoint(0, 0), this);
    m_btnProbe.SetToolTip(_T("加载探头"));
    //m_btnProbe.SetWindowText(_T("加载探头"));
    m_btnProbe.SetIcon(_T("6938220.png"));
    m_btnSave.Create(IDC_BTN_SAVE, CPoint(0, 0), this);
    m_btnSave.SetToolTip(_T("保存文件"));
    //m_btnSave.SetWindowText(_T("保    存"));
    m_btnSave.SetIcon(_T("7899684.png"));
    m_btnPCD2STL.Create(IDC_BTN_PCD2STL, CPoint(0, 0), this);
    m_btnPCD2STL.SetToolTip(_T("PCD2STL"));
    //m_btnPCD2STL.SetWindowText(_T("PCD2STL"));
    m_btnPCD2STL.SetIcon(_T("8352464.png"));
    /*m_btnCompare.Create(IDC_BTN_COMPARE, CPoint(0, 0), this);
    m_btnCompare.SetToolTip(_T("数据比对"));*/
    //m_btnCompare.SetIcon(".png");
    m_btnStartCollecting.Create(IDC_BTN_START, CPoint(0, 0), this);
    m_btnStartCollecting.SetToolTip(_T("开始扫描"));
    m_btnStartCollecting.SetIcon("离散扫描.png");
    m_btnCancelCollecting.Create(IDC_BTN_CANCEL, CPoint(0, 0), this);
    m_btnCancelCollecting.SetToolTip(_T("结束扫描"));
    m_btnCancelCollecting.SetIcon("取消扫描.png");
    m_btnPause.Create(IDC_BTN_PAUSE, CPoint(0, 0), this);
    m_btnPause.SetToolTip(_T("暂停/继续"));
    m_btnPause.SetIcon("暂停继续.png");
    m_btnReport.Create(IDC_BTN_REPORT, CPoint(0, 0), this);
    m_btnReport.SetToolTip(_T("生成报告"));
    m_btnReport.SetIcon(_T("报告.png"));

    m_btnClear.Create(IDC_BTN_CLEAR, CPoint(0, 0), this);
    m_btnClear.SetToolTip(_T("清除报表数据"));
    m_btnClear.SetIcon(_T("清除数据.png"));
}
void OpenFileView::ReSize()
{
    if (!m_btnOpenScan.GetSafeHwnd())
    {
        return;
    }

    float amplify = 0.28;
    //ICON图标和文字同时缩小.
    m_btnOpenScan.SetAmplify(amplify);
    m_btnOpen3D.SetAmplify(amplify);
    m_btnProbe.SetAmplify(amplify);
    m_btnSave.SetAmplify(amplify);
    m_btnPCD2STL.SetAmplify(amplify);
    //m_btnCompare.SetAmplify(amplify);
    m_btnStartCollecting.SetAmplify(0.25);
    m_btnCancelCollecting.SetAmplify(0.25);
    m_btnPause.SetAmplify(0.25);
    m_btnReport.SetAmplify(0.25);
    m_btnClear.SetAmplify(0.25);
    CRect rc_btn;
    m_btnOpenScan.GetWindowRect(rc_btn);
    int btnWidth = int(rc_btn.Width() * amplify * 1.2);
    int btnHeight = int(rc_btn.Height() * amplify);
    CPoint start(0, 0);
    CRect rc;
    rc = CRect(start, CSize(btnWidth, btnHeight));
    m_btnOpenScan.MoveWindow(rc);

    int btnDist = btnWidth + 1;
    rc.OffsetRect(btnDist, 0);
    m_btnOpen3D.MoveWindow(rc);

    rc.OffsetRect(btnDist, 0);
    m_btnProbe.MoveWindow(rc);

    rc.OffsetRect(btnDist, 0);
    m_btnSave.MoveWindow(rc);

    rc.OffsetRect(btnDist, 0);
    m_btnPCD2STL.MoveWindow(rc);
    /*rc.OffsetRect(btnDist, 0);
    m_btnCompare.MoveWindow(rc);*/

    rc.OffsetRect(btnDist, 0);
    m_btnStartCollecting.MoveWindow(rc);

    rc.OffsetRect(btnDist, 0);
    m_btnCancelCollecting.MoveWindow(rc);

    rc.OffsetRect(btnDist, 0);
    m_btnPause.MoveWindow(rc);

    rc.OffsetRect(btnDist, 0);
    m_btnReport.MoveWindow(rc);

    rc.OffsetRect(btnDist, 0);
    m_btnClear.MoveWindow(rc);
}


void OpenFileView::OnButton3D()
{
    CStl3DLasetDoc* pDoc = GetDocument();
    /*switch (((CMainFrame*)AfxGetMainWnd())->GetActiveView()) {
    case ActiveView::OccView:

        ((CMainFrame*)AfxGetMainWnd())->m_OccView->
    }*/

    pDoc->OnFile3Ddata();
}

void OpenFileView::OnButtonScan()
{
    CStl3DLasetDoc* pDoc = GetDocument();
    pDoc->OnLoadScan();
}

void OpenFileView::OnButtonProbe()
{
    CStl3DLasetDoc* pDoc = GetDocument();
    pDoc->OnLoadProbe();
}

//保存当前模型文件
void OpenFileView::OnButtonSaveSTL()
{
    CStl3DLasetDoc* pDoc = GetDocument();
    pDoc->OnFileSave();
}

void OpenFileView::OnButtonPCD2STL()
{
    //CStl3DLasetDoc* pDoc = GetDocument();
    //pDoc->OnCpd2Stl();
}
//针对excel读入点的模式，3d软件开始收点并计算偏差值
void OpenFileView::OnButtonCompare()
{
    switch (((CMainFrame*)AfxGetMainWnd())->GetActiveView()) {
    case ActiveView::OccView:
        //m_btnCompare.EnableWindow(FALSE);
        ((CMainFrame*)AfxGetMainWnd())->m_OccView->CompareCollecting();
        break;
    default:
        break;
    }
}

Handle(AIS_Shape) ExtraShape;
Handle(AIS_Shape) Extra2Shape;
void OpenFileView::OnButtonStartCollecting()
{
    CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd(); 
    if (!pMainFrm) return;
    pMainFrm->SwitchView(0);
    COccView* pOccView = pMainFrm->m_OccView; 
    if (!pOccView) return;
    Handle(AIS_InteractiveContext) ctx = pOccView->GetAISContext(); 
    if (ctx.IsNull()) return;
    if (!m_ProbeShape.IsNull())
    {
        if (!ctx->IsDisplayed(m_ProbeShape))
        {
            m_ProbeShape->SetDisplayMode(AIS_Shaded);
            m_ProbeShape->SetColor(Quantity_NOC_GRAY);
            m_ProbeShape->SetTransparency(0.05);
            ctx->Display(m_ProbeShape, Standard_False);
            ctx->Redisplay(m_ProbeShape, Standard_True);
            ExtraShape = m_ProbeShape;
        }
        return;
    }
    CString strProbeStepPath = _T("gy-sd-00_asm.stp");
    if (::GetFileAttributes(strProbeStepPath) == INVALID_FILE_ATTRIBUTES)
    {
        AfxMessageBox(_T("探针模型文件不存在：\n") + strProbeStepPath, MB_ICONWARNING);
        return;
    }

    Handle(TDocStd_Document) xdoc;
    Handle(XCAFApp_Application) app = XCAFApp_Application::GetApplication();
    app->NewDocument("MDTV-XCAF", xdoc);

    STEPCAFControl_Reader reader;
    if (reader.ReadFile((Standard_CString)(LPCTSTR)strProbeStepPath) != IFSelect_RetDone)
    {
        xdoc->Close(); return;
    }
    reader.Transfer(xdoc);

    Handle(XCAFDoc_ShapeTool) shapeTool = XCAFDoc_DocumentTool::ShapeTool(xdoc->Main());
    TDF_LabelSequence freeShapes;
    shapeTool->GetFreeShapes(freeShapes);
    if (freeShapes.IsEmpty())
    {
        xdoc->Close(); return;
    }
    TopoDS_Shape probeShape = shapeTool->GetShape(freeShapes.Value(1));
    if (probeShape.IsNull())
    {
        xdoc->Close(); return;
    }

    // 缩放到 80 mm
    Bnd_Box box;
    BRepBndLib::Add(probeShape, box);
    Standard_Real amin[3], amax[3];
    box.Get(amin[0], amin[1], amin[2], amax[0], amax[1], amax[2]);
    gp_Vec diag(amax[0] - amin[0], amax[1] - amin[1], amax[2] - amin[2]);
    Standard_Real len = diag.Magnitude();
    if (len > Precision::Confusion())
    {
        gp_Trsf sc;
        sc.SetScale(gp_Pnt(0, 0, 0), 80.0 / len);
        probeShape = BRepBuilderAPI_Transform(probeShape, sc, Standard_True);
    }
    // 绕 X 轴转 180°
    gp_Trsf rot;
    rot.SetRotation(gp_Ax1(gp_Pnt(0, 0, 0), gp_Dir(1, 0, 0)), M_PI/2);
    probeShape = BRepBuilderAPI_Transform(probeShape, rot, Standard_True);

    Handle(AIS_Shape) ais = new AIS_Shape(probeShape);
    ais->SetDisplayMode(AIS_Shaded);
    ais->SetColor(Quantity_NOC_GRAY);
    ais->SetTransparency(0.05);
    pOccView->m_ProbeShape = ais;
    if (ctx.IsNull())
    {
        CStl3DLasetDoc* pDoc = (CStl3DLasetDoc*)pMainFrm->GetActiveDocument();
        if (pDoc && pDoc->myViewer)
        {
            ctx = new AIS_InteractiveContext(pDoc->myViewer);
            ctx->SetDisplayMode(AIS_Shaded, Standard_True);
            pOccView->SetAISContext(ctx);
        }
        else return;
    }
    m_ProbeShape = ais;
    ctx->Display(ais, Standard_False);
    ctx->Deactivate(ais);
    pOccView->InvalidateRect(NULL, FALSE);
    ExtraShape = m_ProbeShape;
    xdoc->Close();

}
void OpenFileView::ResetProbeMovement()
{
    m_bProbeMoving = false;
    m_nCurrentPoint = 0;

    CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
    if (pMainFrm)
    {
        pMainFrm->SetMessageText(_T("探针就绪"));
    }
}
void OpenFileView::OnButtonCancelCollecting()
{
    if (!m_ProbeShape)
    {
        AfxMessageBox(_T("请先加载探针模型！"));
        return;
    }

    // 定义 6 个点（Z=100 保证相机高度）
    static std::vector<gp_Pnt> pts;
    if (pts.empty())
    {
        pts.emplace_back(0, 0, 100);
        pts.emplace_back(100, 0, 100);
        pts.emplace_back(100, 100, 100);
        pts.emplace_back(0, 100, 100);
        pts.emplace_back(0, 0, 150);   // 升高
        pts.emplace_back(50, 50, 100);   // 对角
    }

    if (m_bProbeMoving)      // 正在飞，就停止
    {
        m_bProbeMoving = false;
        return;
    }

    // 开始飞行
    m_bProbeMoving = true;
    m_nCurrentPoint = 0;

    // 用定时器或循环顺序移动，这里简单循环
    while (m_bProbeMoving && m_nCurrentPoint < (int)pts.size())
    {
        gp_Pnt targetPnt = pts[m_nCurrentPoint];
        MoveProbeToPoint(targetPnt.X(), targetPnt.Y(), targetPnt.Z());
        m_nCurrentPoint++;
        // 此处UpdateMoveStatus用传入的targetPnt，无需读LocalTransformation
        UpdateMoveStatus(m_nCurrentPoint, (int)pts.size(), pts[m_nCurrentPoint - 1]);
    }

    m_bProbeMoving = false;
    AfxMessageBox(_T("相机飞行完成！"), MB_ICONINFORMATION);
}// 4. 开始移动序列
// 先确保包含数学库（用于PI等常量）
#include <math.h>  
#include <BRepExtrema_ExtPF.hxx>
#include <GeomAPI_ProjectPointOnSurf.hxx>

//void OpenFileView::MoveProbeToPoint(double x, double y, double z)
//{
//    if (m_ProbeShape.IsNull())
//        return;
//
//    CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
//    if (!pMainFrm || !pMainFrm->m_OccView)
//        return;
//
//    COccView* pOccView = pMainFrm->m_OccView;
//    Handle(AIS_InteractiveContext) ctx = pOccView->GetAISContext();
//    if (ctx.IsNull())
//        return;
//
//    // ========== 关键修改：局部坐标转世界坐标 ==========
//    gp_Pnt localPnt(x, y, z);          // 传入的局部坐标系坐标
//    gp_Pnt worldPnt = LocalToWorldCoord(localPnt); // 转换为世界坐标
//
//    // ========== 构建探针的变换矩阵（含坐标系对齐） ==========
//    gp_Trsf trf;
//    // 方式1：仅对齐位置（平移）
//    trf.SetTranslationPart(gp_Vec(worldPnt.X(), worldPnt.Y(), worldPnt.Z()));
//
//    // （可选）方式2：同时对齐姿态（旋转+平移，让探针轴对齐局部坐标系轴）
//    // gp_Ax2 localAx2 = pOccView->m_CurrentCoordinate;
//    // trf.SetTransformation(gp_Ax3(localAx2), gp_Ax3(gp_Pnt(0,0,0), gp_Dir(0,0,1), gp_Dir(1,0,0)));
//    // trf.SetTranslationPart(gp_Vec(worldPnt.X(), worldPnt.Y(), worldPnt.Z()));
//
//    m_ProbeShape->SetLocalTransformation(trf);
//
//    ctx->Redisplay(m_ProbeShape, Standard_True);
//    // Sleep(50);   // 如需平滑移动可保留，否则删除
//}// 5. 移动到下一个点（自动顺序移动版本）


gp_Pnt GetFaceCenter(const TopoDS_Face& face)
{
    if (face.IsNull()) return gp_Pnt(0, 0, 0);

    // 获取面的包围盒
    Bnd_Box faceBox;
    BRepBndLib::Add(face, faceBox);
    if (faceBox.IsVoid()) return gp_Pnt(0, 0, 0);

    // 计算包围盒中心（几何中心）
    Standard_Real xMin, xMax, yMin, yMax, zMin, zMax;
    faceBox.Get(xMin, yMin, zMin, xMax, yMax, zMax);
    Standard_Real cx = (xMin + xMax) / 2.0;
    Standard_Real cy = (yMin + yMax) / 2.0;
    Standard_Real cz = (zMin + zMax) / 2.0;

    return gp_Pnt(cx, cy, cz);
}

Standard_Real GetModelMaxZHeight(const TopoDS_Shape& shape)
{
    Standard_Real maxZ = -DBL_MAX;
    TopExp_Explorer faceExplorer(shape, TopAbs_FACE);

    while (faceExplorer.More())
    {
        TopoDS_Face face = TopoDS::Face(faceExplorer.Current());
        if (face.IsNull())
        {
            faceExplorer.Next();
            continue;
        }
        gp_Pnt faceCenter = GetFaceCenter(face);
        Standard_Real faceZ = faceCenter.Z();

        if (faceZ > maxZ)
        {
            maxZ = faceZ;
        }

        faceExplorer.Next();
    }

    return (maxZ == -DBL_MAX) ? 0.0 : maxZ;
}

gp_Dir GetFaceNormal(const TopoDS_Face& face)
{
    if (face.IsNull()) return gp_Dir(0, 0, 1);

    Handle(Geom_Surface) surf = BRep_Tool::Surface(face);
    if (surf.IsNull()) return gp_Dir(0, 0, 1);
    Standard_Real uMin, uMax, vMin, vMax;
    BRepTools::UVBounds(face, uMin, uMax, vMin, vMax);
    Standard_Real uMid = (uMin + uMax) / 2.0;
    Standard_Real vMid = (vMin + vMax) / 2.0;

    gp_Vec dU, dV;
    surf->D1(uMid, vMid, gp_Pnt(), dU, dV);
    gp_Dir normal = dU.Crossed(dV).Normalized();

    if (face.Orientation() == TopAbs_REVERSED) {
        normal.Reverse();
    }
    return normal;
}

// 重构：增加输出参数isMatchedToSurface，返回是否匹配到模型有效表面
gp_Dir
GetFaceNormalAtUV(const TopoDS_Face& face, Standard_Real u, Standard_Real v)
{
    if (face.IsNull())
        return gp_Dir(0, 0, 1);

    Handle(Geom_Surface) surf = BRep_Tool::Surface(face);
    if (surf.IsNull())
        return gp_Dir(0, 0, 1);

    gp_Vec dU
        , dV;
    gp_Pnt point
        ;
    surf
        ->D1(u, v, point, dU, dV);

    gp_Dir normal
        = dU.Crossed(dV).Normalized();

    if (face.Orientation() == TopAbs_REVERSED) {
        normal
            .Reverse();
    }

    return normal;
}

//gp_Pnt
//GetGlobalNearestPoint(const gp_Pnt& targetWorldPnt, const TopoDS_Shape& mainModelShape)
//{
//    if (mainModelShape.IsNull())
//        return targetWorldPnt;
//
//    Standard_Real targetX
//        = targetWorldPnt.X();
//    Standard_Real targetY
//        = targetWorldPnt.Y();
//
//    // 获取模型整体信息
//    Bnd_Box modelBox
//        ;
//    BRepBndLib::Add(mainModelShape, modelBox);
//    Standard_Real modelZMax
//        = 0;
//    if (!modelBox.IsVoid())
//    {
//        Standard_Real xMin
//            , yMin, zMin, xMax, yMax, zMax;
//        modelBox
//            .Get(xMin, yMin, zMin, xMax, yMax, zMax);
//        modelZMax
//            = zMax;
//    }
//
//    // 记录最佳结果
//    gp_Pnt bestPoint
//        = gp_Pnt(targetX, targetY, modelZMax); // 默认值
//    Standard_Real bestVerticalDistance
//        = DBL_MAX;
//    Standard_Real bestHorizontalDistance
//        = DBL_MAX;
//
//    TopExp_Explorer
//        faceExplorer(mainModelShape, TopAbs_FACE);
//
//    while (faceExplorer.More())
//    {
//        TopoDS_Face face
//            = TopoDS::Face(faceExplorer.Current());
//
//        // 快速检查：获取面的包围盒
//        Bnd_Box faceBox
//            ;
//        BRepBndLib::Add(face, faceBox);
//
//        if (faceBox.IsVoid())
//        {
//            faceExplorer
//                .Next();
//            continue;
//        }
//
//        Standard_Real xMin
//            , yMin, zMin, xMax, yMax, zMax;
//        faceBox
//            .Get(xMin, yMin, zMin, xMax, yMax, zMax);
//
//        // 检查目标点是否在面的XY投影范围内（稍微放宽范围）
//        bool inXRange = (targetX >= xMin - 2.0 && targetX <= xMax + 2.0);
//        bool inYRange = (targetY >= yMin - 2.0 && targetY <= yMax + 2.0);
//
//        if (!inXRange || !inYRange)
//        {
//            faceExplorer
//                .Next();
//            continue;
//        }
//
//        // 获取面的表面几何
//        Handle(Geom_Surface) surface = BRep_Tool::Surface(face);
//        if (surface.IsNull())
//        {
//            faceExplorer
//                .Next();
//            continue;
//        }
//
//        // 尝试投影到面上
//        GeomAPI_ProjectPointOnSurf
//            projector(targetWorldPnt, surface);
//
//        if (projector.NbPoints() == 0)
//        {
//            faceExplorer
//                .Next();
//            continue;
//        }
//
//        // 获取投影点
//        gp_Pnt projectedPoint
//            = projector.NearestPoint();
//
//        // 计算投影点与目标点的水平距离和垂直距离
//        Standard_Real horizontalDistance
//            = sqrt(
//                pow(projectedPoint.X() - targetX, 2) +
//                pow(projectedPoint.Y() - targetY, 2)
//            );
//
//        Standard_Real verticalDistance
//            = fabs(projectedPoint.Z() - targetWorldPnt.Z());
//
//        // 检查投影点是否在面的参数范围内
//        Standard_Real u
//            , v;
//        projector
//            .LowerDistanceParameters(u, v);
//
//        Standard_Real uMin
//            , uMax, vMin, vMax;
//        BRepTools::UVBounds(face, uMin, uMax, vMin, vMax);
//
//        bool isWithinFace = (u >= uMin && u <= uMax && v >= vMin && v <= vMax);
//
//        // 放宽条件：即使不在严格的面内，但水平距离很小，也可以考虑
//        bool isCandidate = (horizontalDistance < 5.0); // 5mm范围内
//
//        if (isWithinFace || isCandidate)
//        {
//            // 获取面的法线（在投影点处）
//            gp_Dir faceNormal
//                = GetFaceNormalAtUV(face, u, v);
//
//            // 放宽法线条件：法线朝上或接近朝上
//            bool isUpwardFacing = (faceNormal.Z() > 0.1); // 降低阈值到0.2
//
//            if (isUpwardFacing)
//            {
//                // 综合评分：优先水平距离小的，其次垂直距离小的
//                Standard_Real score
//                    = horizontalDistance * 0.7 + verticalDistance * 0.3;
//
//                // 记录最佳点
//                if (score < bestHorizontalDistance * 0.7 + bestVerticalDistance * 0.3)
//                {
//                    bestPoint
//                        = projectedPoint;
//                    bestHorizontalDistance
//                        = horizontalDistance;
//                    bestVerticalDistance
//                        = verticalDistance;
//                }
//            }
//        }
//
//        faceExplorer
//            .Next();
//    }
//
//    // 如果没有找到合适的点，返回目标点XY和模型最高Z
//    if (bestHorizontalDistance == DBL_MAX && bestVerticalDistance == DBL_MAX)
//    {
//        return gp_Pnt(targetX, targetY, modelZMax);
//    }
//
//    return bestPoint;
//}

gp_Pnt GetGlobalNearestPoint(const gp_Pnt& targetWorldPnt, const TopoDS_Shape& mainModelShape)
{
    if (mainModelShape.IsNull())
        return targetWorldPnt;

    const Standard_Real TOLERANCE = 1e-3;
    // 方法2：回退方法 - 只在目标点正下方创建一个小圆柱进行检测
    Standard_Real targetX = targetWorldPnt.X();
    Standard_Real targetY = targetWorldPnt.Y();

    // 获取模型的大致高度范围
    Bnd_Box bbox;
    BRepBndLib::Add(mainModelShape, bbox);
    Standard_Real zMin, zMax;
    //bbox.Get(bbox.XMin(), bbox.YMin(), zMin, bbox.XMax(), bbox.YMax(), zMax);

    // 创建垂直射线
    gp_Lin verticalLine(gp_Pnt(targetX, targetY, zMin - 10.0), gp_Dir(0, 0, 1));

    // 使用BRepIntCurveSurface_Inter进行高效射线-面求交
    BRepIntCurveSurface_Inter intersector;
    intersector.Init(mainModelShape, verticalLine, TOLERANCE);

    Standard_Real maxZ = -DBL_MAX;
    gp_Pnt bestPoint = targetWorldPnt;

    while (intersector.More()) {
        TopoDS_Face hitFace = intersector.Face();

        // 检查面的法线方向
        gp_Dir normal = GetFaceNormal(hitFace);
        if (normal.Z() >= 0.707) {
            gp_Pnt hitPoint = intersector.Pnt();

            if (hitPoint.Z() > maxZ) {
                maxZ = hitPoint.Z();
                bestPoint = hitPoint;
            }
        }

        intersector.Next();
    }

    return bestPoint;
}

bool OpenFileView::UpdateRedDot(const gp_Pnt& targetPnt, const Handle(AIS_InteractiveContext)& ctx, bool isShow /*= true*/)
{
    // 1. 校验上下文有效性
    if (ctx.IsNull()) {
        TRACE(_T("UpdateRedDot: AIS上下文为空，无法显示红点标记\n"));
        return false;
    }

    static Handle(AIS_Shape) hCrossShape;

    const Standard_Real CROSS_LENGTH = 1.0;    // 十字架臂长（mm）
    const Standard_Real CROSS_TRANSPARENCY = 0.0;

    // ===================== 核心新增：隐藏逻辑（模型外时清理十字架） =====================
    if (!isShow)
    {
        if (!hCrossShape.IsNull())
        {
            // 按OCCT规范清理：擦除显示 + 移除上下文 + 重置句柄
            if (ctx->IsDisplayed(hCrossShape))
                ctx->Erase(hCrossShape, Standard_True);
            ctx->Remove(hCrossShape, Standard_True);
            hCrossShape.Nullify();
            TRACE(_T("UpdateRedDot: 目标点在模型外，清理十字架\n"));
        }
        Extra2Shape.Nullify();
        return true; // 隐藏成功，直接返回
    }

    // ===================== 上下文匹配检测+旧十字架清理（原有修复逻辑保留） =====================
    if (!hCrossShape.IsNull() && hCrossShape->GetContext() != ctx)
    {
        if (hCrossShape->GetContext())
        {
            hCrossShape->GetContext()->Erase(hCrossShape, Standard_True);
            hCrossShape->GetContext()->Remove(hCrossShape, Standard_True);
        }
        hCrossShape.Nullify();
        TRACE(_T("UpdateRedDot: 检测到AIS上下文切换，清理旧十字架并重置\n"));
    }

    // 原有十字架创建逻辑（完全不变）
    BRep_Builder builder;
    TopoDS_Compound crossCompound;
    builder.MakeCompound(crossCompound);

    // 创建X轴方向线段
    gp_Pnt p1(targetPnt.X() - CROSS_LENGTH / 2, targetPnt.Y(), targetPnt.Z());
    gp_Pnt p2(targetPnt.X() + CROSS_LENGTH / 2, targetPnt.Y(), targetPnt.Z());
    TopoDS_Edge edge1 = BRepBuilderAPI_MakeEdge(p1, p2);

    // 创建Y轴方向线段
    gp_Pnt p3(targetPnt.X(), targetPnt.Y() - CROSS_LENGTH / 2, targetPnt.Z());
    gp_Pnt p4(targetPnt.X(), targetPnt.Y() + CROSS_LENGTH / 2, targetPnt.Z());
    TopoDS_Edge edge2 = BRepBuilderAPI_MakeEdge(p3, p4);

    builder.Add(crossCompound, edge1);
    builder.Add(crossCompound, edge2);

    if (hCrossShape.IsNull()) {
        hCrossShape = new AIS_Shape(crossCompound);
        hCrossShape->SetColor(Quantity_NOC_RED);
        hCrossShape->SetTransparency(CROSS_TRANSPARENCY);
        hCrossShape->SetWidth(1.0); // 线宽保持清晰
        //hCrossShape->SetZLayer(Graphic3d_ZLayerId_Top); // 强制顶层显示，避免遮挡

        ctx->Display(hCrossShape, Standard_False);
    }
    else {
        hCrossShape->SetShape(crossCompound);
        ctx->Redisplay(hCrossShape, Standard_False);
    }
    Extra2Shape = hCrossShape;
    return true;
}


//void OpenFileView::MoveProbeToPoint(double x, double y, double z)
//{
//    if (m_ProbeShape.IsNull())
//        return;
//
//    CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
//    if (!pMainFrm || !pMainFrm->m_OccView)
//        return;
//
//    COccView* pOccView = pMainFrm->m_OccView;
//    Handle(AIS_InteractiveContext) ctx = pOccView->GetAISContext();
//    if (ctx.IsNull())
//        return;
//
//    // ========== 关键修改：局部坐标转世界坐标 ==========
//    gp_Pnt localPnt(x, y, z);          // 传入的局部坐标系坐标
//    gp_Pnt worldPnt = LocalToWorldCoord(localPnt); // 转换为世界坐标
//
//    // ========== 构建探针的变换矩阵（含坐标系对齐） ==========
//    gp_Trsf trf;
//    // 方式1：仅对齐位置（平移）
//    trf.SetTranslationPart(gp_Vec(worldPnt.X(), worldPnt.Y(), worldPnt.Z()));
//
//    // （可选）方式2：同时对齐姿态（旋转+平移，让探针轴对齐局部坐标系轴）
//    // gp_Ax2 localAx2 = pOccView->m_CurrentCoordinate;
//    // trf.SetTransformation(gp_Ax3(localAx2), gp_Ax3(gp_Pnt(0,0,0), gp_Dir(0,0,1), gp_Dir(1,0,0)));
//    // trf.SetTranslationPart(gp_Vec(worldPnt.X(), worldPnt.Y(), worldPnt.Z()));
//
//    m_ProbeShape->SetLocalTransformation(trf);
//
//    ctx->Redisplay(m_ProbeShape, Standard_True);
//
//    // ========== 2. 获取文档和模型 ==========
//    CStl3DLasetDoc* pDoc = GetDocument();
//    if (!pDoc)
//    {
//        TRACE(_T("MoveProbeToPoint: 文档为空\n"));
//        return;
//    }
//
//    TopoDS_Shape mainModelShape = pDoc->m_docShape;
//    if (mainModelShape.IsNull())
//    {
//        TRACE(_T("MoveProbeToPoint: 主模型形状为空\n"));
//        return;
//    }
//    gp_Pnt nearestPoint = GetGlobalNearestPoint(worldPnt, mainModelShape);
//    bool redDotUpdated = UpdateRedDot(nearestPoint, ctx,1);
//}

BOOL refreshcross = 1;
BOOL refreshscope = 1;
BOOL readytorefresh = 0;
void OpenFileView::MoveProbeToPoint(double x, double y, double z)
{
    if (m_ProbeShape.IsNull())
        return;

    CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
    if (!pMainFrm || !pMainFrm->m_OccView)
        return;

    COccView* pOccView = pMainFrm->m_OccView;
    Handle(AIS_InteractiveContext) ctx = pOccView->GetAISContext();
    if (ctx.IsNull())
        return;

    gp_Pnt localPnt(x, y, z);
    gp_Pnt worldPnt = LocalToWorldCoord(localPnt);

    gp_Trsf trf;
    trf.SetTranslationPart(gp_Vec(worldPnt.X(), worldPnt.Y(), worldPnt.Z()));
    m_ProbeShape->SetLocalTransformation(trf);

    ctx->Redisplay(m_ProbeShape, Standard_True);

    if (changeaxis)
    {
        changeaxis = 0;
        g_modelopened.ClearLastHeightResult();
        ClearHeightIntersectorCache();
        BuildHeightIntersectorCache(m_modelShape);
        UpdateRedDot(gp_Pnt(), ctx, false);

        readytorefresh = 1;
        refreshcross = 1;
        refreshscope = 1;
        return;
    }

    double hitZ = 0.0;
    double camX = 0.0, camY = 0.0, camZ = 0.0;

    if (g_modelopened.GetLastHeightResult(hitZ, camX, camY, camZ))
    {
        gp_Pnt localHit(x, y, hitZ);
        gp_Pnt worldHit = LocalToWorldCoord(localHit);
        UpdateRedDot(worldHit, ctx, true);

        if (readytorefresh == 1)
        {
            refreshcross = 1;
            readytorefresh = 0;
        }
    }
    else
    {
        UpdateRedDot(gp_Pnt(), ctx, false);
        readytorefresh = 1;
    }
}

void OpenFileView::UpdateMoveStatus(int current, int total, const gp_Pnt& position)
{
    CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
    if (!pMainFrm)
        return;

    CString strInfo;
    strInfo.Format(_T("探针移动: %d/%d | 当前位置: (%.1f, %.1f, %.1f)"),
        current, total,
        position.X(), position.Y(), position.Z());

    pMainFrm->SetMessageText(strInfo);
}
//暂停3d软件显示流程
//生成报告
void OpenFileView::OnButtonReport()
{
    ((CMainFrame*)AfxGetMainWnd())->m_OccView->SetPDF();
}

void OpenFileView::OnButtonClear()
{
    ((CMainFrame*)AfxGetMainWnd())->m_OccView->RemoveCollectedData();
    m_btnClear.EnableWindow(FALSE);
}

//3d处理完点并显示10s后切回标准软件界面
void OpenFileView::OnTimer(UINT_PTR nIDEvent)
{
    // TODO: 在此添加消息处理程序代码和/或调用默认值
    static int count = 0, showTime = 0;
    if (nIDEvent == 1)
    {
        count++;
    }
    else if (nIDEvent == 2)
    {
        showTime++;
    }
    if (count >= 10)
    {
        m_btnStartCollecting.EnableWindow(TRUE);
        m_btnOpenScan.EnableWindow(TRUE);
        m_btnOpen3D.EnableWindow(TRUE);
        m_btnProbe.EnableWindow(TRUE);
        m_btnSave.EnableWindow(TRUE);
        m_btnPCD2STL.EnableWindow(TRUE);
        count = 0;
        KillTimer(1);
    }
    if (showTime >= 10)
    {
        KillTimer(2);
        showTime = 0;
        //((CMainFrame*)AfxGetMainWnd())->OnSwitch3D2D();
    }
    CView::OnTimer(nIDEvent);
}
void OpenFileView::SyncCameraToProbe(const gp_Pnt& eyePos)
{
    CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
    if (!pMainFrm || !pMainFrm->m_OccView) return;

    Handle(V3d_View) view = pMainFrm->m_OccView->myView;
    if (view.IsNull()) return;

    Handle(Graphic3d_Camera) cam = view->Camera();   // 拿到当前相机

   
    view->Redraw();
}// 删除探针模型
void OpenFileView::RemoveProbe()
{
    // 1. 判断探针是否已加载，未加载则直接返回
    if (m_ProbeShape.IsNull())
    {
        AfxMessageBox(_T("当前未加载探针模型，无需删除！"), MB_ICONINFORMATION);
        return;
    }

    // 2. 获取主框架和OCC视图（复用现有代码逻辑）
    CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
    if (!pMainFrm || !pMainFrm->m_OccView)
    {
        AfxMessageBox(_T("主框架或OCC视图获取失败，无法删除探针！"), MB_ICONWARNING);
        return;
    }
    COccView* pOccView = pMainFrm->m_OccView;
    Handle(AIS_InteractiveContext) currentCtx = pOccView->GetAISContext();
    if (currentCtx.IsNull())
    {
        AfxMessageBox(_T("AIS交互上下文获取失败，无法删除探针！"), MB_ICONWARNING);
        return;
    }

    // 3. 核心操作：从AIS上下文中彻底移除探针形状
    // Erase：仅隐藏（可重新Display）；Remove：彻底移除并释放资源（推荐删除使用）
    if (currentCtx->IsDisplayed(m_ProbeShape))
    {
        currentCtx->Erase(m_ProbeShape, Standard_True); // 先隐藏
    }
    currentCtx->Remove(m_ProbeShape, Standard_True);   // 彻底移除

    // 4. 重置探针相关成员变量，避免悬空引用
    m_ProbeShape.Nullify(); // 释放OCC句柄资源
    ExtraShape.Nullify();
    // 5. 重置探针移动状态（复用现有重置逻辑）
    ResetProbeMovement();

    // 6. 刷新OCC视图，立即更新界面
    pOccView->InvalidateRect(NULL, FALSE);
    currentCtx->UpdateCurrentViewer();

    // 7. 提示操作成功
    AfxMessageBox(_T("探针模型已成功删除！"), MB_ICONINFORMATION);
}void OpenFileView::OnButtonPause()
{
    RemoveProbe();
}// 辅助函数：将局部坐标系下的点转换为世界坐标系下的点
gp_Pnt OpenFileView::LocalToWorldCoord(const gp_Pnt& localPnt)
{
    // 1. 获取当前自定义局部坐标系（从COccView中）
    CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
    if (!pMainFrm || !pMainFrm->m_OccView)
    {
        // 无自定义坐标系，直接返回原坐标（使用世界坐标系）
        return localPnt;
    }
    COccView* pOccView = pMainFrm->m_OccView;
    gp_Ax2 localAx2 = pOccView->m_CurrentCoordinate; // 自定义局部坐标系

    // 2. 构建「局部坐标系 → 世界坐标系」的变换矩阵
    gp_Ax3 worldAx3(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1), gp_Dir(1, 0, 0)); // 世界坐标系
    gp_Ax3 localAx3(localAx2); // 转换为Ax3（包含旋转+平移）
    gp_Trsf localToWorld;
    localToWorld.SetTransformation(localAx3, worldAx3); // 局部→世界的变换

    // 3. 转换点坐标
    return localPnt.Transformed(localToWorld);
}