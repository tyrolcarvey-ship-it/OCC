#pragma once
#include <Eigen/Dense>
#include <Eigen/Core>

//enum class SelectState {
//	Null, None = 1, plane, line, singlepoint
//};
class SelectType {
private:
	bool m_plane = false; bool m_line = false; bool m_point = false;
public:
	vector<glm::vec3> plane; vector<glm::vec4> planesum; vector<glm::vec3> line; bool m_distance = false; bool m_angle = false;
	vector<ShowList> planelist;	vector<ShowList> linelist; int planenum; int linenum; 
	vector<glm::vec3> verts; vector<glm::vec3> worldpoints;
public:
	SelectType() :planenum(0), linenum(0) {}
	SelectState GetSelectFuc();
	void SwitchSelectFuc(SelectState type);
	void FitSinglePlane(vector<glm::vec3> worldpoints, CBox3D box);
	void InputPoint(glm::vec3 point, CBox3D box);
	vector<glm::vec3> GetShowPlane();
	vector<glm::vec3> GetShowLine();
	glm::vec3 SearchNormal(glm::vec3 point);
	float planeOrline();
	vector<glm::vec3> Getmaxplane(glm::vec4 normal, CBox3D box);
	static CPoint3D vec2point(glm::vec3 point)
	{
		return CPoint3D(point.x, point.y, point.z);
	}
	static vector<glm::vec3> Getmaxfeatrue(glm::vec4 plane, CBox3D box)
	{
		vector<glm::vec3> points;
		glm::vec3 norm = glm::vec3(plane);
		glm::vec3 p1, p2, p3, p4;//最大特征面的四个角点
		//不同方向的截面显示选的极值点不同
		double gamma = angle(norm, glm::vec3(1.0f, 0.0, 0.0)); double theta = angle(norm, glm::vec3(0.0f, 0.0f, 1.0f));
		double beta = angle(norm, glm::vec3(0.0f, 1.0f, 0.0f));
		if (gamma > PI / 2)
			gamma = PI - gamma;
		if (theta > PI / 2)
			theta = PI - theta;
		if (beta > PI / 2)
			beta = PI - beta;
		if (gamma < theta && gamma < beta)//x
		{
			p1.y = box.y0; p1.z = box.z0;
			p1.x = -((double)plane.y * p1.y + plane.z * p1.z + plane.w) / plane.x;
			p2.y = box.y0; p2.z = box.z1;
			p2.x = -((double)plane.y * p2.y + plane.z * p2.z + plane.w) / plane.x;
			p3.y = box.y1; p3.z = box.z0;
			p3.x = -((double)plane.y * p3.y + plane.z * p3.z + plane.w) / plane.x;
			p4.y = box.y1; p4.z = box.z1;
			p4.x = -((double)plane.y * p4.y + plane.z * p4.z + plane.w) / plane.x;
		}
		else if (theta < gamma && theta < beta)//z
		{
			p1.y = box.y0; p1.x = box.x0;
			p1.z = -((double)plane.y * p1.y + plane.x * p1.x + plane.w) / plane.z;
			p2.y = box.y0; p2.x = box.x1;
			p2.z = -((double)plane.y * p2.y + plane.x * p2.x + plane.w) / plane.z;
			p3.y = box.y1; p3.x = box.x0;
			p3.z = -((double)plane.y * p3.y + plane.x * p3.x + plane.w) / plane.z;
			p4.y = box.y1; p4.x = box.x1;
			p4.z = -((double)plane.y * p4.y + plane.x * p4.x + plane.w) / plane.z;
		}
		else//y
		{
			p1.z = box.z0; p1.x = box.x0;
			p1.y = -((double)plane.z * p1.z + plane.x * p1.x + plane.w) / plane.y;
			p2.z = box.z0; p2.x = box.x1;
			p2.y = -((double)plane.z * p2.z + plane.x * p2.x + plane.w) / plane.y;
			p3.z = box.z1; p3.x = box.x0;
			p3.y = -((double)plane.z * p3.z + plane.x * p3.x + plane.w) / plane.y;
			p4.z = box.z1; p4.x = box.x1;
			p4.y = -((double)plane.z * p4.z + plane.x * p4.x + plane.w) / plane.y;
		}
		points.push_back(p1); points.push_back(p2); points.push_back(p4); points.push_back(p3);
		return points;
	}

