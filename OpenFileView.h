#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
//#include"..\..\AngleView\CustomizedBtn.h"
//文件菜单栏
class OpenFileView :
    public CView
{
public:
    CStl3DLasetDoc* GetDocument() const {
        ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStl3DLasetDoc)));
        return (CStl3DLasetDoc*)m_pDocument;
    }
public:
    DECLARE_DYNCREATE(OpenFileView);
public:
    bool UpdateRedDot(const gp_Pnt& targetPnt, const Handle(AIS_InteractiveContext)& ctx, bool isShow /*= true*/);
    OpenFileView::OpenFileView();
    CGreenBtn m_btnOpenScan;
    CGreenBtn m_btnOpen3D;
    CGreenBtn m_btnProbe;
    CGreenBtn m_btnSave;
    CGreenBtn m_btnPCD2STL;
    CGreenBtn m_btnCompare;
    CGreenBtn m_btnStartCollecting;
    CGreenBtn m_btnCancelCollecting;
    CGreenBtn m_btnPause;
    CGreenBtn m_btnReport;
    afx_msg void OnButtonReport();
    CGreenBtn m_btnClear;
    afx_msg void OnButton3D();
    afx_msg void OnButtonStartCollecting();
    void ResetProbeMovement();
    afx_msg void OnButtonCancelCollecting();
    afx_msg void OnButtonPCD2STL();
    afx_msg void OnButtonSaveSTL();
    afx_msg void OnButtonScan();

    void MoveProbeToPoint(double x, double y, double z);

    void UpdateMoveStatus(int current, int total, const gp_Pnt& position);

    void OnButtonPause();
    gp_Pnt LocalToWorldCoord(const gp_Pnt& localPnt);
    Handle(AIS_InteractiveContext) m_ProbeCtx;
    Handle(AIS_Shape) m_probeAisShape;       // 保存探针的AIS形状句柄
    gp_Pnt m_probePoints[6];                 // 6个硬编码的移动点坐标
    int m_currentProbePointIdx;              // 当前移动到的点索引
    afx_msg void OnButtonClear();
    virtual void OnDraw(CDC* /*pDC*/);
    DECLARE_MESSAGE_MAP()
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    int m_nCurrentPoint;


    afx_msg void OnButtonProbe();


    afx_msg void OnButtonCompare();


public:
    void RemoveProbe();          // 删除已加载的探针
    void OnButtonDelProbe();
public:
    // OpenFileView.h 中添加成员变量和函数声明
public:
    // 探针模型相关
    Handle(AIS_Shape) m_ProbeShape;             // 探针模型
    gp_Trsf m_ProbeOriginalTransform;           // 探针原始变换

    // 移动控制相关
    bool m_bProbeMoving;                        // 探针是否正在移动
    int m_nMoveIndex;                          
    int m_nAnimationTimer;                     
    float m_fMoveProgress;                      
    std::vector<gp_Pnt> m_MovePoints;           

    // 移动轨迹显示
    Handle(AIS_Shape) m_TrajectoryShape;      

    // 函数声明
    Handle(AIS_Shape) OpenFileView::g_probeAIS;
    Standard_Boolean  OpenFileView::g_probeReady = Standard_False;
    static int  s_testStep;
    void BtnCreate();
    void ReSize();
public:
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    void SyncCameraToProbe(const gp_Pnt& eyePos);
    void HideProbe(BOOL bHide);
    int LoadProbeModel_Static();
};
extern Handle(AIS_Shape) ExtraShape;
extern Handle(AIS_Shape) Extra2Shape;
extern BOOL refreshcross;
extern BOOL refreshscope;
extern BOOL changeaxis;