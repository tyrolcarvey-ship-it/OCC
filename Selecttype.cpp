//#include "pch.h"
#include "stdafx.h"
#include "Selecttype.h"

SelectState SelectType::GetSelectFuc()
{
	if (m_plane)
		return SelectState::plane;
	else if (m_line)
		return SelectState::line;
	else if (m_point)
		return SelectState::singlepoint;
	else
		return SelectState::None;
}

void SelectType::SwitchSelectFuc(SelectState type)
{
	switch (type) 
	{
	case SelectState::None:
		m_plane = false; m_line = false; m_point = false; m_distance = false; m_angle = false; worldpoints.clear();
		break;
	case SelectState::plane:
		m_plane = true; m_line = false; m_point = false;
		break;
	case SelectState::line:
		m_plane = false; m_line = true; m_point = false;
		break;
	case SelectState::singlepoint:
		m_plane = false; m_line = false; m_point = true;
		break;
	default:
		m_plane = false; m_line = false; m_point = false;  m_distance = false; m_angle = false; planesum.clear(); plane.clear(); line.clear(); worldpoints.clear(); planelist.clear(); linelist.clear(); planenum = 0; linenum = 0;
		break;
	}
}

void SelectType::FitSinglePlane(vector<glm::vec3> worldpoints, CBox3D box)
{
	glm::vec4 tempplane;
	Eigen::VectorXd fit(3);
	fit = Least_Squares(worldpoints);
	glm::vec3 arr = glm::normalize(glm::vec3(fit(0), fit(1), -1.0f));
	double w = -arr.x * worldpoints[0].x - arr.y * worldpoints[0].y - arr.z * worldpoints[0].z;
	tempplane = glm::vec4(arr, w);
	if (worldpoints.size() == 3)
	{
		planesum.emplace_back(std::move(tempplane));
		//planelist.push_back(ShowList(++planenum, true));
		const auto maxplane = Getmaxplane(tempplane, box);
		plane.reserve(plane.size() + maxplane.size());
		plane.insert(plane.end(), maxplane.begin(), maxplane.end());
		planelist.push_back(ShowList(++planenum, true, vec2point(maxplane[1])));
	}
	else
	{
		planesum.back() = tempplane;
		plane.erase(plane.end() - 4, plane.end());
		const auto maxplane = Getmaxplane(tempplane,box);
		plane.reserve(plane.size() + maxplane.size());
		plane.insert(plane.end(), maxplane.begin(), maxplane.end());
		planelist.back() = ShowList(planenum, true, vec2point(maxplane[1]));
	}
}


void SelectType::InputPoint(glm::vec3 point,CBox3D box)
{
	vector<glm::vec3> maxplane; glm::vec3 arr; double w;
	//CMainFrame* pFrame = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
	switch (GetSelectFuc())
	{
	case SelectState::plane:	
		worldpoints.push_back(point);
		if (worldpoints.size() >= 3)
			FitSinglePlane(worldpoints,box);
		break;
	case SelectState::line:
		line.push_back(point);
		if (line.size() % 2 == 0)
		{
			linelist.push_back(ShowList(++linenum, true, vec2point(line.back())));
		}
		break;
	case SelectState::singlepoint:
		arr = planesum.back();
		w = -arr.x * point.x - arr.y * point.y - arr.z * point.z;
		planesum.back().w = w;
		maxplane = Getmaxplane(planesum.back(),box);
		plane.reserve(plane.size() + maxplane.size());
		plane.insert(plane.end(), maxplane.begin(), maxplane.end());
		planelist.push_back(ShowList(++planenum, true, vec2point(maxplane[1])));
		SwitchSelectFuc(SelectState::None);
		break;
	default:
		break;
	}
}

vector<glm::vec3> SelectType::GetShowPlane()
{
	vector<glm::vec3> plane_show = plane;
	for (int i = 0; i < planelist.size(); i++)
	{
		if (!planelist[i].state)
		{
			//planelist.erase(planelist.begin() + i);
			plane_show.erase(plane_show.begin() + i * 4, plane_show.begin() + i * 4 + 4);
		}
	}
	return plane_show;
}

