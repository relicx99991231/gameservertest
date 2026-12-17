// BaseOptionDlg.cpp: 实现文件
//

#include "stdafx.h"


// BaseOptionDlg 对话框

UseLogButton;

IMPLEMENT_DYNAMIC(BaseOptionDlg, CDialogEx)

BaseOptionDlg::BaseOptionDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_BASEOPTION_DIALOG, pParent)
{

}

BaseOptionDlg::~BaseOptionDlg()
{
}

void BaseOptionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL BaseOptionDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO: 在此添加额外的初始化代码
	PGameBaseConfig pConfig = &PFrameService->m_GameAllConfig.baseConfig;

	CSliderCtrl* pSlider = (CSliderCtrl*)this->GetDlgItem(IDC_BASEOPTION_LOGLEVEL);

	pSlider->SetRange(1, LL_Max);			//设置滑动范围为1到LL_Max
	pSlider->SetTicFreq(1);					//每1个单位画一刻度
	pSlider->SetPos(pConfig->uLogLevel);	//设置滑块初始位置为pConfig->uLogLevel 

	TCHAR sText[32] = { 0 };
	_stprintf_s(sText, TEXT("日志等级：%d"), pConfig->uLogLevel);
	this->SetDlgItemText(IDC_BASEOPTION_LOGLEVELTXT, sText);


	CRect rect;
	GetDlgItem(IDC_STATIC_LOGBUTTONS)->GetWindowRect(&rect);
	ScreenToClient(rect);

	RECT rc = rect;

	InitializeLogButton(rc, this, IDC_BASEOPTION_CHK_BEGIN);

	for (auto i = 1; i < LogType_Max; i++)
	{
		CButton* pButton = ((CButton*)this->GetDlgItem(IDC_BASEOPTION_CHK_BEGIN + i));

		if (pButton)
		{
			if (pConfig->cbLogOpened[i] == 1)
			{
				pButton->SetCheck(1);
			}
			else
			{
				pButton->SetCheck(0);
			}
		}
	}

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

BEGIN_MESSAGE_MAP(BaseOptionDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BASEOPTION_BTNSAVE, &BaseOptionDlg::OnBnClickedSaveBaseConfig)
	ON_WM_CTLCOLOR()
	ON_WM_HSCROLL()
END_MESSAGE_MAP()


// BaseOptionDlg 消息处理程序
BOOL BaseOptionDlg::PreTranslateMessage(MSG* pMsg)
{
	switch (pMsg->message)
	{
	case WM_KEYDOWN:
		{
			switch (pMsg->wParam)
			{
			case VK_ESCAPE:
				return TRUE;
			case VK_RETURN:
				return TRUE;
			default:
				break;
			}
		}
		break;
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}

void BaseOptionDlg::OnBnClickedSaveBaseConfig()
{
	// TODO: 在此添加控件通知处理程序代码

	PGameBaseConfig pConfig = &PFrameService->m_GameAllConfig.baseConfig;

	pConfig->uLogLevel = (uint)(((CSliderCtrl*)this->GetDlgItem(IDC_BASEOPTION_LOGLEVEL))->GetPos());

	for (auto i = 1; i < LogType_Max; i++)
	{
		CButton* pButton = ((CButton*)this->GetDlgItem(IDC_BASEOPTION_CHK_BEGIN + i));

		if (pButton)
		{
			pConfig->cbLogOpened[i] = pButton->GetCheck();
		}
	}

	PFrameService->FlushConfig();

	BaseOptionDlg::OnOK();
}


HBRUSH BaseOptionDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性

	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}

void BaseOptionDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	UpdateData(TRUE);

	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CSliderCtrl* pSlidCtrl = (CSliderCtrl*)GetDlgItem(IDC_BASEOPTION_LOGLEVEL);
	
	uint uLogLevel = (uint)pSlidCtrl->GetPos();

	TCHAR sText[32] = { 0 };
	_stprintf_s(sText, TEXT("日志等级：%d"), uLogLevel);
	this->SetDlgItemText(IDC_BASEOPTION_LOGLEVELTXT, sText);

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);

	UpdateData(FALSE);
}
