// CMyMenu.cpp: 实现文件
//
//#include "pch.h"
#include "stdafx.h"
#include "CMenuEx.h"

// CMyMenu

IMPLEMENT_DYNAMIC(CMenuEx, CMenu)

CMenuEx::CMenuEx()
{
	m_nIndex = 0;
	//m_nFontSize = GetSysFontSize();
	m_nFontSize = 12;
	m_strFontFaceName = _T("宋体");
}

CMenuEx::~CMenuEx()
{

}

BOOL CMenuEx::ChangeMenuItem(CMenu* pMenu, BOOL bTop)
{
	if (pMenu != NULL)
	{
		int nCount = pMenu->GetMenuItemCount();
		for (int i = 0; i < nCount; i++)
		{
			pMenu->GetMenuString(i, m_ItemList[m_nIndex].m_strItemText, MF_BYPOSITION);
			int nItemID = pMenu->GetMenuItemID(i);
			if (nItemID == -1 && bTop)
			{
				nItemID = -2;
			}

			m_ItemList[m_nIndex].m_nItemID = nItemID;
			pMenu->ModifyMenu(i, MF_BYPOSITION | MF_OWNERDRAW | MF_STRING, m_ItemList[m_nIndex].m_nItemID, (LPCTSTR) & (m_ItemList[m_nIndex]));
			m_nIndex += 1;
			/*CMenu* pSubMenu = pMenu->GetSubMenu(i);

			if (pSubMenu != NULL)
			{
				ChangeMenuItem(pSubMenu);
			}*/
		}
		
	}
	return TRUE;
}

BOOL CMenuEx::AttachMenu(UINT nID)
{
	this->LoadMenu(nID);
	return TRUE;
}

void CMenuEx::DrawItemText(CDC* pDC, LPSTR str, CRect rect)
{
	rect.DeflateRect(5, 0);
	pDC->DrawText(str, rect, DT_SINGLELINE | DT_VCENTER);
}

void CMenuEx::DrawTopMenu(CDC* pDC, CRect rect, BOOL bSelected)
{
	if (bSelected)
	{
		pDC->SelectStockObject(BLACK_PEN);
		pDC->Rectangle(&rect);
		rect.DeflateRect(1, 1);
		pDC->FillSolidRect(rect, RGB(150, 185, 255));
	}
	else
	{
		CRect rc;
		AfxGetMainWnd()->GetClientRect(&rc);
		rc.top = rect.top;
		rc.bottom = rect.bottom;
		rc.left = 350;
		rc.right += 4;
		pDC->FillSolidRect(&rc, RGB(192, 192, 192));
		pDC->FillSolidRect(&rect, RGB(192, 192, 192));
	}
}

void CMenuEx::DrawSeparater(CDC* pDC, CRect rect)
{
	if (pDC != NULL)
	{
		pDC->Draw3dRect(rect, RGB(255, 0, 0), RGB(0, 0, 255));
	}
}

// CMyMenu 消息处理程序

void CMenuEx::DrawComMenu(CDC* pDC, CRect rect, COLORREF colorFrom, COLORREF colorTo, BOOL bSelected)
{
	if (bSelected)
	{
		pDC->Rectangle(&rect);
		rect.DeflateRect(1, 1);

		int r1, g1, b1;
		r1 = GetRValue(colorFrom);
		g1 = GetGValue(colorFrom);
		b1 = GetBValue(colorFrom);

		int r2, g2, b2;
		r2 = GetRValue(colorTo);
		g2 = GetGValue(colorTo);
		b2 = GetBValue(colorTo);

		float r3, g3, b3;

		r3 = (float)(r2 - r1) / (float)(rect.Height());
		g3 = (float)(g2 - g1) / (float)(rect.Height());
		b3 = (float)(b2 - b1) / (float)(rect.Height());

		COLORREF r, g, b;
		CPen* pOldPen = new CPen();

		for (int i = rect.top; i < rect.bottom; i++)
		{
			r = r1 + (int)(r3 * (i - rect.top));
			g = g1 + (int)(g3 * (i - rect.top));
			b = b1 + (int)(b3 * (i - rect.top));

			CPen pen(BS_SOLID, 1, RGB(r, g, b));
			pDC->SelectObject(&pen);
			pDC->MoveTo(rect.left, i);
			pDC->LineTo(rect.right, i);
		}

		pDC->SelectObject(pOldPen);
		delete pOldPen;

	}
	else
	{
		pDC->FillSolidRect(rect, RGB(0x000000F9, 0x000000F8, 0x000000F7));
	}
}

