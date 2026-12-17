/*****************************************************************
* File Name		: BaseOptionDlg.h
* Description	: 
* Author		: 
* Date			: 2021-02-14 00:58:20
*****************************************************************/
#ifndef BaseOptionDlg_H_2021_02_14_00_58_20
#define BaseOptionDlg_H_2021_02_14_00_58_20




// BaseOptionDlg 对话框

class BaseOptionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(BaseOptionDlg)

public:
	BaseOptionDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~BaseOptionDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_BASEOPTION_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

	virtual BOOL PreTranslateMessage(MSG* pMsg);
public:
	afx_msg void OnBnClickedSaveBaseConfig();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
};




#endif
