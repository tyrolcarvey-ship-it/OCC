//#include "pch.h"
#include "stdafx.h"
#include "SkinBtn.h"
#include "path.h"
using namespace Gdiplus;
using namespace std;

CSkinBtn::CSkinBtn()
:m_image(L""),
m_pRelievoImg(nullptr),
m_pIcon(nullptr)
{
	Init(false);
}

CSkinBtn::CSkinBtn(const CString& path)
:m_image(CStringW(path)),
m_pRelievoImg(nullptr),
m_pIcon(nullptr)
{
	Init(false);
}

CSkinBtn::CSkinBtn(bool bUseRegion)
:m_image(L""),
m_pRelievoImg(nullptr),
m_pIcon(nullptr)
{
	Init(bUseRegion);
}

void CSkinBtn::Init(bool bUserRegion)
{
	m_Status = BTS_Normal;
	m_bToggled = false;
	m_bUseToggle = false;
	m_bMouseHover = false;
	m_bLButtonDown = false;

	m_bUseRegion = bUserRegion; 
	m_clrTransp = RGB(0,0,0);

}

CSkinBtn::~CSkinBtn()
{
	if (m_pRelievoImg != nullptr)
	{
		delete m_pRelievoImg;
	}

	if (m_pIcon != nullptr)
	{
		delete m_pIcon;
	}
}

void CSkinBtn::SetToggleStyle(bool bToggle)
{
	m_bUseToggle = bToggle;
}

void CSkinBtn::SetToggled(bool bToggled)
{
	m_bUseToggle = true;
	m_bToggled = bToggled;
	UpdateStatus();
}

void CSkinBtn::UpdateStatus()
{
	EStatus status = GetStatus();
	if(m_Status != status)
	{	
		m_Status = status;
		Invalidate();
	}
}

bool CSkinBtn::IsToggled()const
{
	return m_bToggled;
}

BEGIN_MESSAGE_MAP(CSkinBtn, CWnd)
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()	
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()

BOOL CSkinBtn::OnEraseBkgnd( CDC* pDC )
{
	Graphics graphics(pDC->GetSafeHdc());

	Draw(graphics);
	DrawIcon(graphics);
	DrawText(graphics); 

	return true;
}

void CSkinBtn::DrawIcon(Graphics& graphics)
{
	if (m_IconPath.IsEmpty())
	{
		return;
	} 

	if (m_pIcon == nullptr)
	{
		m_pIcon = new Bitmap(CStringW(m_IconPath));
	}

	int width = m_pIcon->GetWidth();
	int height = m_pIcon->GetHeight();

	if (BTS_Disabled == m_Status)
	{
		if (m_pRelievoImg == nullptr)
		{
			m_pRelievoImg = new Bitmap(width - 1, height - 1);
		}

		Grayscale(m_pIcon, m_pRelievoImg);
	}

	CRect rc;
	GetClientRect(rc);
	float zoom = 0.5 * m_Amplify;	//控制ICON的缩放比例
	//居中显示
	int x = int((rc.Width() - width * zoom)/2);
	int y = int((rc.Height()/1.3 - height * zoom)/2);
	if (m_strText.IsEmpty())
	{
		y = int((rc.Height() - height * zoom) / 2);
	}

	Rect rcDest(x, y, int(width*zoom), int(height*zoom));

	if (BTS_Disabled != m_Status)
	{
		graphics.DrawImage(m_pIcon, rcDest, 0, 0, width, height, UnitPixel);
	}
	else
	{
		graphics.DrawImage(m_pRelievoImg, rcDest, 0, 0, width, height, UnitPixel);
	}
	
}

//图像浮雕处理，用于按钮禁用的场景
void CSkinBtn::Relievo(Bitmap* img, Bitmap * pRelievoImg)
{
	Color col, collt;
	BYTE r, g, b;
	int w = img->GetWidth();
	int h = img->GetHeight();

	for (int i = 1; i < w; i++) {
		for (int j = 1; j < h; j++) {
			img->GetPixel(i, j, &col);
			img->GetPixel(i - 1, j - 1, &collt);

			if (col.GetAlpha() == 0)
			{
				continue;
			}

			//调节icon浮雕化的效果.
			int mincor = 150;
			int diff = 158;
			r = BYTE(max(mincor, min(255, abs(collt.GetR() - col.GetR() + diff))));
			g = BYTE(max(mincor, min(255, abs(collt.GetG() - col.GetG() + diff))));
			b = BYTE(max(mincor, min(255, abs(collt.GetB() - col.GetB() + diff))));
			col.SetValue(col.MakeARGB(255, r, g, b));
			pRelievoImg->SetPixel(i - 1, j - 1, col);
		}
	}
}

