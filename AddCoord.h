#pragma once
#include <afxwin.h>
#include"CustomizedBtn.h"
//#include"..\..\inc\AngleView\CustomizedBtn.h"
enum class PointType {
   center=0,FirstAxis,SecondAxis
};
class AddCoord :
    public CView
{
private:
    PointType ActivePoint;
protected:
    DECLARE_DYNCREATE(AddCoord);
    CStl3DLasetDoc* GetDocument() const;
    virtual void DoDataExchange(CDataExchange* pDX);
    glm::mat4 trans_all=glm::mat4(1.0f); 
    float angle_x, angle_y, angle_z;
    glm::vec3 x = glm::vec3(1.0, 0.0, 0.0); glm::vec3 y = glm::vec3(0.0, 1.0, 0.0); glm::vec3 z = glm::vec3(0.0, 0.0, 1.0);
    CComboBox m_combox;
    CStatic m_Input; CStatic m_rotate;
    CStatic m_showpointx;CStatic m_showpointy;CStatic m_showpointz;
    CStatic m_showFirstrayx; CStatic m_showFirstrayy; CStatic m_showFirstrayz;
    CStatic m_showSecondrayx; CStatic m_showSecondrayy; CStatic m_showSecondrayz;
    CStatic m_showRotatex; CStatic m_showRotatey; CStatic m_showRotatez;

    CEdit m_pointx; CEdit m_pointy; CEdit m_pointz;
    CEdit m_Firstrayx; CEdit m_Firstrayy; CEdit m_Firstrayz;
    CEdit m_Secondrayx; CEdit m_Secondrayy; CEdit m_Secondrayz;
    CEdit m_Rotatex; CEdit m_Rotatey; CEdit m_Rotatez;
    CSpinButtonCtrl m_Spinpointx;CSpinButtonCtrl m_Spinpointy; CSpinButtonCtrl m_Spinpointz;

    CSpinButtonCtrl m_SpinFirstrayx;CSpinButtonCtrl m_SpinFirstrayy;CSpinButtonCtrl m_SpinFirstrayz;

    CSpinButtonCtrl m_SpinSecondrayx; CSpinButtonCtrl m_SpinSecondrayy; CSpinButtonCtrl m_SpinSecondrayz;

    CSpinButtonCtrl m_SpinRotatex; CSpinButtonCtrl m_SpinRotatey;CSpinButtonCtrl m_SpinRotatez;

    CTextBtn m_Done;//
    CTextBtn m_point; CTextBtn m_firstray; CTextBtn m_secondray;
    CIconBtn m_pointUndo; CIconBtn m_firstrayUndo; CIconBtn m_secondrayUndo;
    CIconBtn m_firstrayrvs; CIconBtn m_secondrayrvs;
    CTextBtn m_firstrayX; CTextBtn m_secondrayX;
    CTextBtn m_firstrayY; CTextBtn m_secondrayY;
    CTextBtn m_firstrayZ; CTextBtn m_secondrayZ;
    CString pointx; CString pointy; CString pointz; CString firstray_x; CString firstray_y; CString firstray_z;
    CString secondray_x; CString secondray_y; CString secondray_z; CString rotate_x; CString rotate_y; CString rotate_z;
   
    void SetPosEditContent(LPNMUPDOWN pNMUpDown, CString& strEdit);
    void SetAngleEditContent(LPNMUPDOWN pNMUpDown, CString& strEdit,glm::vec3 rotateaxis);
    void AxisAjustment(glm::vec3 Ray, double delta);
    void UpdateOriginData(glm::vec3 point);
    void UpdateXrayData(glm::vec3 xray);
    void UpdateYrayData(glm::vec3 yray);
    void UpdateAngleData(glm::mat4 trans);
    void ModifyFirstray(glm::vec3 norm);
    void ModifySecondray(glm::vec3 norm);
    void BtnCreate();
    void ReSize();
    void SetAmplify(float amplify);
    void CreateBtn(CGreenBtn& btn, UINT ctrlid, CString text, CString tooltip, CString icon);
    void ShowAngleCtrl(int flag);
    void ShowAxisCtrl(int flag);
    void ShowPointCtrl(int flag);
    void CoordDone();

    virtual void OnDraw(CDC* /*pDC*/);
public:
    vector<glm::vec3> originpoint; vector<glm::vec3> FirstAxis; vector<glm::vec3> SecondAxis;
    void InitializeData();
    void InputPoint(glm::vec3 point);
    void UpdateCoord();
    DECLARE_MESSAGE_MAP()
        afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnDeltaSpinPointX(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinPointY(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinPointZ(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinFirstrayX(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinFirstrayY(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinFirstrayZ(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinSecondrayX(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinSecondrayY(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinSecondrayZ(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinRotateX(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinRotateY(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnDeltaSpinRotateZ(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void ComboxChange();
    afx_msg void OnButtonPoint();
    afx_msg void OnButtonFirstAxis();
    afx_msg void OnButtonSecondAxis();
    afx_msg void OnButtonPointUndo();
    afx_msg void OnButtonFirstAxisUndo();
    afx_msg void OnButtonSecondAxisUndo();
    afx_msg void OnButtonFirstAxisRVS();
    afx_msg void OnButtonSecondAxisRVS();    
    afx_msg void OnEnChangeEditPointX();
    afx_msg void OnEnChangeEditPointY();
    afx_msg void OnEnChangeEditPointZ();
    afx_msg void OnEnChangeEditXrayX();
    afx_msg void OnEnChangeEditXrayY();
    afx_msg void OnEnChangeEditXrayZ();
    afx_msg void OnEnChangeEditYrayX();
    afx_msg void OnEnChangeEditYrayY();
    afx_msg void OnEnChangeEditYrayZ();
    afx_msg void OnEnChangeEditAngleX();
    afx_msg void OnEnChangeEditAngleY();
    afx_msg void OnEnChangeEditAngleZ();
    afx_msg void OnButtonFirstrayX();
    afx_msg void OnButtonFirstrayY();
    afx_msg void OnButtonFirstrayZ();
    afx_msg void OnButtonSecondrayX();
    afx_msg void OnButtonSecondrayY();
    afx_msg void OnButtonSecondrayZ();
};

