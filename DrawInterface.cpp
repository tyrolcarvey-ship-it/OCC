//#include "pch.h"
#include "stdafx.h"
#include "DrawInterface.h"

//void DrawInterface::DrawReference(CClientDC* pDC,CRect rectCol, PCLMSG* pclmsg)
//{
//	int ColorCnt = 5;  int DecimalCnt = 3;
//	if (ColorCnt == 0 || DecimalCnt == 0) return;
//	//CClientDC pDC(this);
//	CRect rectCol, rectText;
//	//GetClientRect(rectCol);
//	CRect rect;
//	int midpos = (rectCol.bottom - rectCol.top) / 2;
//	rect.top = pclmsg->min_DispY + 20;
//	rect.bottom = pclmsg->max_DispY - 50;
//	rect.left = pclmsg->max_DispX + 20;
//	rect.right = rect.left + 15;
//	int iMin = 0;
//	int iMax = 255;
//	int iRMin = iMin;
//	int iRMax = iMax;
//	int iGMin = iMin;
//	int iGMax = iMax;
//	int iBMin = iMin;
//	int iBMax = iMax;
//	int iR, iG, iB;
//	double iColStep = (4.0 * (iMax - iMin)) / rect.Height();
//
//	for (int iLength = 0; iLength < rect.Height(); iLength++) {
//		//计算RGB
//		int i = iLength;
//		if (i >= 0 && i < rect.Height() / 4) {
//			iR = iRMin;
//			iG = iGMin + i * iColStep;
//			iB = iBMax;
//		}
//		else if (i >= rect.Height() / 4 && i < rect.Height() / 2) {
//			iR = iRMin;
//			iG = iGMax;
//			iB = iBMax - (i - rect.Height() / 4) * iColStep;
//		}
//		else if (i >= rect.Height() / 2 && i < rect.Height() * 3 / 4) {
//			iR = iRMin + (i - rect.Height() / 2) * iColStep;
//			iG = iGMax;
//			iB = iBMin;
//		}
//		else if (i >= rect.Height() * 3 / 4 && i < rect.Height()) {
//			iR = iRMax;
//			iG = iGMax - (i - rect.Height() * 3 / 4) * iColStep;
//			iB = iBMin;
//		}
//		//绘制图像
//		CPen Pen(PS_SOLID, 1, RGB(iR, iG, iB));
//		pDC->SelectObject(&Pen);
//		pDC->MoveTo(rect.left, rect.bottom - iLength);
//		pDC->LineTo(rect.right, rect.bottom - iLength);
//	}
//
//	int step = (rect.bottom - rect.top) / (ColorCnt - 1);
//	CString str, str_temp;
//	float indicate;
//	str_temp.Format("%d", DecimalCnt);
//	rectText.left = pclmsg->max_DispX + 50;;
//	rectText.right = pclmsg->max_DispX + 50 + 12 * DecimalCnt;
//	CPen Pen1(PS_SOLID, 1, RGB(220, 80, 250));
//	pDC->SelectObject(&Pen1);
//
//	for (int i = 0; i < ColorCnt; i++)
//	{
//		rectText.top = rect.top + i * step - 5;
//		rectText.bottom = rectText.top + 5;
//
//		indicate = pclmsg->maxz - ((pclmsg->maxz - pclmsg->minz) / (float)(ColorCnt - 1)) * i;
//		str.Format("%0." + str_temp + "f", indicate);
//		pDC->SetTextColor(RGB(220, 80, 250));
//		pDC->SetBkColor(RGB(255, 255, 255));
//		pDC->DrawText(str, rectText, DT_NOCLIP);
//
//		pDC->MoveTo(rect.right, rectText.top + 6);
//		pDC->LineTo(rect.right + 10, rectText.top + 6);
//		if (i == 0)
//		{
//			rectText.top = rectText.top - 20;
//			rectText.bottom = rectText.bottom - 20;
//			str.Format("Z(um)");
//			pDC->SetTextColor(RGB(220, 80, 250));
//			pDC->SetBkColor(RGB(255, 255, 255));
//			pDC->DrawText(str, rectText, DT_NOCLIP);
//		}
//	}
//}

