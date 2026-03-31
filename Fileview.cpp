#include "stdafx.h"
#include "Fileview.h"
using namespace std;

#define ID_List1 134
//#define ID_deleteButton 135
#define ID_DELETE_MENU 136

IMPLEMENT_DYNCREATE(FileView, CView)

BEGIN_MESSAGE_MAP(FileView, CView)
	ON_WM_CREATE()
	ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, &FileView::OnNMCustomdraw)
	//ON_COMMAND(ID_deleteButton, OnDeleteButton)
	ON_NOTIFY(NM_CLICK, ID_List1, OnClickList)
	ON_NOTIFY(NM_RCLICK, ID_List1, OnListCtrlRClick)
	ON_COMMAND(ID_DELETE_MENU, ONMenuDelete)
END_MESSAGE_MAP()

FileView::FileView() noexcept
{
}

CStl3DLasetDoc* FileView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStl3DLasetDoc)));
	return (CStl3DLasetDoc*)m_pDocument;
}

//打开新模型后更新列表控件及当前选中项
void FileView::OnDraw(CDC* /*pDC*/)
{
	CStl3DLasetDoc* pDoc = GetDocument();
	if (pDoc->newfile) // 仅处理状态更新，不插入新项
	{
		// 无需再次插入列表项，因为 SyncFileToTreeAfterLoad 已经完成
		int index = m_List.GetItemCount() - 1; // 获取最后一项索引（刚插入的项）

		// 仅更新选中状态（确保新插入的项被选中）
		if (index > 0)
			m_List.SetItemState(index - 1, 0, LVIS_SELECTED);
		m_List.SetItemState(index, LVIS_SELECTED, LVIS_SELECTED);

		pDoc->newfile = false;
		olditem = index;
	}
}
// FileView.cpp
void FileView::SyncFileToTree(int index, const std::string& filename)
{
	SelectedFeature* pFeatureView = ((CMainFrame*)AfxGetMainWnd())->m_FeatureView;
	if (!pFeatureView) return;

	OpenFileType fileType = GetFileType(index);

	// Extract filename without path
	size_t lastSlash = filename.find_last_of("\\/");
	std::string displayName = (lastSlash != std::string::npos) ?
		filename.substr(lastSlash + 1) : filename;

	// Add to tree control
	pFeatureView->AddFileNode(fileType, CString(displayName.c_str()));

	// Update the views
	pFeatureView->Invalidate();
	pFeatureView->UpdateWindow();
}
int FileView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	m_List.Create(
		WS_CHILD | WS_VISIBLE,
		CRect(10, 10, 300, 150), this, ID_List1);
	//m_deletebutton.Create(_T("删除文件"), WS_CHILD | WS_VISIBLE | WS_BORDER, CRect(0, 300, 100, 350), this, ID_deleteButton);
	//m_deletebutton.ShowWindow(SW_SHOWNORMAL);	

	return 0;
}


