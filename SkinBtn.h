#pragma once

#include <GdiPlus.h>

// 由于GDI+只能用Unicode对象，所以在内部需要从CString 转为 CStringW
// 外部接口为了使用方便，仍然保持使用CString。
/** \brief 支持Skin的按钮
*
*目前的Skin按钮使用图片来实现,主要通过更换图片来表示各种状态.
*已经定义的状态有
*\li Up 通常状态,也就是抬起状态
*\li Down 按下状态,这个状态也是Toggle风格按钮的Toggled状态
*\li Hover 鼠标悬停状态
*\li Disabled 禁止状态
*
*Skin按钮的主要特性:
*\li 支持是否自动按照图片调整窗口形状的功能.
*\li 没有文字绘制,而使用Tooltip,所以SetWIndowText将无效
*\li 支持Toggle风格,  允许按钮在按下和抬起两个状态间切换
*\li 支持重新定义绘制函数
* 设置ICOM图标
* icon图标和字体灰化效果
*/
class CSkinBtn : 
	public CWnd
{
public:
	/** \brief 默认构造函数
	*
	*等同于	CSkinBtn(false)
	*/
	CSkinBtn();

	CSkinBtn(const CString& path);
	/** \brief 构造函数
	*
	*@param bUseRegion 是否自动根据图片调整窗口形状
	*/
	CSkinBtn(bool bUseRegion);
	virtual ~CSkinBtn();

	/** \brief 创建窗口
	*
	*@param  ctrld  Control ID
	*@param  ltPoint 左上角坐标,相对于父窗口左上角坐标. 
	*该参数紧紧指定了位置,窗口的大小由图片尺寸决定
	*@param parent   父窗口
	*@return 创建是否成功
	*/
	bool Create(UINT ctrld, CPoint ltPoint, CWnd* parent);

	/** \brief 设置tooltip的文本 */
	void SetToolTip(const CString& strTip);

	/** \brief 是否使用Toggle风格 */
	void SetToggleStyle(bool bToggle);

	/** \brief 设置按钮是否为Toggled状态(按下状态)*/
	void SetToggled(bool bToggled);

	/** \brief 按钮是否为Toggled状态*/
	bool IsToggled()const;

	/** \brief 按钮是否为Toggled状态*/
	void SetEnabled(bool bEnable);

	BOOL EnableWindow(BOOL bEnable = TRUE);

	/** \brief 设置各种状态图片.
	*
	*根据bmpNormal的形状来改变窗口大小和形状。
	*@param bmpNormal	抬起状态图片,不能为NULL
	*@param bmpHover	鼠标悬停状态图片
	*@param bmpDown	按下状态图片,不能为NULL
	*@param bmpDisabled	禁止状态图片
	*@param clTransparent 透明色
	*/

	/** \brief 设置提示字体 */
	void SetToolFont(CFont* font);

	void SetWindowText(LPCTSTR lpszString);

	//设置图标路径
	void SetIcon(CString filepath);

	//设置缩放比例
	void SetAmplify(float amplify);
protected:
	/** \brief 透明贴图
	*	  
	*使用当前的透明颜色,将一个Bitmap透明贴图到一个DC的指定位置上
	*@param dc 目标DC
	*@param  bmp Bitmap
	*@param  point  贴图位置, DC坐标
	*/
	void TranspBlt(
		CDC& dc, 
		const CBitmap& bmp,
		const CPoint& point);

	/** \brief 更新各种状态图片.
	*
	*该更新不会改变窗口大小和形状。
	*@param bmpNormal	抬起状态图片,不能为NULL
	*@param bmpHover	鼠标悬停状态图片
	*@param bmpDown		按下状态图片,不能为NULL
	*@param bmpDisabled	禁止状态图片
	*@param clTransparent 透明色
	*/

	/** \brief 绘制抬起状态 */
	virtual void Draw_Normal(Gdiplus::Graphics& graphics, Gdiplus::Rect& rc);
	/** \brief 绘制鼠标悬停状态 */
	virtual void Draw_Hover(Gdiplus::Graphics& graphics, Gdiplus::Rect& rc);
	/** \brief 绘制按下状态 */
	virtual void Draw_Down(Gdiplus::Graphics& graphics, Gdiplus::Rect& rc);
	/** \brief 绘制禁止状态 */
	virtual void Draw_Dsiabled(Gdiplus::Graphics& graphics, Gdiplus::Rect& rc);
private:
	void BuildWindowRgn(Gdiplus::Image& image);
	void BuildWindowRgn(const CSize& size, COLORREF clTransparent);
protected:
	afx_msg BOOL OnEraseBkgnd( CDC* pDC );
	afx_msg void OnLButtonDown(UINT nFlags,CPoint point ); 
	afx_msg void OnLButtonUp(UINT nFlags,CPoint point ); 
	afx_msg void OnMouseMove(UINT nFlags,CPoint point ); 
	afx_msg void OnRButtonDown(UINT nFlags,CPoint point ); 
	afx_msg void OnLButtonDblClk( UINT nFlags, CPoint point );
	DECLARE_MESSAGE_MAP()
private:
	void Draw(Gdiplus::Graphics& graphics);
	void DrawIcon(Gdiplus::Graphics& graphics);
	void DrawText(Gdiplus::Graphics& graphics);
	void RelayEvent(UINT message, WPARAM wParam, LPARAM lParam);
	void Init(bool bUserRegion);
	void UpdateStatus();
	bool PtInClient(CPoint point);

	//图像浮雕处理，用于按钮禁用的场景
	void Relievo(Gdiplus::Bitmap* img, Gdiplus::Bitmap* pRelievoImg);
	//图片灰度化处理
	void Grayscale(Gdiplus::Bitmap* img, Gdiplus::Bitmap* pRelievoImg);

protected:
	enum EStatus
	{
		BTS_Normal = 0,
		BTS_Hover,
		BTS_Down,
		BTS_Disabled
	};

	void SetStatus(EStatus status);
	EStatus GetStatus()const;
private:
	EStatus		m_Status;
	bool		m_bToggled;
	bool		m_bUseToggle;
	bool		m_bMouseHover;
	bool		m_bLButtonDown;

	bool		m_bUseRegion;		///< 是否使用透明Region

	CRgn		m_rgn;

	const CBitmap* m_bmpNormal;
	const CBitmap* m_bmpHover;
	const CBitmap* m_bmpDown;
	const CBitmap* m_bmpDisabled;
	COLORREF			m_clrTransp;

	CToolTipCtrl		m_tooltip;
	CString				m_strText;
	CString m_IconPath;		//icon 文件路径，主要是GDI+对象不能用new

	float m_Amplify;		//按钮缩放比例, 图标和字体要跟着缩放
	Gdiplus::Image m_image;
	Gdiplus::Bitmap* m_pRelievoImg;
	Gdiplus::Bitmap* m_pIcon;

};

