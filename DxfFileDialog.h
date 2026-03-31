#pragma once
#include "afxdlgs.h"

class CDxfFileDialog : public CFileDialog
{
	DECLARE_DYNAMIC(CDxfFileDialog)

public:
	CDxfFileDialog(BOOL bOpenFileDialog, 
		LPCTSTR lpszDefExt = NULL,
		LPCTSTR lpszFileName = NULL,
		DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		LPCTSTR lpszFilter = NULL,
		CWnd* pParentWnd = NULL);
	virtual ~CDxfFileDialog();

	static BOOL m_ShowPreviewP;
    static HBITMAP m_hPreviewP;
	static CString filename1;
	DECLARE_MESSAGE_MAP()
protected:
public:
	int m_topX;//X最小值
	int m_topY;//Y最小值
	int m_bottomX;//X最大值
	int m_bottomY;//Y最大值
	int m_nPoly;			//多边形条数
	int m_nPoints;		//多边形点的个数
	int m_nPointNum;		//点的总个数

	CPoint* m_floatpoints;		//多边形世界坐标点集
	CPoint* m_lineT;			//多边形的线型集
		BOOL BestBlt(	LPDRAWITEMSTRUCT lpDrawItem, CRect ClientRect);
     BOOL ReadImageFromFile(LPCTSTR lpszFileName);
	void AddPoint(const int pointx,const int pointy);
	void AddLine(const int lineType);
};
