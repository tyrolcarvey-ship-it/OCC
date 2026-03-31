//#include "pch.h"
#include "stdafx.h"
#include "Coordinate.h"

void Coordinate::SetActive(int axis)
{
	active = axis;
}

int Coordinate::GetActive()
{
	return active;
}

int Coordinate::GetAction(int axis)
{
	switch (axis)
	{
	case 0:
		return Xaction;
	case 1:
		return Yaction;
	case 2:
		return Zaction;
	}
}

void Coordinate::SetAction(int axis)
{
	switch (axis)
	{
	case 0:
		Xaction = 1;
		break;
	case 1:
		Yaction = 1;
		break;
	case 2:
		Zaction = 1;
		break;
	case 3:
		CenterAction = 1;
		break;
	}
}

glm::vec3 Coordinate::GetAxis(int axis)
{
	switch (axis)
	{
	case 0:
		return Xray;
	case 1:
		return Yray;
	case 2:
		return Zray;
	default:
		return glm::vec3(0.0, 0.0, 0.0);
	}
}

void Coordinate::SetAxis(int axis, glm::vec3 vec)
{
	switch (axis)
	{
	case 0:
		Xray = vec;
		break;
	case 1:
		Yray = vec;
		break;
	case 2:
		Zray = vec;
		break;
	}
}

//点在面上的投影点
glm::vec3 Coordinate::PointProjection(glm::vec3 point, glm::vec3 planepoint, glm::vec3 plane)
{
	glm::vec3 result;
	float k = (float)(glm::dot(plane, planepoint) - glm::dot(plane, point)) / sqrt(pow(plane.x, 2) + pow(plane.y, 2) + pow(plane.z, 2));
	result.x = point.x + k * plane.x; result.y = point.y + k * plane.y; result.z = point.z + k * plane.z;
	return result;
}

//向量在面上的投影
glm::vec3 Coordinate::LineProjection(glm::vec3 line, glm::vec3 plane)
{
	float v1v2 = glm::dot(line, plane);
	return line - v1v2 * plane;
}

//当仅确定一条轴向时
void  Coordinate::BuildOneDirection(const glm::vec3 arr, int active)
{
	glm::mat4 transform = glm::mat4(1.0f);
	transform = SelectType::rotate(GetAxis(active), arr);
	SetAxis(active, arr);
	SetAxis((active + 1) % 3, glm::normalize(glm::vec3(transform * glm::vec4(GetAxis((active + 1) % 3), 1.0f))));
	SetAxis((active + 2) % 3, glm::cross(GetAxis(active), GetAxis((active + 1) % 3)));
}

void Coordinate::IndexPop(int indexnum)
{
	auto pos = find(index.begin(), index.end(), indexnum);
	if (pos != index.end())
	{
		index.erase(pos);
	}
}

glm::mat4 Coordinate::SaveCoord()
{
	glm::mat4 Translate = glm::translate(glm::mat4(1.0f), -centerpos);//平移
	glm::mat4 trans = SelectType::rotate(Xray, glm::vec3(1.0f, 0.0, 0.0),Yray, glm::vec3(0.0f, 1.0f, 0.0));//旋转
	return trans * Translate;
	//glm::mat4 RotateX = SelectType::rotate(Xray,glm::vec3(1.0f, 0.0, 0.0));//旋转
	//glm::mat4 RotateY = SelectType::rotate(Yray, glm::vec3(0.0f, 1.0f, 0.0));//旋转
	//glm::mat4 RotateZ = SelectType::rotate(Zray, glm::vec3(0.0f, 0.0, 1.0f));//旋转
	//if (glm::vec3(RotateX * glm::vec4(Yray, 1.0f)) == glm::vec3(0.0f, 1.0f, 0.0))
	//	return RotateX * Translate;
	//else
	//{
	//	Yray = RotateX * glm::vec4(Yray, 1.0f);
	//	glm::mat4 RotateY = SelectType::rotate(Yray, glm::vec3(0.0f, 1.0f, 0.0));//旋转
	//	return RotateY * RotateX * Translate;
	//}
}

