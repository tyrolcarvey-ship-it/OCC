#pragma once
//#include "Stl3DLasetView.h"
#include "ShareData.h"
class DrawInterface /*: public CStl3DLasetView*/
{
public:
	CROSSPNT* CroPnt1; 
	CROSSPNT* CroPnt2;
	void DrawSection(CStl3DLasetDoc* pDoc, COpenGLDC* pDC);
	void DrawReference(CClientDC* pDC, CRect rectCol, ScreenPara screenPara, double Tolerance, int ColorCnt, int DecimalCnt);
	//void DrawReference(CClientDC* pDC, CRect rectCol, PCLMSG* pclmsg);
	//void CutPlane(CStl3DLasetDoc* pDoc, COpenGLDC* pDC);
};

