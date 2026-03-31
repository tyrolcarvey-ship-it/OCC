//#include "pch.h"
#include "stdafx.h"
#include "CPDFManager.h"
#include "path.h"
#include<ctime>

CPDFManager::CPDFManager()
    : m_NumPerPage(36),
    m_PtTableId(4),
    m_PdfIndex(0)  // 同一批次内PDF序号从1开始（++m_PdfIndex）
{
    // 初始化PDF生成工具路径（原有逻辑不变）
    m_PdfAppPath = (GetAppPath() + _T("jisupdf\\JisuPdf.exe")).c_str();
    m_PDFReport = CreatePDFReport();

    // -------------------------- 新增逻辑 --------------------------
    // 软件启动时创建当前批次文件夹，失败则提示
    if (!CreateBatchFolder())
    {
        AfxMessageBox(_T("初始化PDF批次文件夹失败！\n后续生成PDF可能异常，请检查文件夹权限。"));
    }
    // --------------------------------------------------------------
}

CPDFManager::~CPDFManager()
{
	ReleasePDFReport(m_PDFReport);
}


void CPDFManager::CreatePDF(vector<string> table, vector<vector<string>> ptTable, bool bOpen)
{
    SetPDF(table, ptTable);

    // -------------------------- 修改逻辑 --------------------------
    // 原逻辑：CString str; str.Format("pdf_doc\\test%d.pdf", ++m_PdfIndex);
    // 新逻辑：PDF路径 = 批次文件夹路径 + test[序号].pdf
    CString pdfFileName;
    pdfFileName.Format(_T("test%d.pdf"), ++m_PdfIndex);  // 同一批次内序号自增（test1.pdf、test2.pdf...）
    m_PdfFilePath = m_batchFolderPath + _T("\\") + pdfFileName;  // 完整路径：批次文件夹\test1.pdf
    // --------------------------------------------------------------

    m_PDFReport->CreateReport(m_PdfFilePath.GetBuffer());
    if (bOpen)  // 若需要打开PDF，路径已指向批次文件夹内的文件
    {
        OpenExe(m_PdfAppPath, m_PdfFilePath);
    }
}

void CPDFManager::SetPDF(vector<string> table,vector<vector<string>> ptTable)
{
	if (table.size() < 1)
		return;
	PDF_Info pdf_info;

	pdf_info.image_num = 4;
	pdf_info.table_num = 10;
	/*ASSERT(pdf_info.image_num < MAX_IMAGE_NUM);
	ASSERT(pdf_info.table_num < MAX_TABLE_NUM);*/

	pdf_info.image_path.push_back(GetAppPath() + "png\\title.png");
	pdf_info.image_path.push_back(GetAppPath() + "png\\objectSnap.png");
	pdf_info.image_path.push_back(GetAppPath() + "png\\snap033.png");
	pdf_info.image_path.push_back(GetAppPath() + "png\\biasSnap.png");

	Table_Info table_if;
	table_if.row = 7;
	table_if.col = 2;

	time_t now = time(0);tm* ltm = localtime(&now);
	int year = 1900 + ltm->tm_year; int month = 1 + ltm->tm_mon; int day = ltm->tm_mday;
	CString y, m, d; y.Format("%d年", year); m.Format("%d月", month); d.Format("%d日",day);
	static string texts1[][MAX_TABLE_COL] = {
		{"Product Name", "[Product Name]"},
		{"Part Name", "[Part Name]"},
		{"Part Number", "[Part Number]"},
		{"Department", "[Department]"},
		{"Inspector", "[Inspector]"},
		{"Date", y+m+d},
		{"Unit", "mm"}
	};
	table_if.SetText(texts1);
	pdf_info.table_info.push_back(table_if);

	table_if.Clear();
	table_if.row = 11;
	table_if.col = 2;
	static string texts2[][MAX_TABLE_COL] =
	{
	{"最小", table[0]},
	{"最大", table[1]},
	{"平均", table[2]},
	{"RMS", table[3]},
	{"标准偏差", table[4]},
	{"离散", table[5]},
	{"-平均", table[7]},
	{ "-公差内.(%) ","0.0" },
	{ "超出公差(%) ", "0.0"},
	{ "高于公差(%)", "0.0" },
	{"低于公差(%) ", "0.0"}
	};
	table_if.SetText(texts2);
	pdf_info.table_info.push_back(table_if);

	table_if.Clear();
	table_if.row = 2;
	table_if.col = 10;
	CString ptCount; ptCount.Format("%d", ptTable.size());
	static string texts3[][MAX_TABLE_COL] =
	{
	{"名称", "# 点 ", "最小", "最大", "平均", "RMS", "标准偏差", "离散", "+平均", "-平均"},
	{"3D 比较1", ptCount, table[0], table[1], table[2], table[3], table[4], table[5], table[6], table[7]}
	};
	table_if.SetText(texts3);
	pdf_info.table_info.push_back(table_if);

	table_if.Clear();
	table_if.row = 2;
	table_if.col = 9;
	static string texts4[][MAX_TABLE_COL] = {
		{"名称", "最小", "最大", "平均", "RMS", "标准偏差", "离散", "+平均", "-平均"},
		{"CMP1", table[0], table[1], table[2], table[3], table[4], table[5], table[6],table[7]},
	};
	table_if.SetText(texts4);
	pdf_info.table_info.push_back(table_if);
	SetPtTable(pdf_info, ptTable);

	m_PDFReport->SetPDF(pdf_info);

}