void FileView::OnInitialUpdate()
{
	// TODO: 在此添加专用代码和/或调用基类
	m_List.ModifyStyle(0, LVS_REPORT | LVS_SHOWSELALWAYS);
	m_List.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_SINGLESEL | LVS_EX_HEADERDRAGDROP | LVS_EX_CHECKBOXES);
	m_List.SetTextColor(RGB(0, 0, 255));                  //显示字体的颜色
	/*DWORD dwStyle = m_List.GetStyle();
	dwStyle |= LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT | LVS_SHOWSELALWAYS;
	m_List.SetExtendedStyle(dwStyle);*/
	CRect  rect;
	m_List.GetClientRect(&rect);
	m_List.InsertColumn(0, _T("打开文件"), LVCFMT_LEFT, rect.Width(), 0);

	m_popmenu.CreatePopupMenu();
	m_popmenu.AppendMenuA(MF_STRING, ID_DELETE_MENU, _T("删除"));
}
//右击响应函数
void FileView::OnListCtrlRClick(NMHDR* pNMHDR, LRESULT* pResult)
{
	CPoint pt; GetCursorPos(&pt);
	m_List.ScreenToClient(&pt);
	UINT flags = 0;
	int nItem = m_List.HitTest(pt, &flags);
	if (flags & LVHT_ONITEM)//鼠标在列表项上
	{
		m_List.SetItemState(nItem, LVIS_SELECTED, LVIS_SELECTED);//选中当前项
		m_popmenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y + 90, this);
	}
}
//删除模型，需要注意区分模型具体类型及删除项是否为当前显示项
void FileView::ONMenuDelete()
{
	// TODO: 在此处添加实现代码.
	if (((CMainFrame*)AfxGetMainWnd())->m_OccView->m_drawBias)
	{
		MessageBoxA("请先停止扫描");
		return;
	}
	CStl3DLasetDoc* pDoc = GetDocument();
	int lastitem;//删除的最后一项索引
	bool deleteflag = false; bool deletePCD = false; bool deleteOcc = false;
	for (int i = 0; i < m_List.GetItemCount(); i++)
	{
		if (m_List.GetItemState(i, LVIS_SELECTED) == LVIS_SELECTED)
			//if ( m_List.GetItemState(i, LVIS_FOCUSED) == LVIS_FOCUSED)
		{
			//pDoc->m_Part.RemoveEntity(pDoc->m_Part.GetEntity(i));
			DeleteEntity(i);
			deletePCD = (GetFileType(i) == OpenFileType::PCD);
			//deleteOcc = IsOccView(i);
			int index = 0;
			//fileName更新
			for (int j = 0; j < fileName->length(); j++) {
				if (i != j)
				{
					fileName[index] = fileName[j];
					index++;//更新后数组长度
				}
			}
			/*POSITION pos = m_List.GetFirstSelectedItemPosition();
			deleteitem = m_List.GetNextSelectedItem(pos);*/
			if (i == olditem)//正在显示项被删除
			{
				deleteflag = true;
			}
			else if (i < olditem)
				olditem--;
			//lastitem = i;
			m_List.DeleteItem(i);
			//i--;
			break;
		}
	}

	if (deleteflag)
	{
		if (m_List.GetItemCount())//删除后还有显示项
		{
			if (olditem == m_List.GetItemCount())
				SwitchView(--olditem);
			else
				SwitchView(olditem);
		}
		else if (deletePCD)//删除了剩下的唯一一项且为pcd
			pDoc->ClosePCDView();
		//if (lastitem == m_List.GetItemCount()&&lastitem)
		//	SwitchView(lastitem - 1);//删除元素后还有元素
		//else
		//{
		//	SwitchView(lastitem);//删除元素包含最后一项
		//	if (deletePCD)
		//	{
		//		pDoc->pSTLModel_Pcd->ClosePCDView();
		//		pDoc->pSTLModel_Pcd->Clear();
		//	}
		//}
	}

}



void FileView::OnNMCustomdraw(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	// TODO: 在此添加控件通知处理程序代码

	*pResult = 0;
}

void FileView::OnClickList(NMHDR* pNMHDR, LRESULT* pResult)
{
	POSITION switchpos = m_List.GetFirstSelectedItemPosition();
	int switchitem = m_List.GetNextSelectedItem(switchpos);
	if ((switchitem != olditem) && (switchitem >= 0))
	{
		SwitchView(switchitem);
	}
}
//切换模型显示
void FileView::SwitchView(int switchitem)
{
	CStl3DLasetDoc* pDoc = GetDocument();

	// Clear the feature list and tree nodes first
	if (((CMainFrame*)AfxGetMainWnd())->m_FeatureView) {
		((CMainFrame*)AfxGetMainWnd())->m_FeatureView->ClearFeatureNodes();
	}

	if (GetFileType(switchitem) == OpenFileType::STL)
	{
		int stlnum = 0;
		for (int k = 0; k < switchitem; k++)
		{
			if (GetFileType(k) == OpenFileType::STL)
				stlnum++;
		}
		pDoc->SwitchToSTL(stlnum);
	}
	else if (GetFileType(switchitem) == OpenFileType::PCD)
	{
		pDoc->SwitchToPCD(fileName[switchitem]);
	}
	else if (GetFileType(switchitem) == OpenFileType::RAW)
	{
		pDoc->SwitchToCT(fileName[switchitem]);
	}
	else if (IsOccView(switchitem))
	{
		int occnum = 0;
		for (int k = 0; k < switchitem; k++)
		{
			if (IsOccView(k))
				occnum++;
		}
		pDoc->SwitchToOcc(occnum);
	}

	olditem = switchitem;

	// Update the feature view
	if (((CMainFrame*)AfxGetMainWnd())->m_FeatureView) {
		((CMainFrame*)AfxGetMainWnd())->m_FeatureView->Invalidate();
		((CMainFrame*)AfxGetMainWnd())->m_FeatureView->UpdateWindow();
	}
}

