#pragma once
#include "SkinBtn.h"
#include "path.h"

// 定制各种默认背景的按钮，省去初始化背景图像的步骤，
// 适合大量同类背景按钮的生成的场景。

//蓝色背景按钮
class CBlueBtn :
    public CSkinBtn
{
public:
    CBlueBtn() :CSkinBtn(GetSkinPath(_T("btnblue.png"))) {};
};

//绿色背景按钮
class CGreenBtn :
	public CSkinBtn
{
public:
    CGreenBtn() :CSkinBtn(GetSkinPath(_T("btnGreen.png"))) {};
};

//蓝绿色背景按钮
class CBGBtn : public CSkinBtn
{
public:
    CBGBtn() :CSkinBtn(GetSkinPath(_T("btnBG.png"))) {};
};

//绿色渐变背景按钮
class CGBBtn : public CSkinBtn
{
public:
    CGBBtn() :CSkinBtn(GetSkinPath(_T("btnGB.png"))) {};
};

//无ICON按钮，只有文字
class CTextBtn : public CGreenBtn
{
public:
	//CTextBtn() :CSkinBtn(GetSkinPath(_T("btnGreen.png"))) {};
	void SetIcon(CString filepath) {};
};

//ICON按钮，无文字
//两个类一样，只是在初始化时，有无调用SetWindowText()和SetIcon()。
//不同类名只是为了定义时做区别。
class CIconBtn : public CGreenBtn
{
public:
	//CIconBtn() :CSkinBtn(GetSkinPath(_T("btnGreen.png"))) {};
	void SetWindowText(LPCTSTR lpszString) {};
};