	//两交叉向量决定一个平面
	//static glm::vec3 planefit(glm::vec3 k1, glm::vec3 k2)
	//{
	//	// TODO: 在此处添加实现代码.
	//	glm::vec3 plane;//三点成面的参数存储
	//	glm::normalize(k1);
	//	glm::normalize(k2);
	//	float k1k2 = k1.x * k2.x + k1.y * k2.y + k1.z * k2.z;
	//	float alpha = std::acos(k1k2);
	//	if (alpha == 1 || alpha == -1)//共线
	//	{
	//		//err = 1; 
	//		plane = glm::vec3(0.0, 0.0, 0.0);
	//	}
	//	else
	//	{
	//		glm::vec3 normal = glm::normalize(glm::vec3((k1.y * k2.z - k1.z * k2.y), (k1.z * k2.x - k1.x * k2.z), (k1.x * k2.y - k1.y * k2.x)));
	//		float x = normal.x; float y = normal.y; float z = normal.z;
	//		plane = glm::vec3(x, y, z);
	//	}
	//	return plane;
	//}

	static double angle(glm::vec3 n1, glm::vec3 n2)
	{
		// TODO: 在此处添加实现代码.
		n1 = glm::normalize(n1);
		n2 = glm::normalize(n2);
		float n1n2 = n1.x * n2.x + n1.y * n2.y + n1.z * n2.z;
		double theta = std::acos(n1n2);
		return theta;
	}

	static float distance(glm::vec4 plane, glm::vec3 point)
	{
		// TODO: 在此处添加实现代码.
		float a = plane.x; float b = plane.y; float c = plane.z; float d = plane.w;
		return fabs(a * point.x + b * point.y + c * point.z + d) / sqrt(a * a + b * b + c * c);
	}

	static Eigen::VectorXd Least_Squares(vector<glm::vec3> pnum)
	{
		// TODO: 在此处添加实现代码.
		Eigen::MatrixXd A(pnum.size(), 3);
		Eigen::VectorXd b(pnum.size());
		for (int i = 0; i < pnum.size(); i++)
		{
			A(i, 0) = pnum[i].x;
			A(i, 1) = pnum[i].y;
			A(i, 2) = 1;
			b(i) = pnum[i].z;
		}
		Eigen::MatrixXd AT = A.transpose();
		Eigen::Vector3d x = (AT * A).inverse() * AT * b;
		//Eigen::Vector3d x = b.transpose() * A.inverse();
		return x;
	}

	static glm::mat4 manualtrans(glm::vec3 lasttype, glm::vec3 axis, glm::vec3 rotateplane)
	{
		// TODO: 在此处添加实现代码.
		glm::mat4 newtrans;
		glm::vec3 normal;//矫正面的法向量
		//保证前一次矫正情况不变的情况下进行下一次矫正
		if ((lasttype != glm::vec3(0.0, 0.0, 0.0)) && ((lasttype.x != axis.x) || (lasttype.y != axis.y)))
		{
			if (lasttype.x == 1.0f)
				normal = glm::vec3(0.0f, rotateplane.y, rotateplane.z);
			else if (lasttype.z == 1.0f)
				normal = glm::vec3(rotateplane.x, rotateplane.y, 0.0f);
			else if (lasttype.y == 1.0f)
				normal = glm::vec3(rotateplane.x, 0.0f, rotateplane.z);
		}
		else
			normal = rotateplane;
		//叉乘找旋转轴
		newtrans = rotate(normal, axis);
		//lasttype = axis;//最近一次矫正方向更新
		return newtrans;
	}

