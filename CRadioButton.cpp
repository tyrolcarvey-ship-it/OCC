//#include "pch.h"
#include "stdafx.h"
#include "CRadioButton.h"

BEGIN_MESSAGE_MAP(CRadioButton, CButton)
    ON_WM_PAINT()
    ON_WM_CREATE()
END_MESSAGE_MAP()

CRadioButton::CRadioButton()
{
}

void CRadioButton::OnPaint()
{
    CPaintDC dc(this); // 设备上下文用于绘制

    CRect rect;
    GetClientRect(&rect);

    // 画背景
    dc.FillSolidRect(&rect, RGB(255, 255, 255)); // 白色背景
    //IsDlgButtonChecked(get)
    // 画 RadioButton 的边框
    //dc.DrawFrameControl(&rect, DFC_BUTTON, DFCS_BUTTONRADIO | (() ? DFCS_CHECKED : 0));

    // 画文本
    CString text;
    GetWindowText(text);
    dc.SetBkMode(TRANSPARENT); // 透明背景
    dc.DrawText(text, &rect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}


int CRadioButton::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CButton::OnCreate(lpCreateStruct) == -1)
        return -1;

    // TODO:  在此添加您专用的创建代码

    return 0;
}


LRESULT CRadioButton::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    // TODO: 在此添加专用代码和/或调用基类
    //if (message == BM_GETCHECK)
    //{
    //    return m_nCheck;
    //}
    //else if (message == BM_SETCHECK)
    //{
    //    // 保存状态
    //    m_nCheck = int(wParam);

    //    // 强制重绘
    //    Invalidate();

    //    // 设置同组中其他单选框的状态
    //    if (((m_dwStyle & BS_AUTORADIOBUTTON) == BS_AUTORADIOBUTTON) && (wParam == 1))
    //    {
    //        HWND hWndCtrl = NULL;

    //        // 向前遍历，设置状态
    //        hWndCtrl = GetSafeHwnd();
    //        while (hWndCtrl != NULL && !(GetWindowLong(hWndCtrl, GWL_STYLE) & WS_GROUP))
    //        {
    //            hWndCtrl = ::GetWindow(hWndCtrl, GW_HWNDPREV);

    //            // 如控件输入类型匹配，则处理
    //            if (::SendMessage(hWndCtrl, WM_GETDLGCODE, 0, 0) & DLGC_RADIOBUTTON)
    //            {
    //                ::SendMessage(hWndCtrl, BM_SETCHECK, BST_UNCHECKED, 0);
    //            }
    //        }

    //        // 向后遍历，设置状态
    //        hWndCtrl = ::GetWindow(GetSafeHwnd(), GW_HWNDNEXT);
    //        while (hWndCtrl != NULL && !(GetWindowLong(hWndCtrl, GWL_STYLE) & WS_GROUP))
    //        {
    //            // 如控件输入类型匹配，则处理
    //            if (::SendMessage(hWndCtrl, WM_GETDLGCODE, 0, 0) & DLGC_RADIOBUTTON)
    //            {
    //                ::SendMessage(hWndCtrl, BM_SETCHECK, BST_UNCHECKED, 0);
    //            }

    //            hWndCtrl = ::GetWindow(hWndCtrl, GW_HWNDNEXT);
    //        }
    //    }

    //    return 0;
    //}
    //else if (message == WM_GETDLGCODE)
    //{
    //    // 返回自身想要处理的输入类型
    //    if ((m_dwStyle & BS_AUTORADIOBUTTON) == BS_AUTORADIOBUTTON)
    //    {
    //        return DLGC_RADIOBUTTON;
    //    }
    //}
    return CButton::WindowProc(message, wParam, lParam);
}