void Coordinate::ClearAllData()
{
	index.clear();
	Xray = glm::vec3(1.0f, 0.0, 0.0); Yray = glm::vec3(0.0, 1.0f, 0.0); Zray = glm::vec3(0.0, 0.0, 1.0f);
	centerpos = glm::vec3(0.0f, 0.0, 0.0);
	Xaction = false; Yaction = false; Zaction = false; CenterAction = false;
	Centerpoint.clear();
	Firstline.clear(); Secondline.clear(); Thirdline.clear();
	Firstplane.clear(); Secondplane.clear(); Thirdplane.clear();
}

void Coordinate_3plane::FitPlane(vector<glm::vec3> points)
{
	if (points.size() >= 3)
	{
		//获取选点成面
        int active = GetActive();
 		Eigen::VectorXd fit(3);
		fit = SelectType::Least_Squares(points);
		glm::vec3 arr = glm::normalize(glm::vec3(fit(0), fit(1), -1.0f));
		//选点中心
		glm::vec3 pos = points[0]; int size = points.size();
		for (int j = 1; j < size; j++)
		{
			pos = pos + points[j];
		}
		centerpos = pos * glm::vec3((double)1 / size, (double)1 / size, (double)1 / size);
		auto indexpos = find(index.begin(), index.end(), active);
		int i;//active所在index索引
		if (indexpos == index.end())
		{
			SetAction(active);
			index.push_back(active);
			i = index.size() - 1;
		}
		else
			i = indexpos - index.begin();//active所在索引位置
		for (i; i < index.size(); i++)
		{
			switch (i)
			{
			case 0:
				BuildOneDirection(arr, index[i]);
				break;
			case 1:
				//选定的第二个轴是手选向量在第一个轴定面上的投影
				SetAxis(index[1], LineProjection(arr, GetAxis(index[0])));
				//选定两轴后可推出第三轴方向
				SetAxis(3 - index[0] - index[1], glm::cross(GetAxis((4 - index[0] - index[1]) % 3), GetAxis((5 - index[0] - index[1]) % 3)));
				break;
			case 2:
				glm::vec4 plane1 = GetNormal(Firstplane); glm::vec4 plane2 = GetNormal(Secondplane); //glm::vec4 plane3 = GetNormal(coord_3plane.Thirdplane);
				glm::vec3 plane3 = GetAxis(2); float w = -plane3.x * points[0].x - plane3.y * points[0].y - plane3.z * points[0].z;
				Eigen::Matrix3f matrix;
				matrix << plane1.x, plane2.x, plane3.x, plane1.y, plane2.y, plane3.y, plane1.z, plane2.z, plane3.z;
				Eigen::Vector3f c = { -plane1.w,-plane2.w, -w };
				Eigen::Matrix3f matrix1 = matrix.inverse();
				Eigen::Vector3f p = c.transpose() * matrix.inverse();
				//Eigen::Vector3f p= matrix.fullPivHouseholderQr().solve(c);
				centerpos = glm::vec3(p(0), p(1), p(2));
				break;
			}
		}
	}
}

void Coordinate_3plane::UpdateNewCoord()
{
	//int active = activemethod.GetActive();
	Eigen::VectorXd fit(3);
	int size = index.size();
	SetAxis(0, glm::vec3(1.0f, 0.0, 0.0));
	SetAxis(1, glm::vec3(0.0, 1.0f, 0.0));
	SetAxis(2, glm::vec3(0.0, 0.0, 1.0f));
	if (size)
	{
		glm::vec3 arr;
		for (int k = 0; k < index.size(); k++)
		{
			switch (index[k])
			{
			case 0:
				fit = SelectType::Least_Squares(Firstplane);
				break;
			case 1:
				fit = SelectType::Least_Squares(Secondplane);
				break;
			case 2:
				fit = SelectType::Least_Squares(Thirdplane);
				break;
			default:
				break;
			}
			arr = glm::normalize(glm::vec3(fit(0), fit(1), -1.0f));
			switch (k)
			{
			case 0:
				BuildOneDirection(arr, index[0]);
				break;
			case 1:
				//选定的第二个轴是手选向量在第一个轴定面上的投影
				SetAxis(index[1], LineProjection(arr, GetAxis(index[0])));
				//选定两轴后可推出第三轴方向
				SetAxis(3 - index[0] - index[1], glm::cross(GetAxis((4 - index[0] - index[1]) % 3), GetAxis((5 - index[0] - index[1]) % 3)));
				break;
			default:
				break;
			}
		}
	}
}


