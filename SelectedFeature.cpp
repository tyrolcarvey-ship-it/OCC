#include "stdafx.h"
#include "SelectedFeature.h"
#include "Resource.h"


#include "stdafx.h"
#include "SelectedFeature.h"
#include "Resource.h"



IMPLEMENT_DYNCREATE(SelectedFeature, CView)
BEGIN_MESSAGE_MAP(SelectedFeature, CView)
	ON_BN_CLICKED(IDC_BUTTON_TREEVIEW, &SelectedFeature::OnButtonTreeView)
	ON_BN_CLICKED(IDC_BUTTON_LISTVIEW, &SelectedFeature::OnButtonListView)
	ON_NOTIFY(NM_CLICK, ID_TREE1, OnTreeCtrlClick)  // 添加树控件的点击处
	ON_NOTIFY(NM_RCLICK, ID_TREE1, OnTreeCtrlRClick)  // 添加树控件的右键处理
	ON_NOTIFY(NM_RCLICK, ID_List1, OnListCtrlRClick)
	ON_NOTIFY(NM_CLICK, ID_List1, OnListCtrlClick)
	ON_COMMAND(ID_MENU_DELETE_FILE, OnDeleteFile)     // 添加删除文件的菜单命令
	//ON_COMMAND(ID_MENUSAMPLING, ONMenuSampling)
	ON_COMMAND(ID_MENUMEASURE, ONMenuMeasure)
	ON_COMMAND(ID_MENUHIDE, ONMenuHide)
	ON_COMMAND(ID_MENUSHOW, ONMenuShow)
	ON_COMMAND(ID_MENU_TRANSPARENCY, OnMenuTransparency)  // 添加透明度
	ON_COMMAND(ID_MENUDELETE, ONMenuDelete)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
END_MESSAGE_MAP()
// SelectedFeature.cpp


