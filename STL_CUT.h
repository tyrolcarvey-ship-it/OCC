#include<algorithm>
#pragma once
enum class STLCutType {
	None = -1, LassoFlag, SquareFlag, PolyFlag, CircleFlag, AnnularFlag
};
typedef struct lassobox {
	int x, ymin, ymax;
};
typedef struct box2d {
	double left, right, up, down;
};
class STL_Cut {
public:
	STL_Cut() {}
	void SetActiveFlag(STLCutType type);
	STLCutType GetActiveFlag();
	void squarecut(CPoint start, CPoint end, COpenGLDC* m_pDC);
	void lassocut(COpenGLDC* m_pDC);
	void Polygoncut(COpenGLDC* m_pDC);
	void CircleCut(CPoint p1, CPoint p2, COpenGLDC* m_pDC);
	void AnnularCut(COpenGLDC* m_pDC);
	box2d box(vector<CPoint> verts);
	vector<lassobox> searchpointY();
	bool innerpoint(CPoint point);
	BOOL IsFrontFace(glm::vec3 lightdir, int index);
	vector<glm::vec2> Polygon(vector<CPoint> point);
	static float Distance_2d(CPoint p1, CPoint p2)
	{
		return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
	}

private:
	//bool m_lassoflag = false;//套索选择
	//bool m_squareflag = false;//矩形选择
	//bool m_Polygonflag = false;//多边形选择
	//bool m_Annularflag = false;//环形选择
	//bool m_Circleflag = false;//圆形选择

	STLCutType m_ActiveCutType;
public:
	vector<int> cut_index;//剪切三角面片索引
	//vector<CPoint3D> cuttriangle;//剪切三角面片各点实际位置
	vector <CPoint> cutpoint; bool m_reverse = false;
	vector<glm::vec3> verts; vector<CVector3D> normal;
};