//图片灰度化处理
void CSkinBtn::Grayscale(Gdiplus::Bitmap* img, Gdiplus::Bitmap* pRelievoImg)
{
	Color col, collt;
	BYTE r, g, b;
	BYTE gray;
	int w = img->GetWidth();
	int h = img->GetHeight();

	for (int i = 1; i < w; i++) {
		for (int j = 1; j < h; j++) {
			img->GetPixel(i, j, &col);
			//img->GetPixel(i - 1, j - 1, &collt);

			if (col.GetAlpha() == 0)
			{
				continue;
			}

			r = col.GetR();
			g = col.GetG();
			b = col.GetB();
			//gray = max(g, max(b, r));    //第一种方法 
			gray = (BYTE)((r + g + b) / 3); //第二种方法 
			//gray = (BYTE)(0.11 * b + 0.59 * g + 0.30 * r);//第三种方法 

			collt.SetValue(collt.MakeARGB(255, gray, gray, gray));
			pRelievoImg->SetPixel(i - 1, j - 1, collt);
		}
	}
}

void CSkinBtn::Draw(Graphics& graphics)
{
	CRect rc;
	GetClientRect(rc);
	Rect rcDest(0,0,rc.Width(), rc.Height());

	struct DrawMethod
	{
		EStatus status;
		void (CSkinBtn::*draw)(Graphics& graphics,Rect& rc);
	};

	//函数表
	static const DrawMethod draws[] = 
	{
		{BTS_Normal,	&CSkinBtn::Draw_Normal},
		{BTS_Hover,		&CSkinBtn::Draw_Hover},
		{BTS_Down,		&CSkinBtn::Draw_Down},
		{BTS_Disabled,	&CSkinBtn::Draw_Dsiabled},
	};

	(this->*draws[m_Status].draw) (graphics,rcDest);
}

void CSkinBtn::Draw_Normal(Gdiplus::Graphics& graphics,Rect& rc)
{	
	INT width = m_image.GetWidth();
	INT height = m_image.GetHeight();
	graphics.DrawImage(&m_image,rc,0,0,width,height/4,UnitPixel);
}

void CSkinBtn::Draw_Hover(Gdiplus::Graphics& graphics,Rect& rc)
{
	INT width = m_image.GetWidth();
	INT height = m_image.GetHeight();
	graphics.DrawImage(&m_image,rc,0,height/4,width,height/4,UnitPixel);
}

void CSkinBtn::Draw_Down(Graphics& graphics,Rect& rc)
{
	INT width = m_image.GetWidth();
	INT height = m_image.GetHeight();
	graphics.DrawImage(&m_image,rc,0,height/2,width,height/4,UnitPixel);
}

void CSkinBtn::Draw_Dsiabled(Graphics& graphics,Rect& rc)
{
	INT width = m_image.GetWidth();
	INT height = m_image.GetHeight();
	graphics.DrawImage(&m_image,rc,0,height*3/4,width,height/4,UnitPixel);
}

void CSkinBtn::TranspBlt(
							CDC& dc, 
							const CBitmap& bmp,
							const CPoint& point)
{
	//::TransBlt(dc, bmp, point, m_clrTransp);
}