void CMenuEx::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CMenu::DrawItem(lpDrawItemStruct);
	COLORREF m_colTextSelected = ::GetSysColor(COLOR_HIGHLIGHTTEXT);
	COLORREF m_colText = ::GetSysColor(COLOR_MENUTEXT);
	COLORREF m_colSelectMenu = ::GetSysColor(COLOR_BACKGROUND);
	COLORREF m_colMenu = ::GetSysColor(COLOR_MENU);
	if (lpDrawItemStruct->CtlType == ODT_MENU)
	{
		if (lpDrawItemStruct->itemData == NULL)
			return;
		unsigned int nState = lpDrawItemStruct->itemState;
		CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
		CString strText = ((MenuItemInfo*)lpDrawItemStruct->itemData)->m_strItemText;
		LPSTR str = strText.GetBuffer(strText.GetLength());
		int nItemID = ((MenuItemInfo*)lpDrawItemStruct->itemData)->m_nItemID;
		CRect rect = lpDrawItemStruct->rcItem;
		pDC->SetBkMode(TRANSPARENT);

		static CRect lastHoverdRect = { 0,0,0,0 };
		static CString	laststr = strText;
		
		// 文字字体和字号设置  
		LOGFONT fontInfo;
		pDC->GetCurrentFont()->GetLogFont(&fontInfo);

		fontInfo.lfHeight = m_nFontSize;
		lstrcpy(fontInfo.lfFaceName, m_strFontFaceName);
		CFont fontCh;
		fontCh.CreateFontIndirect(&fontInfo);
		pDC->SelectObject(&fontCh);

		//初始化选中
		if (m_init && nItemID == 32796)
		{
			m_init = false;
		}

		if (nItemID > 0&&nItemID!=32795 && nItemID != 32803 && nItemID != 32802)
		{
			pDC->SetROP2(R2_NOT);
			CPen penBorder(PS_SOLID, 1, RGB(0, 0, 0));
			CPen* pOldPen = pDC->SelectObject(&penBorder);
			pDC->SelectStockObject(NULL_BRUSH);
			if (lpDrawItemStruct->itemState & ODS_SELECTED)
			{
				
			}
			if (lpDrawItemStruct->itemState & ODS_HOTLIGHT)
			{
				if (lastHoverdRect.Size() != CSize(0, 0)) {
					pDC->FillSolidRect(lastHoverdRect, m_colMenu);
					//pDC->Rectangle(lastHoverdRect);
					DrawItemText(pDC, laststr.GetBuffer(laststr.GetLength()), lastHoverdRect);
				}
				
				pDC->FillSolidRect(rect, RGB(153, 204, 255));
				pDC->Rectangle(rect);
				lastHoverdRect = rect; laststr = strText;
				//pDC->DrawEdge(rect, EDGE_ETCHED, BF_RECT);
			}
			pDC->SelectObject(pOldPen);
			DrawItemText(pDC, str, rect);
		}
	}
}


void CMenuEx::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	// TODO:  添加您的代码以确定指定项的大小
	if (lpMeasureItemStruct->CtlType == ODT_MENU)
	{
		lpMeasureItemStruct->itemHeight = ITEMHEIGHT;
		lpMeasureItemStruct->itemWidth = ITEMWIDTH;

		MenuItemInfo* pMenuItemInfo = (MenuItemInfo*)lpMeasureItemStruct->itemData;


		int nLength = ((MenuItemInfo*)lpMeasureItemStruct->itemData)->m_strItemText.GetLength();
		int amplify = 7;
		if (nLength >= 5)
		{
			amplify = 6;
		}

		lpMeasureItemStruct->itemWidth = nLength * amplify;
		switch (pMenuItemInfo->m_nItemID)
		{
		case 0:
			lpMeasureItemStruct->itemHeight = 1;
			break;
		}
	}
}

int CMenuEx::GetSysFontSize()
{
	HFONT hFont = (HFONT)::GetStockObject(DEFAULT_GUI_FONT);
	if (hFont == NULL)
	{
		return 12;
	}

	LOGFONT lf;
	GetObject(hFont, sizeof(LOGFONT), &lf);

	return abs(lf.lfHeight);
}

LPCTSTR	 CMenuEx::GetSysFontFaceName()
{
	HFONT hFont = (HFONT)::GetStockObject(DEFAULT_GUI_FONT);
	if (hFont == NULL)
	{
		return _T("");
	}

	LOGFONT lf;
	GetObject(hFont, sizeof(LOGFONT), &lf);

	return lf.lfFaceName;
}



void CMenuEx::SetFontInfo(int nSize, const char* szFontFaceName/*=NULL*/)
{
	m_nFontSize = nSize;

	if (szFontFaceName != NULL)
	{
		m_strFontFaceName = (LPCTSTR)szFontFaceName;
	}
}
