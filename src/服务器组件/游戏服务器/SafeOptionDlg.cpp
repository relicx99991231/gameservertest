// SafeOptionDlg.cpp: 实现文件
//

#include "stdafx.h"


// SafeOptionDlg 对话框
IMPLEMENT_DYNAMIC(SafeOptionDlg, CDialogEx)

SafeOptionDlg::SafeOptionDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SAFEOPTION_DIALOG, pParent)
{

}

SafeOptionDlg::~SafeOptionDlg()
{
}

void SafeOptionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL SafeOptionDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO: 在此添加额外的初始化代码
	PNetSafeConfigure pConfig = &PFrameService->m_GameAllConfig.netSafeConfig;

	((CButton*)this->GetDlgItem(IDC_SAFEOPTION_CHK_WHITELIST))->SetCheck(pConfig->cbOpenWhiteList);
	((CButton*)this->GetDlgItem(IDC_SAFEOPTION_CHK_BLACKLIST))->SetCheck(pConfig->cbOpenBlackList);

	this->SetDlgItemInt(IDC_SAFEOPTION_EDT_CONNECTIONLIMIT, (int)pConfig->u64IPConnectionLimit);
	this->SetDlgItemInt(IDC_SAFEOPTION_EDT_FORBIDCONNTIME, (int)pConfig->u64ForbidConnectTime);

	this->SetDlgItemInt(IDC_SAFEOPTION_EDT_SENDCACHELIMIT, (int)pConfig->u64SendCacheLimit);
	this->SetSendExceptionRule(pConfig->cbSendExceptionRule);

	this->SetDlgItemInt(IDC_SAFEOPTION_EDT_RECVPACKETLIMIT, (int)pConfig->u64RecvPacketLimit);
	this->SetDlgItemInt(IDC_SAFEOPTION_EDT_RECVSIZELIMIT, (int)pConfig->u64RecvPacketSizeLimit);
	this->SetRecvExceptionRule(pConfig->cbRecvExceptionRule);

	this->LoadIPList();

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

byte SafeOptionDlg::GetSendExceptionRule()
{
	BOOL bCheck = FALSE;

	bCheck = ((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_SENDEXCEPTIONRULE2))->GetCheck();
	if (bCheck) return (byte)NSR_ForbidConnectTime;

	bCheck = ((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_SENDEXCEPTIONRULE3))->GetCheck();
	if (bCheck) return (byte)NSR_ForbidConnectTimeless;

	return (byte)NSR_Disconnect;
}

byte SafeOptionDlg::GetRecvExceptionRule()
{
	BOOL bCheck = FALSE;

	bCheck = ((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_RECVEXCEPTIONRULE2))->GetCheck();
	if (bCheck) return (byte)NSR_ForbidConnectTime;

	bCheck = ((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_RECVEXCEPTIONRULE3))->GetCheck();
	if (bCheck) return (byte)NSR_ForbidConnectTimeless;

	return (byte)NSR_Disconnect;
}

void SafeOptionDlg::SetSendExceptionRule(byte cbRule)
{
	BOOL bCheck = cbRule == NSR_Disconnect ? TRUE : FALSE;
	BOOL bCheck2 = cbRule == NSR_ForbidConnectTime ? TRUE : FALSE;
	BOOL bCheck3 = cbRule == NSR_ForbidConnectTimeless ? TRUE : FALSE;

	((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_SENDEXCEPTIONRULE))->SetCheck(bCheck);
	((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_SENDEXCEPTIONRULE2))->SetCheck(bCheck2);
	((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_SENDEXCEPTIONRULE3))->SetCheck(bCheck3);
}

void SafeOptionDlg::SetRecvExceptionRule(byte cbRule)
{
	BOOL bCheck = cbRule == NSR_Disconnect ? TRUE : FALSE;
	BOOL bCheck2 = cbRule == NSR_ForbidConnectTime ? TRUE : FALSE;
	BOOL bCheck3 = cbRule == NSR_ForbidConnectTimeless ? TRUE : FALSE;

	((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_RECVEXCEPTIONRULE))->SetCheck(bCheck);
	((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_RECVEXCEPTIONRULE2))->SetCheck(bCheck2);
	((CButton*)this->GetDlgItem(IDC_SAFEOPTION_RDO_RECVEXCEPTIONRULE3))->SetCheck(bCheck3);
}

void SafeOptionDlg::LoadIPList()
{
	FileSystem::File f;
	if (f.OpenFile(TEXT("./Log.txt"), TEXT("rb")) == false)
	{
		return;
	}

	MessageBox(TEXT(""));
}

BEGIN_MESSAGE_MAP(SafeOptionDlg, CDialogEx)
	ON_BN_CLICKED(IDC_SAFEOPTION_BTNSAVE, &SafeOptionDlg::OnBnClickedSaveBaseConfig)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// SafeOptionDlg 消息处理程序
BOOL SafeOptionDlg::PreTranslateMessage(MSG* pMsg)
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

void SafeOptionDlg::OnBnClickedSaveBaseConfig()
{
	// TODO: 在此添加控件通知处理程序代码

	PNetSafeConfigure pConfig = &PFrameService->m_GameAllConfig.netSafeConfig;


	pConfig->cbOpenWhiteList = ((CButton*)this->GetDlgItem(IDC_SAFEOPTION_CHK_WHITELIST))->GetCheck();
	pConfig->cbOpenBlackList = ((CButton*)this->GetDlgItem(IDC_SAFEOPTION_CHK_BLACKLIST))->GetCheck();

	pConfig->u64IPConnectionLimit = this->GetDlgItemInt(IDC_SAFEOPTION_EDT_CONNECTIONLIMIT);
	pConfig->u64ForbidConnectTime = this->GetDlgItemInt(IDC_SAFEOPTION_EDT_FORBIDCONNTIME);

	pConfig->u64SendCacheLimit = this->GetDlgItemInt(IDC_SAFEOPTION_EDT_SENDCACHELIMIT);
	pConfig->cbSendExceptionRule = this->GetSendExceptionRule();

	pConfig->u64RecvPacketLimit = this->GetDlgItemInt(IDC_SAFEOPTION_EDT_RECVPACKETLIMIT);
	pConfig->u64RecvPacketSizeLimit = this->GetDlgItemInt(IDC_SAFEOPTION_EDT_RECVSIZELIMIT);
	pConfig->cbRecvExceptionRule = this->GetRecvExceptionRule();

	PFrameService->FlushConfig();

	SafeOptionDlg::OnOK();
}

HBRUSH SafeOptionDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何特性

	// TODO:  如果默认的不是所需画笔，则返回另一个画笔
	return hbr;
}