void CSkinBtn::DrawText(Graphics& graphics)
{
	if(m_strText.IsEmpty())
		return;

	Gdiplus::Font myFont(L"Arial", 12 * m_Amplify);
	CRect rc;
	GetWindowRect(rc);

	REAL y = 0.0f;
	REAL height = rc.Height();
	if (!m_IconPath.IsEmpty())
	{
		y = rc.Height() / 1.7f;
		height = REAL(rc.Height() / 2);
	}

	RectF Rec(PointF(0.0f, y), SizeF(REAL(rc.Width()), height));
	//RectF Rec(PointF(0.0f, rc.Height()/1.7f),SizeF(REAL(rc.Width()),REAL(rc.Height()/2)));
	
	//正常文字显示用黑色画刷。
	SolidBrush blackBrush(Color(255, 0, 0, 0));
	//禁用时的灰色效果.
	SolidBrush greyBrush(Color(210, 100, 100, 100));

	SolidBrush* brush = &blackBrush;
	//禁用按钮灰色处理
	if (BTS_Disabled == m_Status)
	{
		brush = &greyBrush;
	}

	StringFormat sf;
	sf.SetAlignment(StringAlignmentCenter);
	sf.SetLineAlignment(StringAlignmentCenter);

	graphics.DrawString(CStringW(m_strText),
		CStringW(m_strText).GetLength(),
		&myFont,
		Rec,
		&sf,
		brush);
}


void CSkinBtn::SetWindowText(LPCTSTR lpszString)
{
	m_strText = lpszString;

	Invalidate();
}

void CSkinBtn::SetIcon(CString filepath)
{
	if (filepath.IsEmpty())
	{
		return;
	}

	m_IconPath = GetIconPath(filepath);
	if (m_pIcon != nullptr)
	{
		delete m_pIcon;
	}

	m_pIcon = new Bitmap(CStringW(m_IconPath));
	Invalidate();
}

void CSkinBtn::SetAmplify(float amplify)
{
	m_Amplify = amplify;
}

void CSkinBtn::BuildWindowRgn(const CSize& size, COLORREF clTransparent)
{
	m_rgn.DeleteObject();

	CRect rcRgn(CPoint(0,0), size);
	m_rgn.CreateRectRgnIndirect(rcRgn);

	if( GetSafeHwnd() )
	{
		CRect rc;
		GetWindowRect(rc);
		CRect rcParent;
		GetParent()->GetWindowRect(rcParent);
		rc.OffsetRect(-rcParent.left, -rcParent.top);	
		rc = CRect(rc.TopLeft(), size);
		MoveWindow(rc, false);

		if( m_bUseRegion )
		{
			CRgn rgn;
			rgn.CreateRectRgn(0,0,1,1);
			rgn.CopyRgn(&m_rgn);

			SetWindowRgn(rgn, false);
			//重新建立这个窗口的Region,这一步是必需的
			rgn.Detach();
		}
		Invalidate();
	}
}


void CSkinBtn::BuildWindowRgn(Image& image)
{
	CSize sizeOrig = CSize(image.GetWidth(),image.GetHeight());
	CSize size(sizeOrig.cx,sizeOrig.cy/4);
	m_rgn.DeleteObject();

	CRect rcRgn(CPoint(0,0), size);
	m_rgn.CreateRectRgnIndirect(rcRgn);

	if( GetSafeHwnd() )
	{
		CRect rc;
		GetWindowRect(rc);
		CRect rcParent;
		GetParent()->GetWindowRect(rcParent);
		rc.OffsetRect(-rcParent.left, -rcParent.top);	
// 		CSignalButton* pSignal = dynamic_cast<CSignalButton*>(this); //因带border，所以坐标有变化
// 		CMainDlg* pMain = dynamic_cast<CMainDlg*>(GetParent());
// 
// 		if((pSignal != NULL)||(pMain != NULL))
// 		{
// 			if(COSVersion::IsWinVistaLater())
// 				rc.OffsetRect(-4,-4);
// 
// 			else
// 				rc.OffsetRect(-3,-3);
// 		}
		rc = CRect(rc.TopLeft(), size);
		MoveWindow(rc, false);

		Invalidate();
	}
}


void CSkinBtn::SetStatus(EStatus status)
{
	if(m_Status != status)
	{
		m_Status = status;
		Invalidate();
	}
}

CSkinBtn::EStatus CSkinBtn::GetStatus()const
{
	if(BTS_Disabled == m_Status)
		return BTS_Disabled;
	if(m_bMouseHover && !m_bLButtonDown)
		return BTS_Hover;
	if(m_bLButtonDown && m_bMouseHover)
		return BTS_Down;
	if(m_bToggled && m_bUseToggle)
		return BTS_Down;
	else
		return BTS_Normal;
}

