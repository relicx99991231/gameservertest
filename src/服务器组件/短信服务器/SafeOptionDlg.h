/*****************************************************************
* File Name		: SafeOptionDlg.h
* Description	: 
* Author		: 
* Date			: 2021-02-14 00:58:34
*****************************************************************/
#ifndef SafeOptionDlg_H_2021_02_14_00_58_34
#define SafeOptionDlg_H_2021_02_14_00_58_34





// SafeOptionDlg 对话框

typedef struct DynamicIP
{
	uint						uIPAddress;
}*PDynamicIP;


class SafeOptionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(SafeOptionDlg)

public:
	SafeOptionDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~SafeOptionDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SAFEOPTION_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();

	byte GetSendExceptionRule();
	byte GetRecvExceptionRule();
	void SetSendExceptionRule(byte cbRule);
	void SetRecvExceptionRule(byte cbRule);

	void LoadIPList();

	DECLARE_MESSAGE_MAP()

	virtual BOOL PreTranslateMessage(MSG* pMsg);
public:
	afx_msg void OnBnClickedSaveBaseConfig();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};



#endif
