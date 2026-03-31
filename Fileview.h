#pragma once
#include <afxwin.h>
#include<afxcview.h>
//#include"Stl3DLasetDoc.h"
enum class OpenFileType {
    STL, PCD, STP, IGS, TXT, RAW, UNKNOWN, STEP,
};
class FileView :
    public CView
{
protected:
    unordered_map<int, OpenFileType> fileMap;
    FileView() noexcept;
    DECLARE_DYNCREATE(FileView);
public:
    void SwitchView(int switchitem);
    void ONMenuDelete();
    CStl3DLasetDoc* GetDocument() const;
    void SyncFileToTree(int index, const std::string& filename);
    //获取选中文件类型
    OpenFileType GetFileType(int fileIndex);
    CListCtrl m_List;
    //右键弹出菜单
    CMenu m_popmenu;
    std::map<CString, int> m_fileIndexMap; // 文件名->模型索引


    int olditem = -1;
    //打开的文件名数组
    std::string fileName[50];  // Fixed-size array of 50 strings
    int fileCount = 0;         // Tracks how many files are actually stored
    CButton m_deletebutton;
    virtual void OnDraw(CDC* /*pDC*/);
    virtual void OnInitialUpdate();
    DECLARE_MESSAGE_MAP()
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnNMCustomdraw(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnClickList(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnListCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult);

    
    void DeleteEntity(int entitynum);
    BOOL IsOccView(int index);

};