/*******************************************/
//STL画颜色对比图参考值
/*******************************************/
void DrawInterface::DrawReference(CClientDC* pDC, CRect rectCol, ScreenPara screenPara, double Tolerance, int ColorCnt, int DecimalCnt)
{
	if (ColorCnt == 0 || DecimalCnt == 0) return;
	//CClientDC pDC(this);
	CRect /*rectCol,*/ rectText;
	//GetClientRect(rectCol);
	CRect rect;
	int midpos = (rectCol.bottom - rectCol.top) / 2;
	rect.top = midpos - midpos / 2;
	rect.bottom = midpos + midpos / 2;
	rect.left = rectCol.right - 70;
	rect.right = rectCol.right - 55;
	int iMin = 0;
	int iMax = 255;
	int iRMin = iMin;
	int iRMax = iMax;
	int iGMin = iMin;
	int iGMax = iMax;
	int iBMin = iMin;
	int iBMax = iMax;
	int iR, iG, iB;
	double iColStep;

	for (int iLength = 0; iLength < rect.Height(); iLength++)
	{
		//计算RGB
		int i = iLength;
		if (i >= 0 && i < rect.Height() * 3 / 8)
		{
			iColStep = (8.0 * (iMax - iMin)) / rect.Height() / 3;
			iR = iRMin;
			iG = iGMin + i * iColStep;
			iB = iBMax;
		}
		else if (i >= rect.Height() * 3 / 8 && i < rect.Height() / 2)
		{
			iColStep = (8.0 * (iMax - iMin)) / rect.Height();
			iR = iRMin;
			iG = iGMax;
			iB = iBMax - (i - rect.Height() * 3 / 8) * iColStep;
		}
		else if (i >= rect.Height() / 2 && i < rect.Height() * 5 / 8)
		{
			iColStep = (8.0 * (iMax - iMin)) / rect.Height();
			iR = iRMin + (i - rect.Height() / 2) * iColStep;
			iG = iGMax;
			iB = iBMin;
		}
		else if (i >= rect.Height() * 5 / 8 && i < rect.Height())
		{
			iColStep = (8.0 * (iMax - iMin)) / rect.Height() / 3;
			iR = iRMax;
			iG = iGMax - (i - rect.Height() * 5 / 8) * iColStep;
			iB = iBMin;
		}
		//绘制图像
		CPen Pen(PS_SOLID, 1, RGB(iR, iG, iB));
		pDC->SelectObject(&Pen);
		pDC->MoveTo(rect.left, rect.bottom - iLength);
		pDC->LineTo(rect.right, rect.bottom - iLength);
	}

	int step = (rect.bottom - rect.top) / (ColorCnt - 1);
	CString str, str_temp;
	double indicate;
	str_temp.Format("%d", DecimalCnt);
	rectText.left = rectCol.right - (90 + 10 * DecimalCnt);
	rectText.right = rectCol.right - 80;
	CPen Pen1(PS_SOLID, 1, RGB(220, 80, 250));
	pDC->SelectObject(&Pen1);

	for (int i = 0; i < ColorCnt; i++)
	{
		rectText.top = rect.top + i * step - 5;
		rectText.bottom = rectText.top + 5;

		indicate = Tolerance - (2 * Tolerance / (double)(ColorCnt - 1)) * i;
		str.Format("%0." + str_temp + "f", indicate);
		pDC->SetTextColor(RGB(220, 80, 250));
		pDC->SetBkColor(RGB(255, 255, 255));
		pDC->DrawText(str, rectText, DT_NOCLIP);

		pDC->MoveTo(rect.left, rectText.top + 6);
		pDC->LineTo(rect.left - 10, rectText.top + 6);
	}

	rectText.left = 1670;
	rectText.right = 1700;
	rectText.top = 730;
	rectText.bottom = 735;
	pDC->SetTextColor(RGB(0, 0, 0));
	pDC->DrawText("3D偏差", rectText, DT_NOCLIP);

	rectText.left = 1670;
	rectText.right = 1700;
	rectText.top = 750;
	rectText.bottom = 755;
	pDC->SetTextColor(RGB(0, 0, 0));
	pDC->DrawText("Min:", rectText, DT_NOCLIP);

	rectText.left = 1700;
	rectText.right = 1780;
	rectText.top = 750;
	rectText.bottom = 755;
	str.Format("%0." + str_temp + "f", screenPara.minDeviation);
	pDC->SetTextColor(RGB(0, 0, 0));
	pDC->SetBkColor(RGB(255, 255, 255));
	pDC->DrawText(str, rectText, DT_NOCLIP);

	rectText.left = 1770;
	rectText.right = 1800;
	rectText.top = 750;
	rectText.bottom = 755;
	pDC->SetTextColor(RGB(0, 0, 0));
	pDC->DrawText("Max:", rectText, DT_NOCLIP);

	rectText.left = 1800;
	rectText.right = 1880;
	rectText.top = 750;
	rectText.bottom = 755;
	str.Format("%0." + str_temp + "f", screenPara.maxDeviation);
	pDC->SetTextColor(RGB(0, 0, 0));
	pDC->SetBkColor(RGB(255, 255, 255));
	pDC->DrawText(str, rectText, DT_NOCLIP);

	rectText.left = 1670;
	rectText.right = 1715;
	rectText.top = 770;
	rectText.bottom = 775;
	pDC->SetTextColor(RGB(0, 0, 0));
	pDC->DrawText("轮廓度:", rectText, DT_NOCLIP);

	rectText.left = 1715;
	rectText.right = 1795;
	rectText.top = 770;
	rectText.bottom = 775;
	str.Format("%0." + str_temp + "f", screenPara.profile);
	pDC->SetTextColor(RGB(0, 0, 0));
	pDC->SetBkColor(RGB(255, 255, 255));
	pDC->DrawText(str, rectText, DT_NOCLIP);

}

