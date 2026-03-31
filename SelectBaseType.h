#ifndef SELECT_BASE
#define SELECT_BASE

//特征选取
enum class FeatureBaseType {
	FACE, EDGE, VERTEX, NONE
};

//所选特征的类型细分
enum class FeatureType {
	PLANE,CONE,CYLINDER, CURVED_SURFACE,LINE, CIRCLE,ARC,ELLIPSE, CURVE,VERTEX, NONE
};

//构造特征类型
enum class ElementBuildType {
	PLANE, LINE, POINT, NONE
};


class ActiveSelectParameter 
{
private:
	FeatureBaseType m_ActiveBaseSelect;
	FeatureType m_ActiveFeature; ElementBuildType m_ActiveElementType;
public:
	ActiveSelectParameter():m_ActiveBaseSelect(FeatureBaseType::NONE),
		m_ActiveFeature(FeatureType::NONE), m_ActiveElementType(ElementBuildType::NONE){}
	~ActiveSelectParameter(){}
	FeatureBaseType GetActiveBaseSelect();
	FeatureType GetActiveFeatureType();
	ElementBuildType GetActiveElementType();

	void SetActiveBaseSelect(FeatureBaseType type);
	void SetActiveFeatureType(FeatureType type);
	void SetActiveElementType(ElementBuildType type);
	
};
#endif // !SELECT_BASE