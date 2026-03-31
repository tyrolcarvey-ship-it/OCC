#pragma once
#include <afxwin.h>
//#include "GL/glut.h"
#include "glut.h"

class NewView :public CWnd
{
public:
    NewView(void);
    ~NewView(void);
    //  
    //成员变量  
    int MySetPixelFormat(HDC hDC);
    void Rendercene();
    void GetHwnd(HWND hWnd);
    HDC hdc;
    HGLRC hglrc;



    // DECLARE_MESSAGE_MAP()  

public:


    DECLARE_MESSAGE_MAP()
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnPaint();
    afx_msg void OnClose();
};

