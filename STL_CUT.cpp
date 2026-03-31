//#include "pch.h"
#include "stdafx.h"
#include "STL_CUT.h"
using namespace std;

void STL_Cut::SetActiveFlag(STLCutType type) {
	m_reverse = false; cut_index.clear();//数据清空
	//cuttriangle.clear();
	m_ActiveCutType = type;
}

STLCutType STL_Cut::GetActiveFlag()
{
	return m_ActiveCutType;
}

bool Lesssort(CPoint m1, CPoint m2)
{
	bool b = false;

	if (m1.x > m2.x)
		b = true;
	else if (m1.x == m2.x)
		if (m1.y > m2.y)
			b = true;
		else
			b = false;

	return b;
};

bool lesssort(glm::vec2 m1, glm::vec2 m2)
{
	bool b = false;

	if (m1.x > m2.x)
		b = true;
	else if (m1.x == m2.x)
		if (m1.y > m2.y)
			b = true;
		else
			b = false;

	return b;
};


void STL_Cut::squarecut(CPoint start, CPoint end, COpenGLDC* m_pDC)
{
	// TODO: 在此处添加实现代码.
	glm::vec2 screenpos; vector<CPoint> square; square.push_back(start); square.push_back(end);
	box2d screenbox = box(square);
	m_pDC->World2Screen();
	glm::vec3 lightpos = { m_pDC->m_Camera.m_eye.x,m_pDC->m_Camera.m_eye.y,m_pDC->m_Camera.m_eye.z };
	for (int i = 0; i < verts.size(); i++)
	{
		glm::vec3 point = verts[i];
		m_pDC->Simple2Screen(point);
		screenpos = glm::vec2(m_pDC->m_screenxPos, m_pDC->m_screenyPos);
		if (screenpos.x >= screenbox.left && screenpos.x <= screenbox.right && screenpos.y <= screenbox.up && screenpos.y >= screenbox.down)
		{
			m_pDC->Simple2World(screenpos.x, screenpos.y);
			//if ((fabs(point.x - m_pDC->m_worldxPos) < 1.0f) && (fabs(point.y - m_pDC->m_worldyPos) < 1.0f) && (fabs(point.z - m_pDC->m_worldzPos) < 1.0f))
			glm::vec3 lightdir = lightpos - verts[i];
			if(IsFrontFace(lightdir,i))
			{
				cut_index.push_back(i / 3);
				i = (i / 3 + 1) * 3;
			}
		}
		/*if(m_pDC->ScreenWorld(point))
		{
			
		}*/
	}
}
void STL_Cut::lassocut(COpenGLDC* m_pDC)
{
	// TODO: 在此处添加实现代码.
	CPoint screenpos; box(cutpoint);
	m_pDC->World2Screen();
	glm::vec3 lightpos = { m_pDC->m_Camera.m_eye.x,m_pDC->m_Camera.m_eye.y,m_pDC->m_Camera.m_eye.z };
	auto border=searchpointY();
	for (int i = 0; i < verts.size(); i++)
	{
		glm::vec3 point = verts[i];
		m_pDC->Simple2Screen(point);
		screenpos = CPoint(m_pDC->m_screenxPos, m_pDC->m_screenyPos);
		double sum = 1;
		for (int k = 0; k < border.size(); k++)
		{
			if (abs(screenpos.x - border[k].x) < 1)
			{
				sum = (border[k].ymax - screenpos.y) * (border[k].ymin - screenpos.y);
				break;
			}
		}
		if (sum < 0)//在套索区域内必须要满足y值在区间内
		{
			m_pDC->Simple2World(screenpos.x, screenpos.y);
			//if ((fabs(point.x - m_pDC->m_worldxPos) < 1.0f) && (fabs(point.y - m_pDC->m_worldyPos) < 1.0f) && (fabs(point.z - m_pDC->m_worldzPos) < 1.0f))
			glm::vec3 lightdir = lightpos - verts[i];
			if (IsFrontFace(lightdir, i))
			{
				cut_index.push_back(i/3);
				i = (i / 3 + 1) * 3;
			}
		}
	}
	cutpoint.clear();
}

