#pragma once
#include "..\..\inc\GeomCalc\CadBase.h"
typedef struct
{
	CPoint3D   pot1;
	CPoint3D   pot2;
}CROSSPNT;
typedef struct ColorMsg
{
	int m_ColorNum;
	int m_DecimalCount;

}CColorMsg;

class ShareData
{
public:
	ShareData();
	~ShareData();
	static double rotateX;
	static double rotateY;
	static double rotateZ;

	static bool ZScaleSetOK;
	static float ZScale;
	static int XYZsectionId;

	static int PntCount;
	static int PntCountScan;
	static CROSSPNT* CrossoverPoint;
	static CROSSPNT* CrossoverPointScan;

	static CColorMsg* m_color_msg;
	static double tolerance;
};

