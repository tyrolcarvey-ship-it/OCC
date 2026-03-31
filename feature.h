#pragma once
#include <afxwin.h>
#include"CoordinateDlg.h"
#include"CoordinateXYZDlg.h"
#include"Coordinate3PlaneDlg.h"
#include"BuildVertexDlg.h"
#include"BuildPlaneDlg.h"
#include"BuildLineDlg.h"
#include"AddCoordDlg.h"
#include"CustomizedBtn.h"
#include"SelectBaseType.h"
class feature :
    public CView
{
protected:
    DECLARE_DYNCREATE(feature);
    afx_msg void OnButtonplane();
    afx_msg void OnButtonCurve();
    afx_msg void OnButtonVertex();
    //afx_msg void OnButtoncircle();
    afx_msg void OnButtonCoordinate321();
    afx_msg void OnButtonCoordinateXYZ();
    afx_msg void OnButtonCoordinate3Plane();
    afx_msg void OnButtonAddCoord();
    afx_msg void OnButtonBuildPlane();
    afx_msg void OnButtonBuildLine();
    afx_msg void OnButtonBuildPoint();
    
public:

  
    //Ð¡°´Å¥
    CGreenBtn m_BtnPlane;
    CGreenBtn m_BtnCurve;
    CGreenBtn m_BtnVertex;

   // CGreenBtn m_BtnBenchmark;

    CGreenBtn m_BtnCoordinate321;
    CGreenBtn m_BtnCoordinateXYZ;
    CGreenBtn m_BtnCoordinate3Plane;
    CGreenBtn m_BtnAddCoord;

    CGreenBtn m_BtnBuildPlane;
    CGreenBtn m_BtnBuildLine;
    CGreenBtn m_BtnBuildVertex;

    AddCoordDlg m_addcoordDlg;
    CoordinateDlg m_coordinateDlg;
    CoordinateXYZDlg m_coordinateXYZDlg;
    Coordinate3PlaneDlg m_coordinate3PlaneDlg;
    BuildVertexDlg m_buildVertexDlg;
    BuildLineDlg m_buildLineDlg;
    BuildPlaneDlg m_buildPlaneDlg;
 
    void DeletePlane(CString str);
    void DeleteLine(CString str);
    void DeleteVertex(CString str);
    void AddPlane(int index);
    void AddLine(int index);
    void AddCircle(int index);
    void AddVertex(int index);
    void ClearDialog();
    DECLARE_MESSAGE_MAP()
        afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    virtual void OnDraw(CDC* /*pDC*/);

private:
    void CreateBtn(CGreenBtn &btn, UINT ctrlid, CString text, CString tooltip, CString icon);
	void BtnCreate();
	void ReSize();
    void EnableRectangleCtrl(BOOL flag);
    void EnableLineCtrl(BOOL flag);
	void EnableBenchmarkCtrl(BOOL flag);
    BOOL IsHideAllDialog();

};