void FileView::DeleteEntity(int entitynum)
{
	// TODO: 在此处添加实现代码.
	CStl3DLasetDoc* pDoc = GetDocument();
	if (GetFileType(entitynum) == OpenFileType::STL)
	{
		int stlnum = 0;
		for (int k = 0; k < entitynum; k++)
		{
			if (GetFileType(k) == OpenFileType::STL)
				stlnum++;
		}
		pDoc->m_Part.RemoveEntity(pDoc->m_Part.GetEntity(stlnum));
		pDoc->UpdateAllViews(NULL);
	}
	else if (IsOccView(entitynum))
	{
		//((CMainFrame*)AfxGetMainWnd())->SwitchView(0);
		int occnum = 0;
		for (int k = 0; k < entitynum; k++)
		{
			if (IsOccView(k))
				occnum++;
		}
		((CMainFrame*)AfxGetMainWnd())->m_OccView->ClearAISContext(occnum);
		//pDoc->ClearAISContext(occnum);
	}
}
//检查是否为step或igs模型
BOOL FileView::IsOccView(int index)
{
	bool Occflag = fileName[index].find("IGS") != string::npos || fileName[index].find("igs") != string::npos || fileName[index].find("iges") != string::npos || fileName[index].find("IGES") != string::npos ||
		fileName[index].find("step") != string::npos || fileName[index].find("STEP") != string::npos || fileName[index].find("stp") != string::npos || fileName[index].find("STP") != string::npos;
	return Occflag;
}
//根据文件索引获取文件类型
OpenFileType FileView::GetFileType(int fileIndex)
{
	if (fileMap.find(fileIndex) == fileMap.end())
	{
		string filename
			= fileName[fileIndex];
		std
			::transform(filename.begin(), filename.end(), filename.begin(), ::tolower);

		if (filename.find(".stl") != string::npos) {
			fileMap
				[fileIndex] = OpenFileType::STL;
		}
		if (fileName[fileIndex].find("stl") != string::npos || fileName[fileIndex].find("STL") != string::npos)
			fileMap[fileIndex] = OpenFileType::STL;
		else if (fileName[fileIndex].find("pcd") != string::npos || fileName[fileIndex].find("PCD") != string::npos)
			fileMap[fileIndex] = OpenFileType::PCD;
		else if (fileName[fileIndex].find("raw") != string::npos || fileName[fileIndex].find("RAW") != string::npos)
			fileMap[fileIndex] = OpenFileType::RAW;
		else if (fileName[fileIndex].find("IGS") != string::npos || fileName[fileIndex].find("igs") != string::npos || fileName[fileIndex].find("iges") != string::npos || fileName[fileIndex].find("IGES") != string::npos)
			fileMap[fileIndex] = OpenFileType::IGS;
		else if (fileName[fileIndex].find("step") != string::npos || fileName[fileIndex].find("STEP") != string::npos || fileName[fileIndex].find("stp") != string::npos || fileName[fileIndex].find("STP") != string::npos)
			fileMap[fileIndex] = OpenFileType::STP;
		else if (fileName[fileIndex].find("txt") != string::npos || fileName[fileIndex].find("TXT") != string::npos)
			fileMap[fileIndex] = OpenFileType::TXT;
	}
	return fileMap[fileIndex];
}