void Coordinate_321::FitPlane(vector<glm::vec3> points)
{
	if (points.size() >= 3)
	{
		//获取选点成面
		int active = GetActive();
		Eigen::VectorXd fit(3);
		fit = SelectType::Least_Squares(points);
		glm::vec3 arr = glm::normalize(glm::vec3(fit(0), fit(1), -1.0f));
		//选点中心
		glm::vec3 pos = points[0]; int size = points.size();
		for (int j = 1; j < size; j++)
		{
			pos = pos + points[j];
		}
		centerpos = pos * glm::vec3((double)1 / size, (double)1 / size, (double)1 / size);
		BuildOneDirection(arr, active);
		switch (index.size())
		{
		case 0:
			SetAction(active);
			index.push_back(active); break;
		case 2:
			FitAxis(Firstline); break;
		case 3:
			FitAxis(Firstline);
			glm::vec3 p1 = PointProjection(pos, centerpos, Zray);
			centerpos = PointProjection(p1,centerpos,Yray); break;
		default:
			break;
		}
	}
}

void Coordinate_321::FitAxis(vector<glm::vec3> line)
{
	if (line.size() >= 2)
	{
		glm::vec3 arr = glm::normalize(line[1] - line[0]);
		SetAxis(0, LineProjection(arr, Zray));//321中第二步确定x轴
		if(!CenterAction)
			centerpos = PointProjection(line[0],centerpos, Zray);
		SetAxis(1, glm::cross(Zray, Xray));//zx推y轴方向
		if (!GetAction(0))
		{
			SetAction(0);
			index.push_back(0);
		}
	}
}

void Coordinate_321::FitPoint(glm::vec3 pos)//只存在于xyz和321两种情况下
{
	glm::vec3 center = centerpos;
	glm::vec3 p1 = PointProjection(pos, center,Zray);
	centerpos = PointProjection(p1, center, Yray);
	if (!CenterAction)
	{
		SetAction(3); index.push_back(3);
	}
	else
		centerpos = (center + centerpos) * glm::vec3(0.5, 0.5, 0.5);
}

void Coordinate_xyz::FitAxis(vector<glm::vec3> line)
{
	if (line.size() >= 2)
	{
		glm::vec3 arr = glm::normalize(line[1] - line[0]);
		int active = GetActive();
		glm::vec3 line_center = (line[0] + line[1]) * glm::vec3(0.5f, 0.5f, 0.5f);//每次坐标系原点按所选向量中点坐标进行调整
		auto indexpos = find(index.begin(), index.end(), active);
		int i;//active所在index索引
		if (indexpos == index.end())
		{
			SetAction(active);
			index.push_back(active);
			i = index.size() - 1;
		}
		else
			i = indexpos - index.begin();//找到active所在索引位置
		for (i; i < index.size(); i++)
		{
			switch (i)
			{
			case 0://正在处理选定第一轴,且未选定位置
				//这里要更新其他两轴，初步打算利用trans做旋转更新
				BuildOneDirection(arr, index[i]);
				centerpos = line_center;
				break;
			case 1:
				if (index[0] == 3)//已选定位置点
					BuildOneDirection(arr, index[i]);
				else
				{
					//选定的第二个轴是手选向量在第一个轴定面上的投影
					SetAxis(index[i], LineProjection(arr, GetAxis(index[0])));
					//选定两轴后可推出第三轴方向
					SetAxis(3 - index[0] - index[i], glm::cross(GetAxis((4 - index[0] - index[i]) % 3), GetAxis((5 - index[0] - index[i]) % 3)));
					glm::vec3 center = centerpos;
					//中点在现定坐标系中第一个确定轴方向上的投影，将该投影作为新坐标系原点
					glm::vec3 p1 = PointProjection(line_center, center,GetAxis(index[0]));
					centerpos = PointProjection(p1, center, GetAxis(index[i]));
				}
				break;
			case 2:
				int firstRay = (index[0] < 3) ? index[0] : index[1];//firstRay即确定的第一轴
				//选定的第二个轴是手选向量在第一个轴定面上的投影
				SetAxis(index[i], LineProjection(arr, GetAxis(firstRay)));
				//选定两轴后可推出第三轴方向
				SetAxis(3 - firstRay - index[i], glm::cross(GetAxis((4 - firstRay - index[i]) % 3), GetAxis((5 - firstRay - index[i]) % 3)));
				break;
			}
		}
	}
}

