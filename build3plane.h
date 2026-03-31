#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
#include"CRadioButton.h"
#include<Eigen/core>
class build3plane :
    public CView
{
public:
	build3plane();

private:
	int FocusIndex = -1;
	vector<int> PlaneIndex;
	vector<int> LineIndex;
	int comindex[3] = { 0,2,0 };//
	glm::vec3 lasttype = { 0.0,0.0,0.0 };//上一次的矫正方向

protected:
    DECLARE_DYNCREATE(build3plane);
    afx_msg void OnButton3plane();
    afx_msg void OnButton321();
    afx_msg void OnButtonXYZ();
	afx_msg void OnDone();			//OK

    //三面选取特征及功能
    afx_msg void OnButtonFirstplane();
    afx_msg void OnButtonSecondplane();
    afx_msg void OnButtonThirdplane();
	afx_msg void OnResetFirstplane();
	afx_msg void OnResetSecondplane();
	afx_msg void OnResetThirdplane();
	afx_msg void OnReverseFirstplane();
	afx_msg void OnReverseSecondplane();
	afx_msg void OnReverseThirdplane();
//     afx_msg void OnButtonVerticalline();
//     afx_msg void OnButtonParallePlane();
//     afx_msg void OnButtonVerticalPlane();
// 
    //321选取特征
    afx_msg void OnButton321pos();
    afx_msg void OnButton321plane();
    afx_msg void OnButton321line();
	afx_msg void OnResetPlane();
	afx_msg void OnResetLine();
	afx_msg void OnResetPos();
	afx_msg void OnReversePlane();
	afx_msg void OnReverseLine();

    //XYZ选取特征
    afx_msg void OnButtonpos();
    afx_msg void OnButtonX();
    afx_msg void OnButtonY();
    afx_msg void OnButtonZ();
	afx_msg void OnResetXYZPos();
	afx_msg void OnResetX();
	afx_msg void OnResetY();
	afx_msg void OnResetZ();
	afx_msg void OnReverseX();
	afx_msg void OnReverseY();
	afx_msg void OnReverseZ();

	afx_msg void OnDeleteButton();
	afx_msg void OnComChangeX();
	afx_msg void OnComChangeY();
	afx_msg void OnComChangeZ();

public:
	CRadioButton m_BtnFunction;

    CTextBtn m_Btn3Plane;
    CTextBtn m_Btn321;
    CTextBtn m_BtnXyz;
    CTextBtn m_BtnOk;

    //3面基准功能按钮
    CTextBtn m_BtnPlaneYZ;
    CTextBtn m_BtnPlaneXZ;
    CTextBtn m_BtnPlaneXY;

    CIconBtn m_BtnResetYZ;
	CIconBtn m_BtnResetXZ;
	CIconBtn m_BtnResetXY;

	CIconBtn m_BtnReverseYZ;
	CIconBtn m_BtnReverseXZ;
	CIconBtn m_BtnReverseXY;

    //321基准功能按钮
    CTextBtn m_Btn321Plane;
    CTextBtn m_Btn321Line;
    CTextBtn m_Btn321Pos;

	CIconBtn m_Btn321PlaneReset;
	CIconBtn m_Btn321LineReset;
	CIconBtn m_Btn321PosReset;

	CIconBtn m_Btn321PlaneReverse;
	CIconBtn m_Btn321LineReverse;

    //XYZ基准功能按钮
    CTextBtn m_BtnPos;
    CTextBtn m_BtnAxisX;
	CTextBtn m_BtnAxisY;
	CTextBtn m_BtnAxisZ;

	CIconBtn m_BtnXyzPosReset;
	CIconBtn m_BtnAxisXReset;
	CIconBtn m_BtnAxisYReset;
	CIconBtn m_BtnAxisZReset;

	CIconBtn m_BtnAxisXReverse;
	CIconBtn m_BtnAxisYReverse;
	CIconBtn m_BtnAxisZReverse;

	CMenu m_planemenu; 
	CMenu m_linemenu; 
	CMenu m_rotatemenu;
	CStatic m_static1; 
	CStatic m_static2; 
	CStatic m_static3;
	CComboBox m_combox1;
	CComboBox m_combox2;
	CComboBox m_combox3;
	CListCtrl m_List;


    //3相交基准功能按钮
//     CTextBtn m_BtnVerticalLine;
//     CTextBtn m_BtnVerticalPlane;
//     CTextBtn m_BtnParallePlane;
public:
	void ONMenuHide();
	void ONMenuDelete();
	void ONMenuShow();
	void ONParallePlane();
	void ONVerticalPlane();
	void ONAveragePlane();
	void ONVerticalline();
	void ComChange(int nItem);
	void PageSwitch();
	void ONRotateX();
	void ONRotateY();
	void ONRotateZ();
	void RotateAction(glm::vec3 axis);

    DECLARE_MESSAGE_MAP()
        afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
		afx_msg void OnListCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult);
		virtual void OnDraw(CDC* /*pDC*/);
		CStl3DLasetDoc* GetDocument() const;
		virtual void OnInitialUpdate();

    void CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon);
	void BtnCreate();
	void ReSize();
    void SetAmplify(float amplify);

    void Show3PlaneCtrl(int flag);
    void Show321Ctrl(int flag);
    void ShowXyzCtrl(int flag);
	void Enable3PlaneCtrl(BOOL flag);
	void Enable321Ctrl(BOOL flag);
	void EnableXyzCtrl(BOOL flag);

	void InitMenu();
	void SetmenuBitmap(CMenu* menu, UINT bitmapId, UINT index);
};