void CSkinBtn::SetEnabled(bool bEnable)
{
	if(!bEnable)
	{
		SetStatus(BTS_Disabled);
	}
	else
	{
		SetStatus(BTS_Normal);
	}
}

BOOL CSkinBtn::EnableWindow(BOOL bEnable)
{
	if(!bEnable)
	{
		SetStatus(BTS_Disabled);
	}
	else
	{
		SetStatus(BTS_Normal);
	}

	return TRUE;
}

bool CSkinBtn::PtInClient(CPoint point)
{
	if(m_bUseRegion)
		return 0 != m_rgn.PtInRegion(point);
	else
	{
		CRect rc;
		GetWindowRect(rc);
		rc.OffsetRect(-rc.left, -rc.top);
		return 0 != rc.PtInRect(point);
	}
}

void CSkinBtn::OnLButtonDown(UINT nFlags,CPoint point )
{
	if(!PtInClient(point))
	{
		ReleaseCapture();
	}
	else
	{
		m_bLButtonDown = true;
		SetCapture();

	}
	UpdateStatus();
}

void CSkinBtn::OnLButtonUp(UINT nFlags,CPoint point )
{
	m_bLButtonDown = false;
	UpdateStatus();

	if(PtInClient(point) )
	{
		if(IsWindowVisible() && BTS_Disabled != m_Status )
		{
			ReleaseCapture();
			GetParent()->SendMessage(WM_COMMAND, GetDlgCtrlID(), (LPARAM) m_hWnd );
			//SetCapture();
		}
	}
	else
	{
		ReleaseCapture();
	}
}

void CSkinBtn::OnMouseMove(UINT nFlags,CPoint point )
{
	m_bMouseHover = PtInClient(point);
	if(m_bMouseHover)
	{
		SetCapture();
		RelayEvent(WM_MOUSEMOVE,(WPARAM)nFlags,MAKELPARAM(LOWORD(point.x),LOWORD(point.y)));
	}

	if(!m_bLButtonDown && !m_bMouseHover)
		ReleaseCapture();

	UpdateStatus();
}

void CSkinBtn::SetToolTip(const CString& strTip)
{
	if(!m_tooltip.GetSafeHwnd())
	{
		if(m_tooltip.Create(this))
		{
			//设置tip最大宽度, 换行功能
			m_tooltip.SetMaxTipWidth(200);
			if(m_tooltip.AddTool(this, strTip))
				m_tooltip.Activate(1);
		}
	} 
	else 
	{
		m_tooltip.UpdateTipText(strTip,this);
	}
}

void CSkinBtn::SetToolFont(CFont* font)
{
	ASSERT(font != NULL);

	if(m_tooltip.GetSafeHwnd())
		m_tooltip.SetFont(font);
}

void CSkinBtn::RelayEvent(UINT message, WPARAM wParam, LPARAM lParam)
{
	if( m_tooltip.GetSafeHwnd())
	{
		MSG msg;
		msg.hwnd = m_hWnd;
		msg.message = message;
		msg.wParam = wParam;
		msg.lParam = lParam;
		msg.time = 0;
		msg.pt.x = LOWORD(lParam);
		msg.pt.y = HIWORD(lParam);

		m_tooltip.RelayEvent(&msg);
	}
}

bool CSkinBtn::Create(UINT ctrld, CPoint ltPoint, CWnd* parent)
{
	DWORD dwStyle = WS_CHILD | WS_VISIBLE;
	CRect rc(ltPoint, CSize(1,1));
	bool bOK = TRUE == CWnd::Create(
		NULL,			//class
		NULL,			//name
		dwStyle,		//style
		rc,		//size rect
		parent,			//parent
		ctrld,		// control ID
		NULL);

	if(bOK)
	{
		BuildWindowRgn(m_image);
	}

	return bOK;
}

void CSkinBtn::OnRButtonDown(UINT nFlags,CPoint point )
{
	GetParent()->SendMessage(WM_RBUTTONDOWN,GetDlgCtrlID(),MAKELPARAM(LOWORD(point.x),LOWORD(point.y)));
}

void CSkinBtn::OnLButtonDblClk( UINT nFlags, CPoint point )
{
	//GetParent()->SendMessage(WM_LBUTTONDBLCLK,GetDlgCtrlID(),MAKELPARAM(LOWORD(point.x),LOWORD(point.y)));
}