CStl3DLasetDoc* SelectedFeature::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStl3DLasetDoc)));
	return (CStl3DLasetDoc*)m_pDocument;
}
//occ添加模型时list控件也要同步添加元素
void AddItemBack(FeatureType type, CString& str)
{
	SelectedFeature* pList = (SelectedFeature*)((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(1, 0);
	pList->AddItem(type, str);
}

void SelectedFeature::OnInitialUpdate()
{
	CRect rect
		;
	GetClientRect(&rect);
	m_nSplitterPos
		= 200; // 初始分割条位置
	m_bDragging
		= FALSE;

	// 创建字体
	m_font
		.CreatePointFont(120, _T("宋体"));

	// 创建切换按钮（先创建按钮，位置将在OnSize中设置）
	m_btnTreeView
		.Create(_T("测量项目"), WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
			CRect(0, 0, 0, 0), this, IDC_BUTTON_TREEVIEW);
	m_btnTreeView
		.SetFont(&m_font);

	m_btnListView
		.Create(_T("测量程序"), WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
			CRect(0, 0, 0, 0), this, IDC_BUTTON_LISTVIEW);
	m_btnListView
		.SetFont(&m_font);

	// 创建树控件
	m_Tree
		.Create(WS_CHILD | WS_VISIBLE | TVS_HASBUTTONS | TVS_HASLINES | TVS_LINESATROOT | TVS_SHOWSELALWAYS,
			CRect(0, 0, 0, 0), this, ID_TREE1);
	m_Tree
		.SetFont(&m_font);

	// 创建列表控件
	m_List
		.Create(WS_CHILD | LVS_REPORT,
			CRect(0, 0, 0, 0), this, ID_List1);
	m_List
		.SetFont(&m_font);

	// 初始显示树视图
	OnButtonTreeView();
	m_List.ShowWindow(SW_HIDE);
	m_ImageList
		.Create(16, 16, ILC_COLOR24 | ILC_MASK, 9, 9);
	AddBitmapToImageList(IDB_BITMAP39);//0
	AddBitmapToImageList(IDB_BITMAP40);//1
	AddBitmapToImageList(IDB_BITMAP41);//2
	AddBitmapToImageList(IDB_BITMAP43);//3
	AddBitmapToImageList(IDB_BITMAP42);//4
	AddBitmapToImageList(IDB_BITMAP44);//5
	AddBitmapToImageList(IDB_BITMAP45);//26
	AddBitmapToImageList(IDB_BITMAP45);//37
	AddBitmapToImageList(IDB_BITMAP45);//48
	m_Tree
		.SetImageList(&m_ImageList, TVSIL_NORMAL);
	// 创建"测量项目"根节点
	HTREEITEM hRootProject = m_Tree.InsertItem(_T("测量项目"), 0, 0, TVI_ROOT);
	// 创建"特征"根节点
	HTREEITEM hRootFeatures = m_Tree.InsertItem(_T("特征"), 1, 1, hRootProject);
	// 初始化树控件结构
	HTREEITEM hRootPoints
		= m_Tree.InsertItem(_T("点"), 2, 2, hRootFeatures);
	HTREEITEM hRootLines
		= m_Tree.InsertItem(_T("线"), 3, 3, hRootFeatures);
	HTREEITEM hRootPlanes
		= m_Tree.InsertItem(_T("面"), 4, 4, hRootFeatures);

	m_RootNodes
		[(int)FeatureType::VERTEX] = hRootPoints;
	m_RootNodes
		[(int)FeatureType::LINE] = hRootLines;
	m_RootNodes
		[(int)FeatureType::PLANE] = hRootPlanes;

	m_hRootFiles
		= m_Tree.InsertItem(_T("打开的文件"), 5, 5, hRootProject);
	m_FileNodes
		[(int)OpenFileType::STEP] = m_Tree.InsertItem(_T("STEP文件"), 6, 6, m_hRootFiles);
	m_FileNodes
		[(int)OpenFileType::STL] = m_Tree.InsertItem(_T("STL文件"), 7, 7, m_hRootFiles);
	m_FileNodes
		[(int)OpenFileType::PCD] = m_Tree.InsertItem(_T("点云文件"), 8, 8, m_hRootFiles);

	// 初始化列表控件
	m_List
		.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_SINGLESEL | LVS_EX_HEADERDRAGDROP | LVS_EX_CHECKBOXES);
	m_List
		.SetTextColor(RGB(0, 0, 255));
	m_List
		.InsertColumn(0, _T("现存数据"), LVCFMT_LEFT, rect.Width() - 20, 0);

	InitMenu();

	// 确保控件布局正确
	CRect clientRect
		;
	GetClientRect(&clientRect);
	OnSize(0, clientRect.Width(), clientRect.Height());
	// 展开"特征"根节点及其子节点
	m_Tree.Expand(hRootProject, TVE_EXPAND);
	m_Tree.Expand(hRootFeatures, TVE_EXPAND);
	m_Tree.Expand(hRootPoints, TVE_EXPAND);
	m_Tree.Expand(hRootLines, TVE_EXPAND);
	m_Tree.Expand(hRootPlanes, TVE_EXPAND);

	// 展开文件根节点
	m_Tree.Expand(m_hRootFiles, TVE_EXPAND);
	InitMenu();
	// 确保树控件可接收输入
	m_Tree.EnableWindow(TRUE);
	m_Tree.ModifyStyle(0, WS_TABSTOP);
	COccView* occview = (COccView*)(((CMainFrame*)AfxGetMainWnd())->m_OccView);
	occview->SetAddItemCallBack(AddItemBack);
	m_PlnDlg.Create(IDD_DIALOG_MEASUREPLN); m_PlnDlg.ShowWindow(FALSE);
	m_CirDlg.Create(IDD_DIALOG_MEASURECIRCLE); m_CirDlg.ShowWindow(FALSE);
	m_ArcDlg.Create(IDD_DIALOG_MEASUREARC); m_ArcDlg.ShowWindow(FALSE);
	m_LnDlg.Create(IDD_DIALOG_MEASURELN); m_LnDlg.ShowWindow(FALSE);
	m_CYLDlg.Create(IDD_DIALOG_MEASURECYL); m_CYLDlg.ShowWindow(FALSE);
	// TODO: 在此添加专用代码和/或调用基类
	OnSize(0, clientRect.Width(), clientRect.Height()); 
}

void SelectedFeature::OnListCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	CPoint pt;
	GetCursorPos(&pt);
	m_List.ScreenToClient(&pt);

	UINT flags = 0;
	int nItem = m_List.HitTest(pt, &flags);

	if (flags & LVHT_ONITEM) // 鼠标在列表项上
	{
		m_List.ClientToScreen(&pt);

		// 清除所有选择并重置颜色
		for (int i = 0; i < m_List.GetItemCount(); i++) {
			m_List.SetItemState(i, 0, LVIS_SELECTED);
			// 重置所有项为黑色
			m_List.SetTextColor(RGB(0, 0, 0));
		}

		// 选中当前项并设置为蓝色
		m_List.SetItemState(nItem, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
		m_List.SetTextColor(RGB(0, 0, 255)); // 设置选中项为蓝色

		CString strItem = m_List.GetItemText(nItem, 0);
		auto it = map.find(std::string(strItem));
		if (it != map.end()) {
			((CMainFrame*)AfxGetMainWnd())->m_OccView->HighLight(it->second);
		}
		// 同步树控件：查找并选中对应节点
		HTREEITEM hFoundItem = NULL;
		// 在所有根节点中查找
		for (auto& rootPair : m_RootNodes) {
			HTREEITEM hRoot = rootPair.second;
			hFoundItem = FindTreeItemByText(hRoot, strItem);
			if (hFoundItem != NULL) {
				break;
			}
		}
		// 在文件节点中查找
		if (!hFoundItem && m_hRootFiles) {
			hFoundItem = FindTreeItemByText(m_hRootFiles, strItem);
		}

		if (hFoundItem != NULL) {
			// 清除树控件的所有选择
			HTREEITEM hSelected = m_Tree.GetSelectedItem();
			if (hSelected) {
				m_Tree.SelectItem(NULL);
				m_Tree.SetTextColor(RGB(0, 0, 0)); // 重置为黑色
			}

			// 选中树节点并设置为蓝色
			m_Tree.SelectItem(hFoundItem);
			m_Tree.SetTextColor(RGB(0, 0, 255)); // 设置选中项为蓝色
			// 确保节点可见（展开父节点）
			m_Tree.EnsureVisible(hFoundItem);
		}

		// 刷新控件以显示新颜色
		m_List.Invalidate();
		m_Tree.Invalidate();

		// 显示菜单
		m_listMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, this);
	}

	*pResult = 0;
}
HTREEITEM SelectedFeature::FindTreeItemByText(HTREEITEM hStartItem, const CString& strText)
{
	if (hStartItem == NULL)
		return NULL;

	// 检查当前节点
	CString strItemText = m_Tree.GetItemText(hStartItem);
	if (strItemText == strText)
		return hStartItem;

	// 检查子节点
	HTREEITEM hChild = m_Tree.GetChildItem(hStartItem);
	while (hChild != NULL)
	{
		HTREEITEM hFound = FindTreeItemByText(hChild, strText);
		if (hFound != NULL)
			return hFound;
		hChild = m_Tree.GetNextSiblingItem(hChild);
	}

	return NULL;
}
void SelectedFeature::OnListCtrlClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	CPoint pt;
	GetCursorPos(&pt);
	m_List.ScreenToClient(&pt);

	UINT flags = 0;
	int nItem = m_List.HitTest(pt, &flags);

	if (nItem > -1) {
		CString strItem = m_List.GetItemText(nItem, 0);
		auto it = map.find(std::string(strItem));
		if (it != map.end()) {
			((CMainFrame*)AfxGetMainWnd())->m_OccView->HighLight(it->second);
		}

		// 同步树控件：查找并选中对应节点
		HTREEITEM hFoundItem = NULL;

		// 在所有根节点中查找
		for (auto& rootPair : m_RootNodes) {
			HTREEITEM hRoot = rootPair.second;
			hFoundItem = FindTreeItemByText(hRoot, strItem);
			if (hFoundItem != NULL) {
				break;
			}
		}

		// 在文件节点中查找
		if (!hFoundItem && m_hRootFiles) {
			hFoundItem = FindTreeItemByText(m_hRootFiles, strItem);
		}

		if (hFoundItem != NULL) {
			// 选中树节点
			m_Tree.SelectItem(hFoundItem);
			// 确保节点可见（展开父节点）
			m_Tree.EnsureVisible(hFoundItem);
		}
	}

	*pResult = 0;
}