void STL_Cut::Polygoncut(COpenGLDC* m_pDC)
{
	//vector<CPoint>& cutpoint = ActiveCut.cutpoint;
	vector<glm::vec2> charactor = Polygon(cutpoint);
	CPoint screenpos;
	m_pDC->World2Screen();
	glm::vec3 lightpos = { m_pDC->m_Camera.m_eye.x,m_pDC->m_Camera.m_eye.y,m_pDC->m_Camera.m_eye.z };
	for (int i = 0; i < verts.size(); i++)
	{
		glm::vec3 point = verts[i];
		m_pDC->Simple2Screen(point);
		screenpos = CPoint(m_pDC->m_screenxPos, m_pDC->m_screenyPos);
		double sum = 1; int searchnum = 0;
		for (int k = 0; k < cutpoint.size(); k++)
		{
			float isbetween;
			if (k == cutpoint.size() - 1)
				isbetween = (screenpos.x - cutpoint[k].x) * (screenpos.x - cutpoint[0].x);
			else
				isbetween = (screenpos.x - cutpoint[k].x) * (screenpos.x - cutpoint[k + 1].x);
			if (isbetween <= 0)
			{
				sum = sum * (charactor[k].x * screenpos.x + charactor[k].y - screenpos.y);
				if (++searchnum > 1)
					break;
			}
		}
		if (sum < 0)//在套索区域内必须要满足y值在区间内
		{
			m_pDC->Simple2World(screenpos.x, screenpos.y);
			//if ((fabs(point.x - m_pDC->m_worldxPos) < 1.0f) && (fabs(point.y - m_pDC->m_worldyPos) < 1.0f) && (fabs(point.z - m_pDC->m_worldzPos) < 1.0f))
			glm::vec3 lightdir = lightpos - verts[i];
			if (IsFrontFace(lightdir, i))
			{
				cut_index.push_back(i / 3);
				i = (i / 3 + 1) * 3;
			}
		}
	}
	cutpoint.clear();
}

void STL_Cut::CircleCut(CPoint p1, CPoint p2, COpenGLDC* m_pDC)
{
	//vector<CPoint>& cutpoint = ActiveCut.cutpoint;
	CPoint center = CPoint((p1.x + p2.x) / 2, (p1.y + p2.y) / 2); float R = (double)Distance_2d(p1, p2) / 2;
	CPoint screenpos;
	m_pDC->World2Screen();
	glm::vec3 lightpos = { m_pDC->m_Camera.m_eye.x,m_pDC->m_Camera.m_eye.y,m_pDC->m_Camera.m_eye.z };
	for (int i = 0; i < verts.size(); i++)
	{
		glm::vec3 point = verts[i];
		m_pDC->Simple2Screen(point);
		screenpos = CPoint(m_pDC->m_screenxPos, m_pDC->m_screenyPos);
		float a = Distance_2d(screenpos, center);
		if (Distance_2d(screenpos, center) < R)
		{
			m_pDC->Simple2World(screenpos.x, screenpos.y);
			//if ((fabs(point.x - m_pDC->m_worldxPos) < 1.0f) && (fabs(point.y - m_pDC->m_worldyPos) < 1.0f) && (fabs(point.z - m_pDC->m_worldzPos) < 1.0f))
			glm::vec3 lightdir = lightpos - verts[i];
			if (IsFrontFace(lightdir, i))
			{
				cut_index.push_back(i / 3);
				i = (i / 3 + 1) * 3;
			}
		}
	}
	cutpoint.clear();
}

void STL_Cut::AnnularCut(COpenGLDC* m_pDC)
{
	//vector<CPoint>& cutpoint = ActiveCut.cutpoint;
	//内外环
	CPoint max_center = CPoint((cutpoint[1].x + cutpoint[0].x) / 2, (cutpoint[1].y + cutpoint[0].y) / 2);
	CPoint min_center = CPoint((cutpoint[3].x + cutpoint[2].x) / 2, (cutpoint[3].y + cutpoint[2].y) / 2);
	float max_R = (double)Distance_2d(cutpoint[1], cutpoint[0]) / 2; float min_R = (double)Distance_2d(cutpoint[3], cutpoint[2]) / 2;
	if (max_R < min_R)
	{
		swap(max_R, min_R); swap(max_center, min_center);
	}
	CPoint screenpos;
	m_pDC->World2Screen();
	glm::vec3 lightpos = { m_pDC->m_Camera.m_eye.x,m_pDC->m_Camera.m_eye.y,m_pDC->m_Camera.m_eye.z };
	for (int i = 0; i < verts.size(); i++)
	{
		glm::vec3 point = verts[i];
		m_pDC->Simple2Screen(point);
		screenpos = CPoint(m_pDC->m_screenxPos, m_pDC->m_screenyPos);
		if (Distance_2d(screenpos, max_center) < max_R && Distance_2d(screenpos, min_center) > min_R)
		{
			m_pDC->Simple2World(screenpos.x, screenpos.y);
			//if ((fabs(point.x - m_pDC->m_worldxPos) < 1.0f) && (fabs(point.y - m_pDC->m_worldyPos) < 1.0f) && (fabs(point.z - m_pDC->m_worldzPos) < 1.0f))
			glm::vec3 lightdir = lightpos - verts[i];
			if (IsFrontFace(lightdir, i))
			{
				cut_index.push_back(i / 3);
				i = (i / 3 + 1) * 3;
			}
		}
	}
	cutpoint.clear();          
}

