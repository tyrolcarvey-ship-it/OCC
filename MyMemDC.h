#pragma once
#include<afxwin.h>

class CMyMemDC: public CDC
{
	CBitmap m_Bitmap;
	CBitmap* m_pOldBmp;
private:
	CMyMemDC(const CMyMemDC&); //Don't call me
	CMyMemDC& operator=(const CMyMemDC&);//Don't call me
public:
	CMyMemDC(CDC& dc, int width, int height)
	{
		CreateCompatibleDC(&dc);
		m_Bitmap.CreateCompatibleBitmap(&dc, width, height);
		m_pOldBmp = SelectObject(&m_Bitmap);
	}
	CMyMemDC(CDC& dc, CBitmap* pBMP)
	{
		CreateCompatibleDC(&dc);
		m_pOldBmp = SelectObject(pBMP);
	}

	~CMyMemDC()
	{
		SelectObject(m_pOldBmp);
		m_Bitmap.DeleteObject();
		DeleteDC();
	}

	const CBitmap* GetBitmap()const
	{
		return &m_Bitmap;
	}
};