void SelectedFeature::OnTreeCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult)
{
    CPoint pt;
    GetCursorPos(&pt);
    m_Tree.ScreenToClient(&pt);

    HTREEITEM hItem = m_Tree.HitTest(pt, NULL);
    if (!hItem) {
        *pResult = 0;
        return;
    }
    // 获取选中项文本
    CString strItem = m_Tree.GetItemText(hItem);
    m_Tree.SelectItem(hItem);
    m_Tree.ClientToScreen(&pt);  // 转换坐标为屏幕坐标（仅需一次）

    // 1. 检查是否是文件节点（在文件树下的子节点）
    HTREEITEM hParent = m_Tree.GetParentItem(hItem);
    if (hParent == m_hRootFiles)
    {
        // 这是文件根节点下的类型节点（如"STP/STEP文件"），不处理
        *pResult = 0;
        return;
    }
    // 2. 检查是否是具体文件节点（类型节点的子节点）
    if (hParent && m_Tree.GetParentItem(hParent) == m_hRootFiles)
    {
        // 这是具体文件节点，显示文件操作菜单
        CMenu fileMenu;
        fileMenu.CreatePopupMenu();
        fileMenu.AppendMenu(MF_STRING, ID_MENU_DELETE_FILE, _T("删除文件"));
        fileMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, this);
        *pResult = 0;
        return;
    }

    // 3. 同步List控件选中状态
    for (int i = 0; i < m_List.GetItemCount(); i++)
    {
        if (m_List.GetItemText(i, 0) == strItem)
        {
            // 清除所有选择
            for (int j = 0; j < m_List.GetItemCount(); j++) {
                m_List.SetItemState(j, 0, LVIS_SELECTED);
            }
            // 只选中当前项
            m_List.SetItemState(i, LVIS_SELECTED, LVIS_SELECTED);
            m_List.EnsureVisible(i, FALSE);
            break;
        }
    }

    // 4. 高亮OCC视图中的对应元素
    auto it = map.find(std::string(strItem));
    if (it != map.end()) {
        ((CMainFrame*)AfxGetMainWnd())->m_OccView->HighLight(it->second);
    }

    // 5. 显示特征节点的完整功能菜单（仅一次！删除多余的第二次调用）
    if (m_listMenu.GetSafeHmenu()) {
        m_listMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, this);
    }

    *pResult = 0;
}

