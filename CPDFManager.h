#pragma once
#include "..\inc\PDFReport\IPDFReport.h"

class CPDFManager
{
public:
	CPDFManager();
	~CPDFManager();
  /*  void CreatePDF(vector<string> table, vector<vector<string>> ptTable, const CString& strSavePath);*/
    CString m_strPDFSavePath
        ; // 添加这个成员变量
	//void CreatePDF(vector<string> table, vector<vector<string>> ptTable);

    static CString s_strGlobalPDFSavePath; // 静态全局路径
public:
  /*  void CreatePDF(vector<string> table, vector<vector<string>> ptTable, bool bOpen=true);*/
 /*   void CreatePDF(vector<string> table, vector<vector<string>> ptTable);*/
    void CreatePDF(vector<string> table, vector<vector<string>> ptTable, bool bOpen=true);
    void SetPDF(vector<string> table, vector<vector<string>> ptTable);
    //void SetPDF1(vector<string> table, vector<vector<string>> ptTable);
   /* void CreateDirectoryRecursive(const CString& strPath);*/
    void SetPtTable(PDF_Info& pdf_info, vector<vector<string>> ptTable);
	void SetRec(Table_Info& info, vector<vector<string>> ptTable, int startIndex);
	void OpenExe(LPCTSTR filename, LPCTSTR param);
    BOOL CreateBatchFolder();  // 创建批次文件夹的核心函数
    CString m_batchFolderPath; // 当前批次文件夹的完整路径（如：D:\App\pdf_doc\20251013145630）
    CString m_batchFolderName; // 当前批次文件夹名（如：20251013145630）
private:
	IPDFReport* m_PDFReport;
	CString m_PdfAppPath;
	CString m_PdfFilePath;
	const size_t m_NumPerPage;
	const size_t m_PtTableId;
	int m_PdfIndex;
};

