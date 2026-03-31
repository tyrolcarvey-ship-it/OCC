#pragma once
#include <afxwin.h>
#include"MeasurePlnDlg.h"
#include"MeasureCir.h"
#include"MeasureLNDlg.h"
#include"MeasureArcDlg.h"
#include"MeasureCYLDlg.h"
//左侧存储现有数据的树形控件视图类
class SelectedFeature :
    public CView
{
public:
    DECLARE_DYNCREATE(SelectedFeature);
public:
    CButton m_btnLock;  // 新增锁定按钮
    BOOL m_bListLocked; // 是否锁定列表视图
    CSplitterWnd m_wndSplitter
        ;  // 添加分割窗口

    OpenFileType m_CurrentFileType
        ;  // 当前显示的文件类型

    HTREEITEM m_hRootFiles;  // 文件根节点
    std::map<int, HTREEITEM> m_FileNodes;  // 文件类型映射到树节点

    CTreeCtrl m_Tree;
    std::map<int, HTREEITEM> m_RootNodes;  // 使
    //   CMap<int, int, HTREEITEM, HTREEITEM> m_RootNodes; // 根节点映射表（类型 -> 句柄）
       // 或使用 std::map（需包含 <map> 头文件）
    CMap<CString, LPCTSTR, HTREEITEM, HTREEITEM> m_NodeMap; // 元素名称 -> 树节点句柄
    // std::map<int, HTREEITEM> m_RootNodes;
    int FocusIndex = -1;
    vector<int> PlaneIndex;
    vector<int> LineIndex;
    int comindex[3] = { 0,2,0 };//
    glm::vec3 lasttype = { 0.0,0.0,0.0 };//上一次的矫正方向
public:
    CButton m_btnTreeView;  // 切换视图按钮
    CButton m_btnListView;

    BOOL m_bListFloating;  // 是否浮动状态
    CPoint m_dragStartPos; // 拖拽起始位置
    CRect m_listRect;      // 列表窗口原始位置
    CWnd m_floatingListWnd; // 浮动窗口
    CListCtrl m_floatingList; // 浮动列表控件
    BOOL m_bShowSplitter;  // 是否显示分割条
    CListCtrl m_List;
    CMenu m_listMenu;
    CFont m_font;
    //CMenu m_rotatemenu;
    unordered_map<string, int> map;
    MeasurePlnDlg m_PlnDlg;
    MeasureCir m_CirDlg;
    MeasureArcDlg m_ArcDlg;
    MeasureLNDlg m_LnDlg;
    MeasureCYLDlg m_CYLDlg;
    afx_msg void OnSize(UINT nType, int cx, int cy);  // 窗口大小改变时调用
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    void OnMouseMove(UINT nFlags, CPoint point);
    int m_nSplitterPos;       // 分割条位置（树控件的宽度）
    BOOL m_bDragging;         // 是否正在拖动分割条
    CPoint m_ptOld;           // 拖动开始时的鼠标位置
    CRect m_rectSplitter;
    // 分割条矩形区域
    void AddFileNode(OpenFileType type, const CString& fileName);
    HTREEITEM FindCategoryNode(const CString& categoryName);
    void DrawSplitterBar(CDC* pDC);
    void UpdateSplitterPosition(int x);
    void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnPaint();
    void OnButtonTreeView();
    void RecalcLayout();
    void OnButtonListView();
    HTREEITEM FindTreeItemByText(HTREEITEM hStartItem, const CString& strText);
    // 在 SelectedFeature 类的头文件中添加
    CImageList m_ImageList;  // 图像列表，用于存储树控件图标
    CStl3DLasetDoc* GetDocument() const;
    void InitMenu();
    void ClearFeatureNodes(); // 清除特征节点（点、线、面）
    // void AddIconToImageList(UINT iconID);
    void AddBitmapToImageList(UINT bitmapID);
    void OnTreeCtrlClick(NMHDR* pNMHDR, LRESULT* pResult);
    void SetmenuBitmap(CMenu* menu, UINT bitmapId, UINT index);
    //右键单项弹出功能菜单
    CString m_strSelectedTreeNode; // 添加这行声明
    void ONMenuHide();
    void ONMenuDelete();
    void SetSelectItem(int nItem);  // 通过索引设置
    void SetSelectItem(CString strName);  // 通过名称设置
    BOOL m_bLayoutDone = FALSE;
    void DeleteTreeNodeByName(const CString& strItemName);
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
    void ONMenuShow();
    void OnDeleteFile();
    void ONMenuMeasure();
    int GetIconIndexByFeatureType(FeatureType type);
    void ONMenuSampling();
    void AddItem(FeatureType type, CString& str);
    //获取选中项特征类型
    FeatureType GetFeatureType(string str);
    void ClearList();
    void OnTreeCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult);
    void ONMenuTransparency();
    void OnMenuTransparency();
    void UpdateTreeItemTransparencyState(HTREEITEM hItem);
    DECLARE_MESSAGE_MAP()
    virtual void OnDraw(CDC* /*pDC*/);
    void AddSTLFile(const CString& fileName);
    virtual void OnInitialUpdate();
    afx_msg void OnListCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult);
    CMap<CString, LPCTSTR, HTREEITEM, HTREEITEM> m_ItemHandles;
    afx_msg void OnWindowPosChanged(WINDOWPOS* lpwndpos);
    void OnListCtrlClick(NMHDR* pNMHDR, LRESULT* pResult);
    
};

