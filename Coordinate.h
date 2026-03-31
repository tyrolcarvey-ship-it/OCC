#pragma once
#include "Selecttype.h"
class Coordinate
{
public:
	Coordinate() :active(-1), Xray(glm::vec3(1.0f, 0.0, 0.0)), Yray(glm::vec3(0.0, 1.0f, 0.0)), Zray(glm::vec3(0.0, 0.0, 1.0f)) {}

	void SetActive(int axis);
	int GetActive();
	int GetAction(int axis);
	void SetAction(int axis);
	glm::vec3 GetAxis(int axis);
	void SetAxis(int axis, glm::vec3 vec);	

	//点在面上的投影点
	glm::vec3 PointProjection(glm::vec3 point, glm::vec3 planepoint, glm::vec3 plane);
	//向量在面上的投影
	glm::vec3 LineProjection(glm::vec3 line, glm::vec3 plane);
	//当仅确定一条轴向时
	void BuildOneDirection(const glm::vec3 arr, int active);
	glm::mat4 SaveCoord();
	void IndexPop(int indexnum);
	void ClearAllData();

	static glm::vec4 GetNormal(vector<glm::vec3> points)
	{
		glm::vec3 norm;
		norm = glm::cross(points[2] - points[0], points[1] - points[0]);
		double w = -norm.x * points[0].x - norm.y * points[0].y - norm.z * points[0].z;
		return glm::vec4(norm, w);
	}

public:
	vector<int>index;//功能定向优先级
	glm::vec3 Xray; glm::vec3 Yray; glm::vec3 Zray;
	bool Xaction = false; bool Yaction = false; bool Zaction = false; bool CenterAction = false;
	glm::vec3 centerpos;
	vector<glm::vec3>Centerpoint;
	vector<glm::vec3> Firstline; vector<glm::vec3> Secondline; vector<glm::vec3> Thirdline;
	vector<glm::vec3> Firstplane; vector<glm::vec3> Secondplane; vector<glm::vec3> Thirdplane;

private:
	int active;//当前选中的轴
};

class Coordinate_3plane :public Coordinate{
public:
	void FitPlane(vector<glm::vec3> points) ;
	void UpdateNewCoord() ;
	void InputPoint(glm::vec3 point) ;
};

class Coordinate_321 :public Coordinate {
public:
	void FitPlane(vector<glm::vec3> points) ;
	void FitPoint(glm::vec3 pos) ;
	void FitAxis(vector<glm::vec3> points) ;
	void UpdateNewCoord() ;
	void InputPoint(glm::vec3 point) ;
};

class Coordinate_xyz :public Coordinate {
public:
	void FitPoint(glm::vec3 pos) ;
	void FitAxis(vector<glm::vec3> points) ;
	void UpdateNewCoord() ;
	void InputPoint(glm::vec3 point) ;
};
