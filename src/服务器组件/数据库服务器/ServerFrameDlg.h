/*****************************************************************
* File Name		: ServerFrameDlg.h
* Description	: 
* Author		:
* Date			: 2018-12-20 10:19:55
*****************************************************************/




#ifndef ServerFrameDlg_H_2018_12_20_10_19_55
#define ServerFrameDlg_H_2018_12_20_10_19_55



// CServerFrameDlg 对话框
class CServerFrameDlg : public CDialogEx
{
	// 构造
public:
	CServerFrameDlg(CWnd* pParent = nullptr);	// 标准构造函数
	~CServerFrameDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SERVERFRAME_DIALOG };
#endif


	void OnRealCancel();

	void ChangeWindowName(wchar * sWindowName);

	void AddLogText(COLORREF color, wchar* sText);

	void ClsLogText();

	void OnBnClickedStart();
	void OnBnClickedStop();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持

	void SetDCFont(CDC* pDC);
	void DrawTabView(CDC* pDC);

// 实现
protected:
	HICON							m_hIcon;

	wchar							m_sName[NameLen];
	ServiceStatus					m_eStatus;

	MenuManager *					m_pMenuManager;
	CTabCtrl *						m_pTabCtrl;

	bool							m_bNeedQuit;
	std::thread *					m_pThread;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();

	virtual void OnOK();
public:
	virtual void OnCancel();

protected:
	virtual BOOL PreTranslateMessage(MSG * pMsg);

	void ChangeStatus(ServiceStatus s);

	afx_msg void OnTimer(UINT_PTR nIdEvent);
	afx_msg void OnMenuCommandRange(UINT uId);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTcnSelchangeTabView(NMHDR* pNMHDR, LRESULT* pResult);
};











#endif
