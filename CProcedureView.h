#pragma once
#include <afxwin.h>
//用于特征测量采样
enum class childType {
    Root, Feature, Probe, Pln, Cyl, Cir, Curvedface, Line, Curve, Arc, Elli, Cone, Vertex
};
class CProcedureView :
    public CView
{
protected:
    //CProcedureView() noexcept;
    DECLARE_DYNCREATE(CProcedureView);
    CTreeCtrl m_treeCtrl;
    CMenu m_treeMenu;
    HTREEITEM m_activeItem;
    unordered_map<childType, HTREEITEM> m_parentMap;
    unordered_map<string, int> m_indexMap;
   
public:
    void ClearList();
    void AddItem(FeatureType type, CString& str);
    DECLARE_MESSAGE_MAP()
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnListCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnListCtrlClick(NMHDR* pNMHDR, LRESULT* pResult);
    childType GetItemType(string str);
    void ONMenuHide();
    void ONMenuDelete();
    void ONMenuShow();
    virtual void OnDraw(CDC* /*pDC*/);
    virtual void OnInitialUpdate();
};

