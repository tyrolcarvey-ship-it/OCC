class CInputDialog : public CDialogEx
{
    DECLARE_DYNAMIC(CInputDialog)

public:
    CInputDialog(CString strPrompt, CString strTitle, CString strDefault = _T(""), CWnd* pParent = nullptr);
    virtual ~CInputDialog();

    CString GetInputText() const { return m_strInput; }
    double GetInputValue() const { return _ttof(m_strInput); }

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

    DECLARE_MESSAGE_MAP()

private:
    CString m_strPrompt;
    CString m_strTitle;
    CString m_strInput;
    CString m_strDefault;

public:
    CEdit m_editInput;
    CStatic m_staticPrompt;

    virtual BOOL OnInitDialog();
    afx_msg void OnOK();
};