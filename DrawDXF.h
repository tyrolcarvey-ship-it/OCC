#ifndef __WINDRAWDXF_H__
#define __WINDRAWDXF_H__

#define YDIR_UP		1		//Y轴向上为正方向
#define YDIR_DOWN	2		//Y轴向下为正方向

BOOL	DrawDXFInRect(LPCSTR lpszFilename, CDC* lpDC, int YDir, CRect rect);
BOOL	DrawDXFByScale(LPCSTR lpszFilename, CDC* lpDC, int YDir, double XScale=0.0, double YScale=0.0);
void	ReleaseDXF(LPCSTR lpszFilename);

#endif