	static glm::mat4 rotate(glm::vec3 lastaxis, glm::vec3 nextaxis)
	{
		lastaxis = glm::normalize(lastaxis);
		nextaxis = glm::normalize(nextaxis);
		glm::mat4 rmatrix = glm::mat4(1.0f);
		if (lastaxis != nextaxis)
		{
			//旋转轴
			glm::vec3 rotateaxis = glm::normalize(glm::cross(lastaxis, nextaxis));//glm::normalize(glm::vec3((last_firstaxis.y * next_firstaxis.z - last_firstaxis.z * next_firstaxis.y), (last_firstaxis.z * next_firstaxis.x - last_firstaxis.x * next_firstaxis.z), (last_firstaxis.x * next_firstaxis.y - last_firstaxis.y * next_firstaxis.x)));
			//旋转角度
			float v1v2 = glm::dot(lastaxis, nextaxis);//last_firstaxis.x * next_firstaxis.x + last_firstaxis.y * next_firstaxis.y + last_firstaxis.z * next_firstaxis.z;
			float theta = std::acos(v1v2);
			rmatrix = glm::rotate(glm::mat4(1.0f), theta, rotateaxis);
		}
		return rmatrix;
	}

	static glm::mat4 rotate(glm::vec3 last_firstaxis, glm::vec3 next_firstaxis,glm::vec3 last_secondaxis, glm::vec3 next_secondaxis)
	{
		// TODO: 在此处添加实现代码.
		next_firstaxis = glm::normalize( next_firstaxis);
		last_firstaxis = glm::normalize(last_firstaxis);
		next_secondaxis = glm::normalize(next_secondaxis);
		last_secondaxis = glm::normalize(last_secondaxis);
		glm::mat4 rmatrix = glm::mat4(1.0f);
		if (next_firstaxis != last_firstaxis)
		{
			//旋转轴
			glm::vec3 rotateaxis = glm::normalize(glm::cross(last_firstaxis, next_firstaxis));//glm::normalize(glm::vec3((last_firstaxis.y * next_firstaxis.z - last_firstaxis.z * next_firstaxis.y), (last_firstaxis.z * next_firstaxis.x - last_firstaxis.x * next_firstaxis.z), (last_firstaxis.x * next_firstaxis.y - last_firstaxis.y * next_firstaxis.x)));
			//旋转角度
			float v1v2 = glm::dot(last_firstaxis, next_firstaxis);//last_firstaxis.x * next_firstaxis.x + last_firstaxis.y * next_firstaxis.y + last_firstaxis.z * next_firstaxis.z;
			float theta = std::acos(v1v2);
			rmatrix = glm::rotate(glm::mat4(1.0f), theta, rotateaxis);
		}
		glm::vec3 newaxis = rmatrix * glm::vec4(last_secondaxis, 1.0f);
		newaxis = glm::normalize(newaxis);
		if (newaxis != next_secondaxis)
		{
			glm::vec3 rotateaxis = glm::normalize(glm::cross(newaxis, next_secondaxis));//glm::normalize(glm::vec3((last_firstaxis.y * next_firstaxis.z - last_firstaxis.z * next_firstaxis.y), (last_firstaxis.z * next_firstaxis.x - last_firstaxis.x * next_firstaxis.z), (last_firstaxis.x * next_firstaxis.y - last_firstaxis.y * next_firstaxis.x)));
			//旋转角度
			float v1v2 = glm::dot(newaxis, next_secondaxis);// last_firstaxis.x* next_firstaxis.x + last_firstaxis.y * next_firstaxis.y + last_firstaxis.z * next_firstaxis.z;
			float theta = std::acos(v1v2);
			rmatrix = glm::rotate(glm::mat4(1.0f), theta, rotateaxis) * rmatrix;
		}
		return rmatrix;
	}

};