//右击list列表项弹出菜单
void SelectedFeature::InitMenu()
{
	/*m_rotatemenu.CreatePopupMenu();
	m_rotatemenu.AppendMenuA(MF_STRING, ID_MENU9, _T("x向矫正"));
	m_rotatemenu.AppendMenuA(MF_STRING, ID_MENU10, _T("y向矫正"));
	m_rotatemenu.AppendMenuA(MF_STRING, ID_MENU11, _T("z向矫正"));
	SetmenuBitmap(&m_rotatemenu, IDB_BITMAP7, 0);
	SetmenuBitmap(&m_rotatemenu, IDB_BITMAP8, 1);
	SetmenuBitmap(&m_rotatemenu, IDB_BITMAP9, 2);*/
	m_listMenu.CreatePopupMenu();
	//m_listMenu.CreatePopupMenu();
	// ... 其他菜单项 ...
	//m_listMenu.AppendMenuA(MF_STRING, ID_MENU_TRANSPARENCY, _T("透明度开关"));
	// ... 其他菜单项 ...
	//m_planemenu.AppendMenuA(MF_POPUP, (UINT)m_rotatemenu.m_hMenu, _T("手动矫正"));
	m_listMenu.AppendMenuA(MF_STRING, ID_MENU_TRANSPARENCY, _T("透明度开关"));
	m_listMenu.AppendMenuA(MF_STRING, ID_MENUMEASURE, _T("测量"));
	m_listMenu.AppendMenuA(MF_STRING, ID_MENUHIDE, _T("隐藏"));
	m_listMenu.AppendMenuA(MF_STRING, ID_MENUSHOW, _T("显示"));
	m_listMenu.AppendMenuA(MF_STRING, ID_MENUDELETE, _T("删除"));
	m_listMenu.AppendMenuA(MF_STRING, ID_MENU_DELETE_FILE, _T("删除文件"));

	SetmenuBitmap(&m_listMenu, IDB_BITMAP4, 0);
	SetmenuBitmap(&m_listMenu, IDB_BITMAP2, 1);
	SetmenuBitmap(&m_listMenu, IDB_BITMAP5, 2);
	SetmenuBitmap(&m_listMenu, IDB_BITMAP6, 3);
}
void SelectedFeature::ClearFeatureNodes()
{
	// 清除所有特征节点（点、线、面）
	for (auto& rootPair : m_RootNodes) {
		HTREEITEM hRoot = rootPair.second;

		// 删除所有子节点
		HTREEITEM hChild = m_Tree.GetChildItem(hRoot);
		while (hChild != NULL) {
			HTREEITEM hNext = m_Tree.GetNextSiblingItem(hChild);
			m_Tree.DeleteItem(hChild);
			hChild = hNext;
		}
	}

	// 清除列表控件
	m_List.DeleteAllItems();
	map.clear();

	// 清除特征菜单中的内容
	if (((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu) {
		((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->ClearDialog();
	}


}
// 替换 AddIconToImageList 函数
void SelectedFeature::AddBitmapToImageList(UINT bitmapID)
{
	CBitmap bmp;
	if (bmp.LoadBitmap(bitmapID)) {
		m_ImageList.Add(&bmp, RGB(0, 0, 0)); // 使用黑色作为掩码色
		bmp.DeleteObject();
	}
	else {
		TRACE(_T("Failed to load bitmap: 0x%X\n"), bitmapID);
	}
}
void SelectedFeature::OnTreeCtrlClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	CPoint pt;
	GetCursorPos(&pt);
	m_Tree.ScreenToClient(&pt);

	HTREEITEM hItem = m_Tree.HitTest(pt, NULL);
	if (!hItem) {
		*pResult = 0;
		return;
	}

	// 获取选中项文本
	CString strItem = m_Tree.GetItemText(hItem);

	// 通过主框架获取FileView
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	if (!pMainFrame) return;

	FileView* pFileView = (FileView*)pMainFrame->m_wndSplitterWnd2.GetPane(0, 0);
	if (!pFileView || !pFileView->IsKindOf(RUNTIME_CLASS(FileView))) return;
	// 在文件列表中查找匹配项并选中
	for (int i = 0; i < pFileView->m_List.GetItemCount(); i++) {
		CString strListItem = pFileView->m_List.GetItemText(i, 0);
		if (strListItem == strItem) {
			// 取消其他选中项
			for (int j = 0; j < pFileView->m_List.GetItemCount(); j++) {
				pFileView->m_List.SetItemState(j, 0, LVIS_SELECTED);
			}
			// 选中当前项
			pFileView->m_List.SetItemState(i, LVIS_SELECTED, LVIS_SELECTED);
			// 触发文件切换
			pFileView->SwitchView(i);
			break;
		}
	}

	*pResult = 0;
}
void SelectedFeature::AddFileNode(OpenFileType type, const CString& fileName)
{
	// Create root files node if it doesn't exist
	if (m_hRootFiles == NULL) {
		m_hRootFiles = m_Tree.InsertItem(_T("文件"), 9, 9, TVI_ROOT);
	}

	// Create category node if it doesn't exist
	HTREEITEM hCategory = NULL;
	CString categoryName;

    switch (type) {
    case OpenFileType::STL:
        categoryName = _T("STL文件");  // 与OnInitialUpdate一致
        break;
    case OpenFileType::PCD:
        categoryName = _T("点云文件");  // 与OnInitialUpdate一致
        break;
    case OpenFileType::RAW:
        categoryName = _T("CT文件");  // 新增分类，挂在“打开的文件”下
        break;
    case OpenFileType::IGS:
        categoryName = _T("IGS文件");  // 新增分类，挂在“打开的文件”下
        break;
    case OpenFileType::STP:
    case OpenFileType::STEP:  // 合并STEP和STP为同一分类
        categoryName = _T("STEP文件");  // 与OnInitialUpdate中“STEP文件”一致
        break;
    }	// Check if category exists
	hCategory = FindCategoryNode(categoryName);

	// Create category if not found
	if (hCategory == NULL) {
		hCategory = m_Tree.InsertItem(categoryName, 6, 6, m_hRootFiles);
		m_FileNodes[(int)type] = hCategory;
	}

	// Add the file node
	m_Tree.InsertItem(fileName,8, 8, hCategory);

	// Expand the tree
	m_Tree.Expand(m_hRootFiles, TVE_EXPAND);
	m_Tree.Expand(hCategory, TVE_EXPAND);

	//// Update the view
	//Invalidate();
	//UpdateWindow();
}
HTREEITEM SelectedFeature::FindCategoryNode(const CString& categoryName)
{
    HTREEITEM hChild = m_Tree.GetChildItem(m_hRootFiles);  // 从“打开的文件”的子节点开始找
    while (hChild != NULL) {
        if (m_Tree.GetItemText(hChild) == categoryName) {
            return hChild;  // 找到已存在的分类节点
        }
        hChild = m_Tree.GetNextSiblingItem(hChild);
    }
    return NULL;  // 未找到
}
//菜单项设置图标
void SelectedFeature::SetmenuBitmap(CMenu* menu, UINT bitmapId, UINT index)
{
	HBITMAP hBmp = (HBITMAP)::LoadImage(AfxGetResourceHandle(),
		MAKEINTRESOURCE(bitmapId),
		IMAGE_BITMAP,
		32, 32, // cx,cy
		LR_CREATEDIBSECTION | LR_LOADMAP3DCOLORS);

	CBitmap bmp;
	bmp.Attach(hBmp);
	menu->SetMenuItemBitmaps(index, MF_BYPOSITION, &bmp, &bmp);
	bmp.Detach();
}
//菜单项响应函数，点击隐藏
void SelectedFeature::ONMenuHide()
{
	for (int i = 0; i < m_List.GetItemCount(); i++)
	{
		if (m_List.GetItemState(i, LVIS_FOCUSED) == LVIS_FOCUSED)
		{
			CString str = m_List.GetItemText(i, 0);
			((CMainFrame*)AfxGetMainWnd())->m_OccView->Hide(map[str.GetBuffer()]);
			break;
		}
	}
}
//菜单项响应函数，点击删除元素
// 菜单项响应函数，点击删除元素（每次只删除一个选中的元素）
void SelectedFeature::ONMenuDelete()
{
	// 查找选中的列表项
	int nSelectedItem = -1;
	CString strSelectedName;
	for (int i = 0; i < m_List.GetItemCount(); i++) {
		if (m_List.GetItemState(i, LVIS_SELECTED) & LVIS_SELECTED) {
			nSelectedItem = i;
			strSelectedName = m_List.GetItemText(i, 0);
			break; // 只处理第一个选中的项
		}
	}

	if (nSelectedItem == -1)
		return;

	// 获取OccView索引
	auto it = map.find(std::string(strSelectedName));
	if (it == map.end())
		return;

	int occIndex = it->second;

	// 1. 从OccView中删除元素
	((CMainFrame*)AfxGetMainWnd())->m_OccView->Delete(occIndex);

	// 2. 从树控件中删除对应节点
	DeleteTreeNodeByName(strSelectedName);

	// 3. 从列表控件中删除
	m_List.DeleteItem(nSelectedItem);

	// 4. 从映射中删除
	map.erase(std::string(strSelectedName));

	// 5. 更新其他元素的OccView索引
	for (auto& pair : map) {
		if (pair.second > occIndex) {
			pair.second--;
		}
	}
	// 删除列表项后刷新
	m_List.Invalidate();
	m_List.UpdateWindow();
	// 6. 更新其他UI组件
	switch (GetFeatureType(std::string(strSelectedName))) {
	case FeatureType::PLANE:
		((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->DeletePlane(strSelectedName);
		break;
	case FeatureType::LINE:
		((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->DeleteLine(strSelectedName);
		break;
	case FeatureType::VERTEX:
		((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->DeleteVertex(strSelectedName);
		break;
	default:
		break;
	}
}
// 根据名称删除树节点 - 修复版
void SelectedFeature::DeleteTreeNodeByName(const CString& strItemName)
{
	// 遍历所有根节点类型（点、线、面）
	for (auto& rootPair : m_RootNodes) {
		HTREEITEM hRoot = rootPair.second;

		// 遍历该类型下的所有子节点
		HTREEITEM hChild = m_Tree.GetChildItem(hRoot);
		while (hChild != NULL) {
			CString strNodeText = m_Tree.GetItemText(hChild);
			if (strNodeText == strItemName) {
				// 找到匹配项，删除节点
				HTREEITEM hNext = m_Tree.GetNextSiblingItem(hChild);
				m_Tree.DeleteItem(hChild);
				hChild = hNext;  // 继续处理下一个节点
				return;          // 找到后立即返回
			}
			else {
				hChild = m_Tree.GetNextSiblingItem(hChild);
			}
		}
	}
}
//菜单项响应函数，点击显示
void SelectedFeature::ONMenuShow()
{
	for (int i = 0; i < m_List.GetItemCount(); i++)
	{
		if (m_List.GetItemState(i, LVIS_FOCUSED) == LVIS_FOCUSED)
		{
			if (((CMainFrame*)AfxGetMainWnd())->GetActiveView() == OccView)
			{
				CString str = m_List.GetItemText(i, 0);
				((CMainFrame*)AfxGetMainWnd())->m_OccView->Show(map[str.GetBuffer()]);
				break;
			}
			else
			{
				CStl3DLasetView* pView = (CStl3DLasetView*)(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd1.GetPane(0, 1));
				vector<ShowList>& planelist = pView->ActiveSelect.planelist; vector<ShowList>& linelist = pView->ActiveSelect.linelist;
				auto planenum = find(PlaneIndex.begin(), PlaneIndex.end(), i);
				auto linenum = find(LineIndex.begin(), LineIndex.end(), i);
				if (planenum != PlaneIndex.end())//选择项为平面
				{
					int pos = std::distance(PlaneIndex.begin(), planenum);//第几个面
					planelist[pos].state = true;
					pView->SetUpdate(DrawType::quad);
				}
				else if (linenum != LineIndex.end())
				{
					int pos = std::distance(LineIndex.begin(), linenum);//第几条线
					linelist[pos].state = true;
					pView->SetUpdate(DrawType::line);
				}
				break;
			}
		}
	}

}
void SelectedFeature::OnDeleteFile()
{
	HTREEITEM hSelected = m_Tree.GetSelectedItem();
	if (!hSelected) return;

	// 获取文件节点信息
	CString strFile = m_Tree.GetItemText(hSelected);

	// 通过主框架获取FileView
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	if (!pMainFrame) return;

	// 假设FileView是分割窗口的第一个窗格
	CView* pView = (CView*)pMainFrame->m_wndSplitterWnd2.GetPane(0, 0);
	if (!pView || !pView->IsKindOf(RUNTIME_CLASS(FileView)))
	{
		AfxMessageBox(_T("无法访问文件视图"));
		return;
	}

	FileView* pFileView = (FileView*)pView;

	// 在文件列表中查找匹配项
	bool bFound = false;
	for (int i = 0; i < pFileView->m_List.GetItemCount(); i++)
	{
		CString strListItem = pFileView->m_List.GetItemText(i, 0);
		if (strListItem == strFile)
		{
			// 保存当前选择状态
			BOOL bWasSelected = (pFileView->m_List.GetItemState(i, LVIS_SELECTED) == LVIS_SELECTED);
			pFileView->m_List.SetItemState(i, LVIS_SELECTED, LVIS_SELECTED);
			// 调用FileView的删除功能
			pFileView->ONMenuDelete();

			// 从树控件中删除节点
			m_Tree.DeleteItem(hSelected);

			bFound = true;
			break;
		}
	}

	if (!bFound)
	{
		AfxMessageBox(_T("未找到对应的文件项"));
	}
	// Delete from tree view
	HTREEITEM hParent = m_Tree.GetParentItem(hSelected);
	if (hParent == m_hRootFiles)
	{
		// Delete all children of file type node
		HTREEITEM hChild = m_Tree.GetChildItem(hSelected);
		while (hChild)
		{
			HTREEITEM hNext = m_Tree.GetNextSiblingItem(hChild);
			m_Tree.DeleteItem(hChild);
			hChild = hNext;
		}
	}
	else if (hParent && m_Tree.GetParentItem(hParent) == m_hRootFiles)
	{
		// Delete the specific file node
		m_Tree.DeleteItem(hSelected);
	}
	// Clear and refresh the feature list
	ClearList();
	for (std::map<int, HTREEITEM>::iterator it = m_RootNodes.begin();
		it != m_RootNodes.end(); ++it)
	{
		HTREEITEM hRoot = it->second;
		HTREEITEM hChild = m_Tree.GetChildItem(hRoot);
		while (hChild)
		{
			HTREEITEM hNext = m_Tree.GetNextSiblingItem(hChild);
			m_Tree.DeleteItem(hChild);
			hChild = hNext;
		}
	}//may want to add additional cleanup here depending on your needs

}
// 修改ONMenuMeasure函数，移除参数
void SelectedFeature::ONMenuMeasure()
{
	// 获取选中项
	int nSelected = -1;
	CString strName
		;
	for (int i = 0; i < m_List.GetItemCount(); i++) {
		if (m_List.GetItemState(i, LVIS_SELECTED)) {
			nSelected
				= i;
			strName
				= m_List.GetItemText(i, 0);
			break;
		}
	}

	if (nSelected == -1) return;

	// 获取对应的OCC形状
	auto it = map.find(std::string(strName));
	if (it == map.end()) return;


	m_PlnDlg.ShowWindow(FALSE);
	m_CirDlg.ShowWindow(FALSE);
	m_LnDlg.ShowWindow(FALSE);
	m_ArcDlg.ShowWindow(FALSE);

	bool hasSelected = false;
	for (int i = 0; i < m_List.GetItemCount(); i++)
	{
		// 修正：使用LVIS_SELECTED判断选中状态
		if ((m_List.GetItemState(i, LVIS_SELECTED) & LVIS_SELECTED) != 0)
		{
			hasSelected = true;
			CString str = m_List.GetItemText(i, 0);
			FeatureType type = GetFeatureType(str.GetString());

			// 根据元素类型显示对应测量对话框
			switch (type) {
			case FeatureType::PLANE:
				m_PlnDlg.SetSelectItem(i);
				m_PlnDlg.ShowWindow(SW_SHOW);
				break;
			case FeatureType::CIRCLE:
				m_CirDlg.SetSelectItem(str);
				m_CirDlg.ShowWindow(SW_SHOW);
				break;
			case FeatureType::ARC:
				m_ArcDlg.SetSelectItem(str);
				m_ArcDlg.ShowWindow(SW_SHOW);
				break;
			case FeatureType::LINE:
				m_LnDlg.SetSelectItem(str);
				m_LnDlg.ShowWindow(SW_SHOW);
				break;
			case FeatureType::CYLINDER:
				m_CYLDlg.SetSelectItem(str);
				m_CYLDlg.ShowWindow(SW_SHOW);
				break;
			default:
				AfxMessageBox(_T("该类型元素暂不支持测量"));
				break;
			}
		}
	}

	// 若未选中任何元素，显示提示
	if (!hasSelected) {
		AfxMessageBox(_T("请先选中要测量的元素"));
	}
}
//菜单项响应函数，点击面元素均匀取样
void SelectedFeature::ONMenuSampling()
{
	COccView* occView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;
	for (int i = 0; i < m_List.GetItemCount(); i++)
	{
		if (m_List.GetItemState(i, LVIS_FOCUSED) == LVIS_FOCUSED)
		{
			CString str = m_List.GetItemText(i, 0);
			if (str.Find("PLN") == -1)
				return;
			TopoDS_Shape shape = occView->GetShape(map[str.GetBuffer()]);
			TopoDS_Face face = TopoDS::Face(shape);
			((CMainFrame*)AfxGetMainWnd())->m_OccView->FaceSampling(face);
			break;
		}
	}
}
int SelectedFeature::GetIconIndexByFeatureType(FeatureType type)
{
	switch (type)
	{
		// 点分支：所有子节点用点图标（索引2，对应IDB_BITMAP37）
	case FeatureType::VERTEX:
		return 2;

		// 线分支：所有子节点用线图标（索引3，对应IDB_BITMAP38）
	case FeatureType::LINE:
	case FeatureType::CIRCLE:
	case FeatureType::ARC:
	case FeatureType::ELLIPSE:
	case FeatureType::CURVE:
		return 3;

		// 面分支：所有子节点用面图标（索引4，对应IDB_BITMAP39）
	case FeatureType::PLANE:
	case FeatureType::CONE:
	case FeatureType::CYLINDER:
	case FeatureType::CURVED_SURFACE:
		return 4;

		// 未知类型：默认返回0（避免异常）
	default:
		TRACE(_T("GetIconIndexByFeatureType: 未知类型=%d\n"), type);
		return 0;
	}
}
//list控件添加元素特征，并同步更新到构造元素窗口和建立坐标系窗口
void SelectedFeature::AddItem(FeatureType type, CString& str)
{

	if (((CMainFrame*)AfxGetMainWnd())->GetActiveView() == OccView)
	{
		CString columnTitle;
		static int planenum, conenum, cylindernum, surfacenum, linenum, circlenum, arcnum, ellipsenum, curvenum, vertexnum;
		if (m_List.GetItemCount() == 0)
		{
			planenum = 0, conenum = 0, cylindernum = 0, surfacenum = 0,
				linenum = 0, circlenum = 0, arcnum = 0, ellipsenum = 0, curvenum = 0, vertexnum = 0;
		}
		HTREEITEM hRoot = NULL;
		switch (type)
		{
		case FeatureType::PLANE:
		case FeatureType::CONE:
		case FeatureType::CYLINDER:
		case FeatureType::CURVED_SURFACE:
			hRoot = m_RootNodes[(int)FeatureType::PLANE];
			break;

		case FeatureType::LINE:
		case FeatureType::CIRCLE:
		case FeatureType::ARC:
		case FeatureType::ELLIPSE:
		case FeatureType::CURVE:
			hRoot = m_RootNodes[(int)FeatureType::LINE];
			break;

		case FeatureType::VERTEX:
			hRoot = m_RootNodes[(int)FeatureType::VERTEX];
			break;

		default:
			break;
		}
		int iconIndex = GetIconIndexByFeatureType(type);
		// 生成节点名称
		switch (type)
		{
		case FeatureType::PLANE:
			columnTitle.Format(_T("PLN%d"), ++planenum);
			((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->AddPlane(planenum);
			break;
		case FeatureType::CONE:
			columnTitle.Format(_T("CON%d"), ++conenum);
			break;
		case FeatureType::CYLINDER:
			columnTitle.Format(_T("CYL%d"), ++cylindernum);
			break;
		case FeatureType::CURVED_SURFACE:
			columnTitle.Format(_T("曲面%d"), ++surfacenum);
			break;
		case FeatureType::LINE:
			columnTitle.Format(_T("LN%d"), ++linenum);
			((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->AddLine(linenum);
			break;
		case FeatureType::CIRCLE:
			columnTitle.Format(_T("CIR%d"), ++circlenum);
			m_PlnDlg.m_comboStartDir.AddString(columnTitle);
			break;
		case FeatureType::ARC:
			columnTitle.Format(_T("ARC%d"), ++arcnum);
			break;
		case FeatureType::ELLIPSE:
			columnTitle.Format(_T("ELLI%d"), ++ellipsenum);
			break;
		case FeatureType::CURVE:
			columnTitle.Format(_T("曲线%d"), ++curvenum);
			break;
		case FeatureType::VERTEX:
			columnTitle.Format(_T("PT%d"), ++vertexnum);
			((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->AddVertex(vertexnum);
			break;
		default:
			break;
		}

		str = columnTitle;

		// 添加到列表控件
		m_List.InsertItem(m_List.GetItemCount(), columnTitle);
		map[columnTitle.GetBuffer()] = m_List.GetItemCount();
		// 使用CString作为键（已修正）

		// 添加到树控件（如果根节点有效）
		if (hRoot) {
			m_Tree.InsertItem(columnTitle, iconIndex, iconIndex, hRoot);
			// 展开根节点
			m_Tree.Expand(hRoot, TVE_EXPAND);
		}
		// 在生成名称后添加
		TRACE(_T("添加元素: 类型=%d, 名称=%s\n"), type, columnTitle);


	}
	else if (((CMainFrame*)AfxGetMainWnd())->GetActiveView() == StlView)
	{
		// 保持原有逻辑
	}
}
FeatureType SelectedFeature::GetFeatureType(string str)
{
	if (str.find("PLN") != string::npos)
		return FeatureType::PLANE;
	else if (str.find("CYL") != string::npos)
		return FeatureType::CYLINDER;
	else if (str.find("CON") != string::npos)
		return FeatureType::CONE;
	else if (str.find("曲面") != string::npos)
		return FeatureType::CURVED_SURFACE;
	else if (str.find("LN") != string::npos)
		return FeatureType::LINE;
	else if (str.find("CIR") != string::npos)
		return FeatureType::CIRCLE;
	else if (str.find("ARC") != string::npos)
		return FeatureType::ARC;
	else if (str.find("ELLI") != string::npos)
		return FeatureType::ELLIPSE;
	else if (str.find("曲线") != string::npos)
		return FeatureType::CURVE;
	else if (str.find("PT") != string::npos)
		return FeatureType::VERTEX;

	return FeatureType::NONE;
}
void SelectedFeature::ClearList()
{
	m_List.DeleteAllItems();
	map.clear();
	//((CMainFrame*)AfxGetMainWnd())->m_FeatureMenu->ClearDialog();

}

void SelectedFeature::OnDraw(CDC* /*pDC*/)
{
	// TODO: 在此添加专用代码和/或调用基类
}
void SelectedFeature::OnButtonTreeView()
{
	m_bShowSplitter = TRUE;  // 不显示分割条
	m_Tree.ShowWindow(SW_SHOW);
	m_List.ShowWindow(SW_HIDE);
	CRect rect;
	GetClientRect(&rect);
	OnSize(0, rect.Width(), rect.Height());
}

void SelectedFeature::OnButtonListView()
{
	m_bShowSplitter = false;  // 显示分割条
	m_Tree.ShowWindow(SW_SHOW);
	m_List.ShowWindow(SW_SHOW);
	CRect rect;
	GetClientRect(&rect);
	OnSize(0, rect.Width(), rect.Height());
}

void SelectedFeature::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	// 按钮高度和间距
	const int BUTTON_HEIGHT = 25;
	const int BUTTON_WIDTH = 100;
	const int BUTTON_MARGIN = 10;
	const int BUTTON_SPACING = 10;
	// 分割条宽度
	const int SPLITTER_WIDTH = 5;

	// 1. 先放置底部按钮（固定在底部）
	int buttonY = cy - BUTTON_HEIGHT - BUTTON_MARGIN;
	m_btnTreeView.MoveWindow(BUTTON_MARGIN, buttonY, BUTTON_WIDTH, BUTTON_HEIGHT);
	m_btnListView.MoveWindow(BUTTON_MARGIN + BUTTON_WIDTH + BUTTON_SPACING, buttonY, BUTTON_WIDTH, BUTTON_HEIGHT);

	// 2. 计算主控件区域（扣除底部按钮区域）
	int controlTop = 0;
	int controlHeight = cy - BUTTON_HEIGHT - BUTTON_MARGIN * 2;
	if (controlHeight < 0) controlHeight = 0;

	// 3. 调整树控件和列表控件位置
	if (m_bShowSplitter)  // 单控件模式（测量项目）：只显示树控件，不显示分割条
	{
		m_Tree.MoveWindow(0, controlTop, cx, controlHeight);  // 树控件占满主区域
		m_Tree.ShowWindow(SW_SHOW);
		m_List.ShowWindow(SW_HIDE);
		m_rectSplitter.SetRectEmpty();  // 清空分割条矩形（避免无效绘制）
	}
	else  // 双控件模式（测量程序）：显示树+列表，显示分割条
	{
		// 树控件：左侧，宽度为分割条位置
		m_Tree.MoveWindow(0, controlTop, m_nSplitterPos, controlHeight);
		// 分割条：在树控件右侧，宽度为SPLITTER_WIDTH
		m_rectSplitter.SetRect(
			m_nSplitterPos, controlTop,
			m_nSplitterPos + SPLITTER_WIDTH, controlTop + controlHeight
		);
		// 列表控件：右侧，宽度=总宽度-分割条位置-分割条宽度
		int listLeft = m_nSplitterPos + SPLITTER_WIDTH;
		int listWidth = cx - listLeft;
		m_List.MoveWindow(listLeft, controlTop, listWidth, controlHeight);

		// 确保双控件都可见
		m_Tree.ShowWindow(SW_SHOW);
		m_List.ShowWindow(SW_SHOW);
	}

	// 刷新显示（应用新布局）
	Invalidate();
}
void SelectedFeature::OnPaint()
{
	CPaintDC dc(this);
	CView::OnPaint();

	// 只在需要时绘制分割条
	if (m_bShowSplitter)
	{
		DrawSplitterBar(&dc);
	}
}

void SelectedFeature::DrawSplitterBar(CDC* pDC)
{
	if (!m_bShowSplitter) return;

	CBrush brush(GetSysColor(COLOR_3DFACE));
	pDC->FillRect(m_rectSplitter, &brush);

	pDC->Draw3dRect(m_rectSplitter,
		GetSysColor(COLOR_3DHILIGHT),
		GetSysColor(COLOR_3DSHADOW));
}

void SelectedFeature::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (m_rectSplitter.PtInRect(point))
	{
		m_bDragging = TRUE;
		SetCapture();
		m_ptOld = point;

		// 设置拖动光标
		::SetCursor(::LoadCursor(NULL, IDC_SIZEWE));
	}
	else
	{
		CView::OnLButtonDown(nFlags, point);
	}
}

void SelectedFeature::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_bDragging)
	{
		// 计算分割条新位置
		int deltaX = point.x - m_ptOld.x;
		int newSplitterPos = m_nSplitterPos + deltaX;

		// 限制分割条位置（最小100，最大客户区宽度-100）
		CRect rect;
		GetClientRect(&rect);
		if (newSplitterPos < 100) newSplitterPos = 100;
		if (newSplitterPos > rect.Width() - 100)
			newSplitterPos = rect.Width() - 100;

		// 更新分割条位置
		UpdateSplitterPosition(newSplitterPos);
		m_ptOld = point;
	}
	else if (m_rectSplitter.PtInRect(point))
	{
		// 设置左右箭头光标
		::SetCursor(::LoadCursor(NULL, IDC_SIZEWE));
	}
	else
	{
		CView::OnMouseMove(nFlags, point);
	}
}
void SelectedFeature::OnMenuTransparency()
{
	// 获取当前选中的树节点或列表项
	HTREEITEM hSelected = m_Tree.GetSelectedItem();
	if (!hSelected) return;

	// 获取选中项文本
	CString strItem = m_Tree.GetItemText(hSelected);

	// 获取OccView实例
	COccView* pOccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;

	// 在列表中查找对应项
	for (int i = 0; i < m_List.GetItemCount(); i++) {
		if (m_List.GetItemText(i, 0) == strItem) {
			// 调用OccView的透明度切换功能
			pOccView->ToggleTransparency(i);
			break;
		}
	}

	// 更新树节点图标或文本以反映透明度状态
	UpdateTreeItemTransparencyState(hSelected);
}
void SelectedFeature::UpdateTreeItemTransparencyState(HTREEITEM hItem)
{
	if (!hItem) return;

	CString strItem = m_Tree.GetItemText(hItem);
	COccView* pOccView = ((CMainFrame*)AfxGetMainWnd())->m_OccView;

	// 查找对应形状并获取当前透明度状态
	for (int i = 0; i < m_List.GetItemCount(); i++) {
		if (m_List.GetItemText(i, 0) == strItem) {
			Handle(AIS_Shape) shape = pOccView->GetAISShape(i);
			if (!shape.IsNull()) {
				// 根据透明度状态更新树节点显示
				bool isTransparent = (shape->Transparency() > 0.5);
				m_Tree.SetItemState(hItem, isTransparent ? INDEXTOOVERLAYMASK(1) : 0, TVIS_OVERLAYMASK);
				break;
			}
		}
	}
}
void SelectedFeature::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDragging)
	{
		m_bDragging = FALSE;
		ReleaseCapture();
	}
	else
	{
		CView::OnLButtonUp(nFlags, point);
	}
}

void SelectedFeature::UpdateSplitterPosition(int newPos)
{
	if (m_nSplitterPos != newPos)
	{
		m_nSplitterPos = newPos;

		// 更新控件位置
		CRect rect;
		GetClientRect(&rect);
		OnSize(0, rect.Width(), rect.Height());
	}
}