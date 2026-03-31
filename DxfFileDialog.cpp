#include "pch.h"
#include "stdafx.h"
#include "DxfObj.h"
#include "Stl3DLasetDoc.h"
#include "Stl3DLaset.h"
#include "DxfFileDialog.h"
HBITMAP CDxfFileDialog::m_hPreviewP = NULL;
BOOL CDxfFileDialog::m_ShowPreviewP = TRUE;
CString CDxfFileDialog::filename1="";
UINT APIENTRY OFNHookDxfProc( HWND hdlg, UINT uiMsg, WPARAM wParam, LPARAM lParam )
{
	LPDRAWITEMSTRUCT lpDrawItem;
	BITMAP bm;
	LPNMHDR pnmh;
	char filename[1024],str[255];
	int height,height2,width,width2;
	NMHDR nmh;    
    switch (uiMsg)
    {
       case WM_COMMAND:
            if (LOWORD(wParam) == IDC_SHOWPREVIEWP)
            {
                CDxfFileDialog::m_ShowPreviewP = IsDlgButtonChecked(hdlg,IDC_SHOWPREVIEWP);
                if (!CDxfFileDialog::m_ShowPreviewP)
                {                    
                    if (CDxfFileDialog::m_hPreviewP)
                        DeleteObject(CDxfFileDialog::m_hPreviewP);
                    CDxfFileDialog::m_hPreviewP = NULL;
                    HWND wnd = GetDlgItem(hdlg,IDC_PREVIEWPLT);
                    InvalidateRect(wnd,NULL,TRUE);    
                    SetDlgItemText(hdlg,IDC_WIDTHP,"");
                    SetDlgItemText(hdlg,IDC_HEIGHTP,"");
                    SetDlgItemText(hdlg,IDC_DEPTHP,"");
                    SetDlgItemText(hdlg,IDC_FSIZEP,"");         
				}
                else
                {
                    nmh.code = CDN_SELCHANGE;
                    OFNHookDxfProc(hdlg, WM_NOTIFY, 0, (LPARAM)&nmh);
					
                }
            }
            break;
        case WM_DRAWITEM:
            if (CDxfFileDialog::m_hPreviewP)
            {
                lpDrawItem = (LPDRAWITEMSTRUCT)lParam;
                GetObject(CDxfFileDialog::m_hPreviewP,sizeof(BITMAP),&bm);//获取位图结构
                CPoint size(bm.bmWidth,bm.bmHeight);                  
                HDC dcmem = CreateCompatibleDC(lpDrawItem->hDC);
                HBITMAP old = (HBITMAP)SelectObject(dcmem,CDxfFileDialog::m_hPreviewP);
                //if (bm.bmWidth > bm.bmHeight)
                //{
                //    height = lpDrawItem->rcItem.bottom - lpDrawItem->rcItem.top;
                //    float ratio = (float)bm.bmHeight/(float)bm.bmWidth;
                //    lpDrawItem->rcItem.bottom  = (long) (lpDrawItem->rcItem.top + (lpDrawItem->rcItem.right-lpDrawItem->rcItem.left)*ratio);
                //    height2 = (height - (lpDrawItem->rcItem.bottom - lpDrawItem->rcItem.top))/2;
                //    lpDrawItem->rcItem.top += height2;
                //    lpDrawItem->rcItem.bottom += height2;
                //}
                //else
                //{
                //    width = lpDrawItem->rcItem.right - lpDrawItem->rcItem.left;
                //    float ratio = (float)bm.bmWidth/(float)bm.bmHeight;
                //    lpDrawItem->rcItem.right  = (long) (lpDrawItem->rcItem.left + (lpDrawItem->rcItem.bottom-lpDrawItem->rcItem.top)*ratio);
                //    width2 = (width - (lpDrawItem->rcItem.right - lpDrawItem->rcItem.left))/2;
                //    lpDrawItem->rcItem.left += width2;
                //    lpDrawItem->rcItem.right += width2;

                //}
				//ReadImageFromFile(CDxfFileDialog::filename1);
				//obj.BestBlt(&lpDrawItem->hDC,lpDrawItem->rcItem);
				lpDrawItem->rcItem.left=0;lpDrawItem->rcItem.top=0;lpDrawItem->rcItem.right=300;lpDrawItem->rcItem.bottom=215;
                StretchBlt(lpDrawItem->hDC,lpDrawItem->rcItem.left,lpDrawItem->rcItem.top,lpDrawItem->rcItem.right-lpDrawItem->rcItem.left,lpDrawItem->rcItem.bottom-lpDrawItem->rcItem.top,dcmem,0,0,bm.bmWidth,bm.bmHeight,SRCCOPY);
                SelectObject(dcmem,old);
                DeleteDC(dcmem);
            }
            break;

        case WM_NOTIFY:      
            pnmh = (LPNMHDR) lParam;

            if (pnmh->code == CDN_FILEOK)
            {
                if (CDxfFileDialog::m_hPreviewP)
                        DeleteObject(CDxfFileDialog::m_hPreviewP);

                _AFX_THREAD_STATE* pThreadState = AfxGetThreadState();
	            pThreadState->m_pAlternateWndInit = NULL;
                return 0;
            }

            if (pnmh->code ==  CDN_INITDONE)
            {
               if (CDxfFileDialog::m_hPreviewP)
                    DeleteObject(CDxfFileDialog::m_hPreviewP);
                CheckDlgButton(hdlg,IDC_SHOWPREVIEWP,CDxfFileDialog::m_ShowPreviewP);
                return 0;
            }

            if (pnmh->code == CDN_SELCHANGE)
            {
                if (!IsDlgButtonChecked(hdlg,IDC_SHOWPREVIEWP))
                {                
                    if (CDxfFileDialog::m_hPreviewP)
                        DeleteObject(CDxfFileDialog::m_hPreviewP);
                    CDxfFileDialog::m_hPreviewP = NULL;
                    return 0;
                }
                
                SendMessage(GetParent(hdlg),CDM_GETFILEPATH ,1024,(LPARAM)filename);
                if (CDxfFileDialog::m_hPreviewP)
                    DeleteObject(CDxfFileDialog::m_hPreviewP);
					//CDxfFileDialog obj1;
					//obj1.ReadImageFromFile(CDxfFileDialog::filename1);

                //CDxfFileDialog::m_hPreviewP = (HBITMAP)LoadImage(AfxGetInstanceHandle(),filename,IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
                HWND wnd = GetDlgItem(hdlg,IDC_PREVIEWPLT);
                InvalidateRect(wnd,NULL,TRUE);

                if (CDxfFileDialog::m_hPreviewP)
                {
                    GetObject(CDxfFileDialog::m_hPreviewP,sizeof(BITMAP),&bm);       
                    wsprintf(str,"宽度: %d 像素",bm.bmWidth);
                    SetDlgItemText(hdlg,IDC_WIDTHP,str);
                    wsprintf(str,"高度: %d 像素",bm.bmHeight);
                    SetDlgItemText(hdlg,IDC_HEIGHTP,str);
                    
                    switch (bm.bmBitsPixel)
                    {
                        case 1:
                            SetDlgItemText(hdlg,IDC_DEPTHP,"颜色: 单色位图");
                            break;
                        case 4:
                            SetDlgItemText(hdlg,IDC_DEPTHP,"颜色: 16色位图");
                            break;
                        case 8:
                            SetDlgItemText(hdlg,IDC_DEPTHP,"颜色: 256色位图");
                            break;
                        case 16:
                            SetDlgItemText(hdlg,IDC_DEPTHP,"颜色: 65,536色位图");
                            break;
                        case 24:
                            SetDlgItemText(hdlg,IDC_DEPTHP,"颜色: 24位真彩色位图");
                            break;
                        default:
                            SetDlgItemText(hdlg,IDC_DEPTHP,"");
                    }
                    OFSTRUCT o;
					CDxfFileDialog::filename1=filename;
                    HFILE f = OpenFile(filename,&o,OF_READ);
                    wsprintf(str,"大小: %ld KB",GetFileSize((HANDLE)f,NULL)/1024+1);
                    SetDlgItemText(hdlg,IDC_FSIZEP,str);
                    _lclose(f);
                }
                else
                {
                    SetDlgItemText(hdlg,IDC_WIDTHP,"");
                    SetDlgItemText(hdlg,IDC_HEIGHTP,"");
                    SetDlgItemText(hdlg,IDC_DEPTHP,"");
                    SetDlgItemText(hdlg,IDC_FSIZEP,"");
                }
				
            }
			
    }
    return 0;
}
IMPLEMENT_DYNAMIC(CDxfFileDialog, CFileDialog)
CDxfFileDialog::CDxfFileDialog(BOOL bOpenFileDialog, LPCTSTR lpszDefExt, LPCTSTR lpszFileName,
		DWORD dwFlags, LPCTSTR lpszFilter, CWnd* pParentWnd) :
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd)
{
	m_ofn.lpstrFilter = "矢量 (*.DXF)\0*.dxf\0"\
                        "All Files (*.*)\0*.*\0\0";                            
    m_ofn.Flags |= (OFN_HIDEREADONLY |OFN_ENABLEHOOK| OFN_EXPLORER  |OFN_ENABLETEMPLATE);
    m_ofn.hInstance = AfxGetInstanceHandle();
    m_ofn.lpTemplateName = MAKEINTRESOURCE(IDD_PREVIEW);
    m_ofn.lpfnHook = OFNHookDxfProc;
}
CDxfFileDialog::~CDxfFileDialog()
{
}
BEGIN_MESSAGE_MAP(CDxfFileDialog, CFileDialog)
END_MESSAGE_MAP()
BOOL CDxfFileDialog::BestBlt(LPDRAWITEMSTRUCT lpDrawItem, CRect ClientRect)
{
	CPoint m_lPoint,m_drowPoint;
	double scaleX,scaleY;//缩放比例
	double tx,ty;
	ClientRect.NormalizeRect();

	tx = (double)(m_bottomX-m_topX)/40;
	ty = (double)(m_bottomY-m_topY)/40;  //图象宽度实际坐标
	if (tx==0)
		scaleX = 1;
	else
		scaleX=(double)ClientRect.Width()/tx;

	if (ty==0)
		scaleY = 1;
	else
		scaleY=(double)ClientRect.Height()/ty;//实际坐标比例

	int m_PointDraw=0;
	if (m_nPoly==0)return false;

	for (int i=0;i<m_nPoly;i++)
	{
		m_lPoint=m_lineT[i];
		tx = (m_floatpoints[m_PointDraw].x-m_topX)*scaleX/40 + ClientRect.left;
		ty =  -(m_floatpoints[m_PointDraw].y-m_topY)*scaleY/40 + ClientRect.bottom;//点的实际坐标
		//MoveTo (lpDrawItem->hDC,tx,ty);
		m_PointDraw++;
		for (int k = 1; k<m_lPoint.y; k++)
		{
			tx = (m_floatpoints[m_PointDraw].x-m_topX)*scaleX/40 + ClientRect.left;
			ty =  -(m_floatpoints[m_PointDraw].y-m_topY)*scaleY/40 + ClientRect.bottom;//点的实际坐标
			//LineTo (lpDrawItem->hDC,tx,ty);
			m_PointDraw++;
		}
	}
	
	return true;
}
BOOL CDxfFileDialog::ReadImageFromFile(LPCTSTR lpszFileName)
{
    CFile * pReadFile;
    TRY {  pReadFile = new CFile( lpszFileName, CFile::modeRead | CFile::shareCompat); }
    CATCH( CFileException, e )
    {
		return false;
    }
    END_CATCH

	if( pReadFile == NULL || pReadFile->GetLength( )<54)
	{
		AfxMessageBox("文件类指针或文件格式错误!!!");        
		if( pReadFile != NULL )
		{
			pReadFile->Close(); delete pReadFile;  pReadFile = NULL;
		}
		return false;
	}
	else
	{
		m_floatpoints = new CPoint[pReadFile->GetLength( )/2];
		m_lineT = new CPoint[pReadFile->GetLength( )/4];

		int m_lType = 0;
		bool m_bStart=false,m_bPdNum = false;//PU后有数据
		int m_fileLength = pReadFile->GetLength();
		char* szBuffer =new CHAR[m_fileLength]; 
		long pointx=0,pointy=0;
		CString m_str="";

		pReadFile->Read((LPSTR)szBuffer,m_fileLength);
		for (int i=0;i<m_fileLength;i++)
		{
			switch(szBuffer[i])
			{
			case 'I'://IN
				i+=2;
				break;
			case 'P'://PU,PD,PA
				i++;
				if(szBuffer[i]=='U')
				{
					if (m_bStart && m_bPdNum)
						AddPoint(pointx,pointy);

					i++;
					if (szBuffer[i]==';')
					{
						m_bStart = false;
						break;
					}
					m_str +=szBuffer[i];
					i++;
					while(szBuffer[i]!=' '&& szBuffer[i]!='-'&& szBuffer[i]!='+' && szBuffer[i]!=',')
					{
						m_str +=szBuffer[i];
						i++;
					}
					pointx=atol(m_str);
					m_str="";
					if (szBuffer[i]=='-'|| szBuffer[i]=='+')
					{
						m_str = szBuffer[i];
						i++;
					}
					else i++;

					while(szBuffer[i]!=';')
					{
						m_str +=szBuffer[i];
						i++;
					}
					pointy=atol(m_str);
					m_str="";
					m_bPdNum =true;
					m_bStart = false;
					break;
				}

				if(szBuffer[i]=='D')
				{
					if (m_bStart && m_bPdNum)
						AddPoint(pointx,pointy);
					else if (m_bPdNum)
					{
						AddLine(m_lType);
						AddPoint(pointx,pointy);
					}
					else if(m_bStart);
					else
						AddLine(m_lType);
						

					i++;
					if (szBuffer[i]==';')
					{
						m_bStart = true;
						m_bPdNum = false;
						break;
					}
					m_str +=szBuffer[i];
					i++;
					while(szBuffer[i]!=' '&& szBuffer[i]!='-'&& szBuffer[i]!='+' && szBuffer[i]!=',')
					{
						m_str +=szBuffer[i];
						i++;
					}
					pointx=atol(m_str);
					m_str="";
					if (szBuffer[i]=='-'|| szBuffer[i]=='+')
					{
						m_str = szBuffer[i];
						i++;
					}
					else i++;

					while(szBuffer[i]!=';')
					{
						m_str +=szBuffer[i];
						i++;
					}
					pointy=atol(m_str);
					m_str="";
					m_bPdNum = true;
					m_bStart = true;
					break;
				}

				if(szBuffer[i]=='A')
				{
					if (m_bStart && m_bPdNum)
						AddPoint(pointx,pointy);

					i++;
					if (szBuffer[i]==';')
						break;
					m_str +=szBuffer[i];
					i++;
					while(szBuffer[i]!=' '&& szBuffer[i]!='-'&& szBuffer[i]!='+' && szBuffer[i]!=',')
					{
						m_str +=szBuffer[i];
						i++;
					}
					pointx=atol(m_str);
					m_str="";
					if (szBuffer[i]=='-'|| szBuffer[i]=='+')
					{
						m_str = szBuffer[i];
						i++;
					}
					else i++;

					while(szBuffer[i]!=';')
					{
						m_str +=szBuffer[i];
						i++;
					}
					pointy=atol(m_str);
					m_str="";
					m_bPdNum=true;
					break;
				}
			case 'L'://LT
				i++;
				i++;
				if (szBuffer[i]==';')
					break;

				while(szBuffer[i]!=';')
				{
					m_str +=szBuffer[i];
					i++;
				}
				m_lType=atol(m_str);
				m_str="";
				break;

			case 'S'://SP,SC
				while(szBuffer[i] != ';')i++;
				break;
			case 'V'://VS
				while(szBuffer[i] != ';')i++;
				break;
			case 27://[ESC]
				while(szBuffer[i] != ':')i++;
				break;
			default:
				break;
			}
		}
		if (m_bStart)
		{
			AddPoint(pointx,pointy);
			m_bStart=false;
		}
		delete []szBuffer;

		CPoint* m_Temp1 = new CPoint[m_nPointNum*sizeof(CPoint)];
		memcpy(m_Temp1,m_floatpoints,m_nPointNum*sizeof(CPoint));
		delete m_floatpoints;
		m_floatpoints = m_Temp1;

		CPoint*  m_Temp2 = new CPoint[m_nPoly*sizeof(int)*2];
		memcpy(m_Temp2,m_lineT,m_nPoly*sizeof(int)*2);
		delete m_lineT;
		m_lineT = m_Temp2;

		pReadFile->Close(); delete pReadFile;  pReadFile = NULL;
		return true;
	}
}
void CDxfFileDialog::AddPoint(const int pointx,const int pointy)
{
	ASSERT_VALID(this);

	m_floatpoints[m_nPointNum].x  = pointx;
	m_floatpoints[m_nPointNum].y  = pointy;
	m_nPointNum ++;
	m_lineT[m_nPoly-1].y += 1;
	if (m_topX > pointx)	m_topX = pointx;
	if (m_topY > pointy)	m_topY = pointy;
	if (m_bottomX < pointx)	m_bottomX = pointx;
	if (m_bottomY < pointy)	m_bottomY = pointy;
}

//添加多边形节点
void CDxfFileDialog::AddLine(const int lineType)
{
	ASSERT_VALID(this);

	//添加线型和点数m_nPoly
	m_lineT[m_nPoly].x = lineType;
	m_lineT[m_nPoly].y = 0;
	m_nPoly++;
}
