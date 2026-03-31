//#include "pch.h"
#include "stdafx.h"
#include "Attribute.h"

IMPLEMENT_DYNCREATE(Attribute, CView)
//已弃用，显示测量的数值，已改为在模型上显示
void Attribute::OnDraw(CDC* pDC)
{
	// TODO: 在此添加专用代码和/或调用基类
	if(((CMainFrame*)AfxGetMainWnd())->GetActiveView()==ActiveView::StlView)
	{
		CStl3DLasetView* pview = ((CMainFrame*)AfxGetMainWnd())->m_MainView;
		int row = 2;
		vector<glm::vec3> line = pview->ActiveSelect.line;
		if (pview->ActiveSelect.m_distance)
		{
			for (int k = 0; k < line.size() / 2; k++)
			{
				glm::vec3 p1, p2; p1 = line[k * 2 + 1]; p2 = line[k * 2];
				float d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y) + (p1.z - p2.z) * (p1.z - p2.z));
				CString str1; str1.Format(_T("%f"), d);
				//char* dis = str.GetBuffer();
				CString str2; str2.Format(_T("Line%d的直线距离:"), pview->ActiveSelect.linelist[k].index);
				CString strr = str2 + str1;
				pDC->TextOutA(2, row, strr, strr.GetLength());
				row += 20;
			}
		}
		if (pview->ActiveSelect.m_angle)//m_angle置false时？
		{
			double theta = pview->ActiveSelect.planeOrline();
			CString str; str.Format(_T("%f"), theta);
			CString strr = _T("二者测量角度:") + str;
			pDC->TextOutA(2, row, strr, strr.GetLength());
			//row += 2;
		}
	}
}