/*******************************************/
//画截面
/*******************************************/
void DrawInterface::DrawSection(CStl3DLasetDoc* pDoc,COpenGLDC* pDC)
{
	/*CStl3DLasetDoc* pDoc = GetDocument();
	ASSERT(pDoc);*/
	int num;
	num = pDoc->pSTLModel->m_CrossoverPoint.GetSize();
	if (CroPnt1 != NULL)
	{
		delete[]CroPnt1;
	}
	CroPnt1 = new CROSSPNT[num];

	for (int k = 0; k < num; k++)
	{
		CPoint3D   pot1;
		CPoint3D   pot2;
		pot1 = pDoc->pSTLModel->m_CrossoverPoint[k]->pot1;//取出a1、a2两个交点
		pot2 = pDoc->pSTLModel->m_CrossoverPoint[k]->pot2;


		CroPnt1[k].pot1 = pot1;
		CroPnt1[k].pot2 = pot2;
		pot1.x = pot1.x + 850;
		pot2.x = pot2.x + 850;

		COLORREF old_clr;
		pDC->GetColor(old_clr);
		pDC->SetColor(RGB(255, 0, 0));//红色			
		pDC->DrawLine(pot1, pot2);//画线
		pDC->SetColor(old_clr);
	}

	ShareData::CrossoverPoint = CroPnt1;
	ShareData::PntCount = num;

	num = pDoc->pSTLModel->m_CrossoverPointScan.GetSize();
	if (CroPnt2 != NULL)
	{
		delete[]CroPnt2;
	}
	CroPnt2 = new CROSSPNT[num];
	for (int k = 0; k < num; k++)
	{
		CPoint3D   pot1;
		CPoint3D   pot2;
		pot1 = pDoc->pSTLModel->m_CrossoverPointScan[k]->pot1;//取出a1、a2两个交点
		pot2 = pDoc->pSTLModel->m_CrossoverPointScan[k]->pot2;
		CroPnt2[k].pot1 = pot1;
		CroPnt2[k].pot2 = pot2;
		pot1.x = pot1.x + 850;
		pot2.x = pot2.x + 850;

		COLORREF old_clr;
		pDC->GetColor(old_clr);
		pDC->SetColor(RGB(0, 255, 0));//红色			
		pDC->DrawLine(pot1, pot2);//画线
		pDC->SetColor(old_clr);
	}
	ShareData::CrossoverPointScan = CroPnt2;
	ShareData::PntCountScan = num;
	/*delete[]CroPnt1;
	delete[]CroPnt2;*/
}


//void DrawInterface::CutPlane(CStl3DLasetDoc* pDoc,COpenGLDC* pDC)
//{
//	/*CStl3DLasetDoc* pDoc = GetDocument();
//	ASSERT(pDoc);*/
//	bool ret;
//	if (m_stlTriReadBool)//判断已经读取了stl文件
//	{
//		if (m_clickCutFlag)//点击分层按钮
//		{
//
//			ret = pDoc->pSTLModel->GetSection(realTimeData);	//计算交点，并将点存储在交点列表中，为画分层线做准备
//
//		}
//		/*if(ret)*/
//		DrawSection(pDC);
//	}
//	else
//	{
//		AfxMessageBox("Stl文件尚未读入!");
//	}
//}