vector<glm::vec3> SelectType::GetShowLine()
{
	vector<glm::vec3> line_show = line;
	for (int i = 0; i < linelist.size(); i++)
	{
		if (!linelist[i].state)
		{
			//linelist.erase(linelist.begin() + i);
			line_show.erase(line_show.begin() + i * 2, line_show.begin() + i * 2 + 2);
		}
	}
	return line_show;
}

glm::vec3 SelectType::SearchNormal(glm::vec3 point)
{
	glm::vec3 min_normal; float min_dis = 100;
	for (int i=0;i<verts.size();i+=3)
	{
		glm::vec3 A = verts[i]; glm::vec3 B = verts[i + 1]; glm::vec3 C = verts[i + 2];
		glm::vec3 ab = glm::normalize(B - A); glm::vec3 bc = glm::normalize(C - B); glm::vec3 ca = glm::normalize(A - C);
		glm::vec3 ap = glm::normalize(point - A); glm::vec3 bp = glm::normalize(point - B); glm::vec3 cp = glm::normalize(point - C);
		glm::vec3 n1 = glm::normalize(glm::cross(ab, ap)); glm::vec3 n2 = glm::normalize(glm::cross(bc, bp)); glm::vec3 n3 = glm::normalize(glm::cross(ca, cp));
		//glm::vec3 normal = planefit(ab, bc);
		glm::vec3 normal = glm::normalize(glm::cross(ab, bc));
		float d = -A.x * normal.x - A.y * normal.y - A.z * normal.z;
		bool is_onedge = glm::dot(ap, bp) == -1 || glm::dot(bp, cp) == -1 || glm::dot(cp, ap) == -1;//点在三角形其中一条边上
		float a = glm::dot(n1, n2); float b = glm::dot(n2, n3); float c = glm::dot(n3, n1);
		bool is_inside = (abs(glm::dot(n1, n2) - glm::dot(n2, n3)) < 0.001f) && (abs(glm::dot(n2, n3) - glm::dot(n3, n1)) < 0.001f) && (abs(glm::dot(n3, n1) - 1) < 0.001f);//在三角形内
		if (is_onedge||is_inside)
			return normal;
		/*if (glm::dot(ap, bp) == -1 || glm::dot(bp, cp) == -1 || glm::dot(cp, ap) == -1)
			return normal;
		if (glm::dot(n1, n2) == glm::dot(n2, n3) && glm::dot(n2, n3) == glm::dot(n3, n1) && glm::dot(n3, n1) == 1)
			return normal;*/
		float dis = abs(distance(glm::vec4(normal, d), point));
		if (min_dis > dis)
		{
			min_dis = dis; min_normal = normal;
		}
	}
	return min_normal;
}

//角度测量中面线区分
float SelectType::planeOrline()
{
	float measureangle = 0.0;
	if ((line.size() / 2) + planesum.size() == 2)
	{
		if (planesum.size() == 2)
		{
			measureangle = (double)PI - angle(planesum[0], planesum[1]);
			measureangle = measureangle * (double)180.0f / PI;
		}
		else if (line.size() == 4)
		{
			measureangle = angle(line[1] - line[0], line[3] - line[2]);
			measureangle = measureangle * (double)180.0f / PI;
		}
		else
		{
			measureangle = (double)PI / 2 - angle(line[1] - line[0], planesum[0]);
			measureangle = measureangle * (double)180.0f / PI;
		}
		//::SendMessage(((CMainFrame*)AfxGetMainWnd())->m_wndSplitterWnd2.GetPane(2, 0)->GetSafeHwnd(), WM_PAINT, 0, 0);
	}
	return measureangle;
}

