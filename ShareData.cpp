//#include "pch.h"
#include "stdafx.h"
#include "ShareData.h"
//可用于各个类共享静态数据
ShareData::ShareData()
{
}
ShareData::~ShareData()
{
}
double ShareData::rotateX = 0.0;
double ShareData::rotateY = 0.0;
double ShareData::rotateZ = 0.0;
bool ShareData::ZScaleSetOK = false;
float ShareData::ZScale = 1.0;
int ShareData::XYZsectionId = 0;
int ShareData::PntCount = 0;
int ShareData::PntCountScan = 0;
CROSSPNT* ShareData::CrossoverPoint = NULL;
CROSSPNT* ShareData::CrossoverPointScan = NULL;
CColorMsg* ShareData::m_color_msg = new CColorMsg;
double ShareData::tolerance = 0.2;