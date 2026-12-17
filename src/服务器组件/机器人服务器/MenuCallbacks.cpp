#include "stdafx.h"

extern CServerFrameDlg* g_pServerFrameDlg;

void OnStartClick()
{
	g_pServerFrameDlg->OnBnClickedStart();
}

void OnStopClick()
{
	g_pServerFrameDlg->OnBnClickedStop();
}

void OnReloadCfgClick()
{
	PFrameService->ReloadConfig();

	InfoLog(TEXT("配置重新加载完成..."));
}

void OnClearLogClick()
{
	g_pServerFrameDlg->ClsLogText();
}

void OnQuitClick()
{
	g_pServerFrameDlg->OnCancel();
}

void OnBaseOptionClick()
{
	BaseOptionDlg dlg;
	dlg.DoModal();
}

void OnSafeOptionClick()
{
	SafeOptionDlg dlg;
	dlg.DoModal();
}

void OnAboutClick()
{
	InfoLog(TEXT("程序名称: 机器人服务器"));
	InfoLog(TEXT("程序版本: 1.0.0.1"));
}