void Coordinate_xyz::FitPoint(glm::vec3 pos)//只存在于xyz和321两种情况下
{
	glm::vec3 center = centerpos;
	if (Xaction +Yaction + Zaction == 0)//能选点的只允许手动选轴0-1
		centerpos = pos;
	else
	{
		//int active = coord_xyz.GetActive();
		int active = index[0];//已选定的轴
		glm::vec3 p1 = PointProjection(pos, center, GetAxis((active + 1) % 3));
		centerpos = PointProjection(p1, center,GetAxis((active + 2) % 3));//选中的该点在已选定轴方向上的分量
	}
	if (!CenterAction)
	{
		SetAction(3); index.push_back(3);
	}
	else
		centerpos = (center + centerpos) * glm::vec3(0.5, 0.5, 0.5);
}


void Coordinate_321::UpdateNewCoord()
{
	
}

void Coordinate_xyz::UpdateNewCoord()
{
	//int active = activemethod.GetActive();
	Eigen::VectorXd fit(3);
	int size = index.size();

	SetAxis(0, glm::vec3(1.0f, 0.0, 0.0));
	SetAxis(1, glm::vec3(0.0, 1.0f, 0.0));
	SetAxis(2, glm::vec3(0.0, 0.0, 1.0f));
	if (size)
	{
		glm::vec3 center;
		for (int k = 0; k < size; k++)
		{
			glm::vec3 arr;
			const auto centerpoints = Centerpoint; int pointsnum = centerpoints.size();
			switch (index[k])
			{
			case 0:
				arr = Firstline[1] - Firstline[0];
				break;
			case 1:
				arr = Secondline[1] - Secondline[0];
				break;
			case 2:
				arr = Thirdline[1] - Thirdline[0];
				break;
			case 3:
				centerpos = centerpoints[0];
				for (int i = 1; i < pointsnum; i++)
				{
					centerpos += centerpoints[i];
				}
				centerpos = centerpos * glm::vec3((double)1 / pointsnum, (double)1 / pointsnum, (double)1 / pointsnum);
				if (k == 1)
				{
					glm::vec3 p1 = PointProjection(centerpos, center, GetAxis((index[0] + 1) % 3));
					centerpos = PointProjection(p1, center,GetAxis((index[0] + 2) % 3));//选中的该点在已选定轴方向上的分量
				}
				break;
			default:
				break;
			}
			arr = glm::normalize(arr);
			if ((index[0] != 3 && k == 0) || (index[0] == 3 && k == 1))
				BuildOneDirection(arr, index[k]);
			else if (k == 1 && index[0] != 3 && index[1] != 3)
			{
				SetAxis(index[1], LineProjection(arr,GetAxis(index[0])));
				//选定两轴后可推出第三轴方向
				SetAxis(3 - index[0] - index[1], glm::cross(GetAxis((4 - index[0] - index[1]) % 3),GetAxis((5 - index[0] - index[1]) % 3)));
			}
			center = centerpos;
		}
	}
}

void Coordinate_3plane::InputPoint(glm::vec3 point)
{
	switch (GetActive())
	{
	case 0:
		Firstplane.push_back(point);
		FitPlane(Firstplane); break;
	case 1:
		Secondplane.push_back(point);
		FitPlane(Secondplane); break;
	case 2:
		Thirdplane.push_back(point);
		FitPlane(Thirdplane); break;
	}
}

void Coordinate_321::InputPoint(glm::vec3 point)
{
	switch (GetActive())
	{
	case 0:
		Firstline.push_back(point);
		FitAxis(Firstline); break;
	case 2:
		Thirdplane.push_back(point);
		FitPlane(Thirdplane); break;
	case 3:
		Centerpoint.push_back(point);
		FitPoint(point); break;
	}
}

void Coordinate_xyz::InputPoint(glm::vec3 point)
{
	switch (GetActive())
	{
	case 0:
		Firstline.push_back(point);
		FitAxis(Firstline); break;
	case 1:
		Secondline.push_back(point);
		FitAxis(Secondline); break;
	case 2:
		Thirdline.push_back(point);
		FitAxis(Thirdline); break;
	case 3:
		Centerpoint.push_back(point);
		FitPoint(point); break;
	}
}