box2d STL_Cut::box(vector<CPoint> verts)
{
	// TODO: 在此处添加实现代码.
	box2d screenbox;
	screenbox.right = verts[0].x;
	screenbox.left = verts[0].x;
	screenbox.up = verts[0].y;
	screenbox.down = verts[0].y;
	for (int i = 0; i < verts.size(); i++)
	{
		if (screenbox.right < verts[i].x)
			screenbox.right = verts[i].x;
		if (screenbox.left > verts[i].x)
			screenbox.left = verts[i].x;
		if (screenbox.up < verts[i].y)
			screenbox.up = verts[i].y;
		if (screenbox.down > verts[i].y)
			screenbox.down = verts[i].y;
	}
	return screenbox;
}

vector<lassobox> STL_Cut::searchpointY()
{
	// TODO: 在此处添加实现代码.
	//sort(cutpoint.begin(), cutpoint.end(), Lesssort);
	//vector<CPoint>& cutpoint = ActiveCut.cutpoint;
	vector<lassobox> border;
	int a = 0;  CPoint p = cutpoint[0]; CPoint p2;
	int size = cutpoint.size(); int k = 0;//间隔
	for (int n = 0; n < size; n++)
	{
		int next;
		if (n == size - 1)
			next = 0;
		else
			next = n + 1;
		k = cutpoint[n].x - cutpoint[next].x;
		p2 = cutpoint[next];
		int num = abs(k);
		while (abs(k) > 1)
		{
			if (k < -1)
			{
				p2.x = cutpoint[n].x - k - 1;
				k++;
			}
			else if (k > 1)
			{
				p2.x = cutpoint[n].x - k + 1;
				k--;
			}
			p2.y = (double)p2.y - ((double)1 / num) * (cutpoint[next].y - cutpoint[n].y);
			cutpoint.push_back(p2);
		}
	}
    sort(cutpoint.begin(), cutpoint.end(), Lesssort);
	lassobox p1; p1.x = cutpoint[a].x; p1.ymax = cutpoint[a].y; p1.ymin = cutpoint[a].y;
	border.push_back(p1);
	for (int j = 0; j < cutpoint.size(); j++)
	{
		if (p.x == cutpoint[j].x)
		{
			if (cutpoint[j].y > border[a].ymax)
				border[a].ymax = cutpoint[j].y;
			else if (cutpoint[j].y < border[a].ymin)
				border[a].ymin = cutpoint[j].y;
		}
		else
		{
			a++; p = cutpoint[j];
			p1.x = cutpoint[j].x; p1.ymax = cutpoint[j].y; p1.ymin = cutpoint[j].y;
			border.push_back(p1);
		}
	}
	return border;
}

bool STL_Cut::innerpoint(CPoint point)
{
	// TODO: 在此处添加实现代码.
	float angle = 0.0f; CPoint k2; bool flag = false;
	//const vector<CPoint>cutpoint = ActiveCut.cutpoint;
	for (int i = 1; i <= cutpoint.size(); i++)
	{
		CPoint k1 = point - cutpoint[i - 1];
		if (i == cutpoint.size())
			k2 = cutpoint[0] - cutpoint[i - 1];
		else
			k2 = cutpoint[i] - cutpoint[i - 1];
		float k1k2 = k1.x * (-k2.y) - (-k1.y) * k2.x;
		//float theta = std::acos(k1k2);
		if (k1k2 > 0)
			return false;
	}
	return true;
}

vector<glm::vec2> STL_Cut::Polygon(vector<CPoint> point)
{
	vector<glm::vec2> charactor;//多边形边参数
	for (int i = 0; i < point.size(); i++)
	{
		glm::vec2 line;
		if (i != point.size() - 1)
			line.x = (double)(point[i].y - point[i + 1].y) / (point[i].x - point[i + 1].x);//k
		else
			line.x = (double)(point[i].y - point[0].y) / (point[i].x - point[0].x);//k
		line.y = point[i].y - line.x * point[i].x;//b
		charactor.push_back(line);
	}
	return charactor;
}

BOOL STL_Cut::IsFrontFace(glm::vec3 lightdir, int index)
{
	glm::vec3 norm = { normal[index].dx,normal[index].dy,normal[index].dz };
	float ans = glm::dot(norm, lightdir);
	if (ans > 0)
		return TRUE;
	else
		return FALSE;
}