vector<glm::vec3> SelectType::Getmaxplane(glm::vec4 normal, CBox3D box)
{
	// TODO: 在此处添加实现代码.
	vector<glm::vec3> newplane; vector<glm::vec3> planemax;
	/*norm = planefit(plane[1] - plane[0], plane[2] - plane[0]);
	float w = -plane[0].x * norm.x - plane[0].y * norm.y - plane[0].z * norm.z;*/
	for (int j = 0; j < verts.size(); j++)
	{
		float dis = distance(normal, verts[j]);
		if (dis < 0.1)
		{
			newplane.push_back(verts[j]);
		}
	}
	if (!newplane.size())
	{
		planemax = Getmaxfeatrue(normal, box);
	}
	else
	{
		int ymax, ymin, zmax, zmin, xmax, xmin; ymax = ymin = zmax = zmin = xmax = xmin = 0;
		for (int i = 0; i < newplane.size(); i++)
		{
			if (newplane[i].x > newplane[xmax].x)
				xmax = i;
			else if (newplane[i].x < newplane[xmin].x)
				xmin = i;
			if (newplane[i].y > newplane[ymax].y)
				ymax = i;
			else if (newplane[i].y < newplane[ymin].y)
				ymin = i;
			if (newplane[i].z > newplane[zmax].z)
				zmax = i;
			else if (newplane[i].z < newplane[zmin].z)
				zmin = i;
		}
		double maxy = newplane[ymax].y; double miny = newplane[ymin].y;
		double maxz = newplane[zmax].z; double minz = newplane[zmin].z;
		double maxx = newplane[xmax].x; double minx = newplane[xmin].x;
		//plane.push_back(newplane[xmax]); plane.push_back(newplane[xmin]); plane.push_back(newplane[ymax]); plane.push_back(newplane[ymin]); plane.push_back(newplane[zmax]); plane.push_back(newplane[zmin]);
		//不同方向的截面显示选的极值点不同
		double gamma = angle(normal, glm::vec3(1.0f, 0.0, 0.0)); double theta = angle(normal, glm::vec3(0.0f, 0.0f, 1.0f));
		double beta = angle(normal, glm::vec3(0.0f, 1.0f, 0.0f));
		if (gamma > PI / 2)
			gamma = PI - gamma;
		if (theta > PI / 2)
			theta = PI - theta;
		if (beta > PI / 2)
			beta = PI - beta;
		if (gamma < theta && gamma < beta)//x
		{
			//plane.push_back(newplane[ymax]); plane.push_back(newplane[ymin]); plane.push_back(newplane[zmax]); plane.push_back(newplane[zmin]);
			double x1 = (double)(-normal.w - maxz * normal.z - maxy * normal.y) / normal.x;
			double x2 = (double)(-normal.w - maxz * normal.z - miny * normal.y) / normal.x;
			double x3 = (double)(-normal.w - minz * normal.z - maxy * normal.y) / normal.x;
			double x4 = (double)(-normal.w - minz * normal.z - miny * normal.y) / normal.x;
			planemax.push_back(glm::vec3(x1, maxy, maxz)); planemax.push_back(glm::vec3(x2, miny, maxz));
			planemax.push_back(glm::vec3(x4, miny, minz)); planemax.push_back(glm::vec3(x3, maxy, minz));
		}
		else if (theta < gamma && theta < beta)//z
		{
			//plane.push_back(newplane[ymax]); plane.push_back(newplane[ymin]); plane.push_back(newplane[xmax]); plane.push_back(newplane[xmin]);
			double z1 = (double)(-normal.w - maxx * normal.x - maxy * normal.y) / normal.z;
			double z2 = (double)(-normal.w - maxx * normal.x - miny * normal.y) / normal.z;
			double z3 = (double)(-normal.w - minx * normal.x - maxy * normal.y) / normal.z;
			double z4 = (double)(-normal.w - minx * normal.x - miny * normal.y) / normal.z;
			planemax.push_back(glm::vec3(maxx, maxy, z1)); planemax.push_back(glm::vec3(maxx, miny, z2));
			planemax.push_back(glm::vec3(minx, miny, z4)); planemax.push_back(glm::vec3(minx, maxy, z3));
		}
		else if (beta < gamma && beta < theta)//y
		{
			double y1 = (double)(-normal.w - maxx * normal.x - maxz * normal.z) / normal.y;
			double y2 = (double)(-normal.w - maxx * normal.x - minz * normal.z) / normal.y;
			double y3 = (double)(-normal.w - minx * normal.x - maxz * normal.z) / normal.y;
			double y4 = (double)(-normal.w - minx * normal.x - minz * normal.z) / normal.y;
			planemax.push_back(glm::vec3(maxx, y1, maxz)); planemax.push_back(glm::vec3(maxx, y2, minz));
			planemax.push_back(glm::vec3(minx, y4, minz)); planemax.push_back(glm::vec3(minx, y3, maxz));
		}
	}
	return planemax;
}