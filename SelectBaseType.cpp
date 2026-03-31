//#include "pch.h"
#include "stdafx.h"
#include"SelectBaseType.h"

//当前特征选取类型
FeatureBaseType ActiveSelectParameter::GetActiveBaseSelect()
{
    return m_ActiveBaseSelect;
}
//当前特征的具体细分类型
FeatureType ActiveSelectParameter::GetActiveFeatureType()
{
    return m_ActiveFeature;
}
//构造特征类型
ElementBuildType ActiveSelectParameter::GetActiveElementType()
{
    return m_ActiveElementType;
}

void ActiveSelectParameter::SetActiveBaseSelect(FeatureBaseType type)
{
    m_ActiveBaseSelect = type;
}

void ActiveSelectParameter::SetActiveFeatureType(FeatureType type)
{
    m_ActiveFeature = type;
}

void ActiveSelectParameter::SetActiveElementType(ElementBuildType type)
{
    m_ActiveElementType = type;
}