void CPDFManager::SetPtTable(PDF_Info& pdf_info, vector<vector<string>> ptTable)
{
	size_t k = ptTable.size() / m_NumPerPage;
	size_t left = ptTable.size() % m_NumPerPage;

	for (size_t i = m_PtTableId; i < m_PtTableId + k; i++)
	{
		Table_Info table_if;
		table_if.row = m_NumPerPage;
		table_if.col = 9;
		SetRec(table_if, ptTable, (i - m_PtTableId) * m_NumPerPage); 
		pdf_info.table_info.push_back(table_if);
	}

	if (left != 0)
	{
		Table_Info table_if;
		table_if.row = left;
		table_if.col = 9;
		SetRec(table_if, ptTable, k * m_NumPerPage);
		pdf_info.table_info.push_back(table_if);
	}
}

void CPDFManager::SetRec(Table_Info& info, vector<vector<string>> ptTable,int startIndex)
{
	for (size_t r = 0; r < info.row; r++)
	{
		std::vector<std::string> r_text(9);
		r_text[0] = "结果数据 - 1";
		r_text[1] = "±0.1";
		r_text[2] = ptTable[startIndex+r][0];
		r_text[3] = ptTable[startIndex+r][1];
		r_text[4] = ptTable[startIndex+r][2];
		r_text[5] = ptTable[startIndex+r][3];
		r_text[6] = ptTable[startIndex+r][4];
		r_text[7] = ptTable[startIndex+r][5];
		r_text[8] = ptTable[startIndex+r][6];

		info.texts.push_back(r_text);
	}
}

void CPDFManager::OpenExe(LPCTSTR filename, LPCTSTR param)
{
	SHELLEXECUTEINFO ShExecInfo;
	ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
	ShExecInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
	ShExecInfo.hwnd = NULL;
	ShExecInfo.lpVerb = _T("open");
	ShExecInfo.lpFile = filename;
	ShExecInfo.lpParameters = param;
	ShExecInfo.lpDirectory = NULL;
	ShExecInfo.nShow = SW_HIDE;
	ShExecInfo.hInstApp = NULL;
	ShellExecuteEx(&ShExecInfo);
}// 创建批次文件夹（软件启动时调用，返回TRUE表示创建成功）
BOOL CPDFManager::CreateBatchFolder()
{
    // 步骤1：获取 pdf_doc 根目录路径（应用程序根目录下的 pdf_doc 文件夹）
  
    // Fix the error by explicitly converting std::string to CString using CString's constructor.
    CString pdfDocRootPath = CString(GetAppPath().c_str()) + _T("pdf_doc");
    // 步骤2：检查并创建 pdf_doc 根目录（若不存在）
    if (!::PathFileExists(pdfDocRootPath))  // 检查根目录是否存在
    {
        if (!::CreateDirectory(pdfDocRootPath, NULL))  // 创建根目录
        {
            CString errMsg;
            errMsg.Format(_T("创建PDF根目录（%s）失败！\n错误码：%d"),
                pdfDocRootPath, ::GetLastError());
            AfxMessageBox(errMsg);
            return FALSE;
        }
    }

    // 步骤3：生成唯一批次文件夹名（时间戳：YYYYMMDDHHMMSS，精确到秒）
    CTime currentTime = CTime::GetCurrentTime();  // 获取当前系统时间
    m_batchFolderName = currentTime.Format(_T("%Y%m%d%H%M%S"));  // 格式化为：20251013145630

    // 步骤4：拼接批次文件夹完整路径（处理极端情况：文件夹名重复）
    m_batchFolderPath = pdfDocRootPath + _T("\\") + m_batchFolderName;
    int suffix = 1;  // 重复时的后缀（如：20251013145630_1）
    while (::PathFileExists(m_batchFolderPath))  // 若文件夹已存在（极低概率）
    {
        CString tempBatchName;
        tempBatchName.Format(_T("%s_%d"), m_batchFolderName, suffix++);
        m_batchFolderPath = pdfDocRootPath + _T("\\") + tempBatchName;

        // 防止无限循环（理论上后缀到100足够避免重复）
        if (suffix > 100)
        {
            AfxMessageBox(_T("批次文件夹名称重复次数过多，无法创建唯一文件夹！"));
            return FALSE;
        }
    }

    // 步骤5：创建当前批次文件夹
    if (!::CreateDirectory(m_batchFolderPath, NULL))
    {
        CString errMsg;
        errMsg.Format(_T("创建批次文件夹（%s）失败！\n错误码：%d"),
            m_batchFolderPath, ::GetLastError());
        AfxMessageBox(errMsg);
        return FALSE;
    }

    return TRUE;  // 批次文件夹创建成功
}

