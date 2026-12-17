#include "stdafx.h"

extern CServerFrameDlg* g_pServerFrameDlg;

MenuManager* g_pMenuManager = NULL;



MenuManager::MenuManager()
{
	ZeroMemory(this->m_sMainMenus, sizeof(this->m_sMainMenus));
	ZeroMemory(this->m_MenuInfos, sizeof(this->m_MenuInfos));
	ZeroMemory(this->m_uMenuCount, sizeof(this->m_uMenuCount));

	g_pMenuManager = this;
}

MenuManager::~MenuManager()
{
	g_pMenuManager = NULL;
}

MenuManager* MenuManager::GetInstance()
{
	return g_pMenuManager;
}

bool MenuManager::Initialize()
{
	uint uCount = 0;

	wcsncpy_s(this->m_sMainMenus[uCount++], TEXT("控制(&C)"), NameLen);
	wcsncpy_s(this->m_sMainMenus[uCount++], TEXT("选项(&O)"), NameLen);
	wcsncpy_s(this->m_sMainMenus[uCount++], TEXT("帮助(&H)"), NameLen);

	this->PushMenu(0, TEXT("启动服务(&S)"), 
		[=](ServiceStatus s) {
			if (s == SS_Stopped) return true;

			return false;
		},OnStartClick);

	this->PushMenu(0, TEXT("停止服务(&T)"),
		[=](ServiceStatus s) {
			if (s == SS_Running) return true;

			return false;
		}, OnStopClick);

	this->PushMenu(0, TEXT("-"), NULL, NULL);
	this->PushMenu(0, TEXT("重新加载配置(&C)"), NULL, OnReloadCfgClick);
	this->PushMenu(0, TEXT("清除日志(&C)"), NULL, OnClearLogClick);
	this->PushMenu(0, TEXT("退出(&C)"), NULL, OnQuitClick);

	this->PushMenu(1, TEXT("基础设置(&B)"), NULL, OnBaseOptionClick);
	this->PushMenu(1, TEXT("安全设置(&S)"), NULL, OnSafeOptionClick);

	this->PushMenu(2, TEXT("关于(&A)"), NULL, OnAboutClick);

	
	this->m_MainMenu.CreateMenu();

	for (uint i = 0; i < MainMenuCountMax; i++)
	{
		if (this->m_uMenuCount[i] == 0) continue;

		this->m_MainChilds[i].CreateMenu();

		this->m_MainMenu.AppendMenu(MF_STRING | MF_POPUP, (UINT_PTR)this->m_MainChilds[i].m_hMenu, this->m_sMainMenus[i]);
	}

	for (uint i = 0; i < MainMenuCountMax; i++)
	{
		if (this->m_uMenuCount[i] == 0) continue;

		CMenu* pSub = this->m_MainMenu.GetSubMenu(i);

		if (pSub == NULL)
		{
			ErrorLog(TEXT("创建菜单失败，未获取到子菜单[%d]."), i);
			return false;
		}

		for (uint j = 0; j < SubMenuCountMax; j++)
		{
			PMenuInfo pMenuInfo = &this->m_MenuInfos[i][j];

			if (wcsncmp(pMenuInfo->sName, TEXT(""), NameLen) == 0) break;
			
			if (wcsncmp(pMenuInfo->sName, TEXT("-"), NameLen) == 0)
			{
				pSub->AppendMenu(MF_SEPARATOR, 0, TEXT(""));
			}
			else
			{
				pSub->AppendMenu(MF_STRING | MF_ENABLED, this->m_MenuInfos[i][j].uId, this->m_MenuInfos[i][j].sName);
			}
		}
	}

	g_pServerFrameDlg->SetMenu(&this->m_MainMenu);

	return true;
}

bool MenuManager::PushMenu(uint uIndex, wchar* sName, PFNEnableCheck pfEnableCheck, PFNOnClick pfOnClick)
{
	if (uIndex >= MainMenuCountMax)
	{
		ErrorLog(TEXT("插入菜单失败，索引[%d]超出范围[%d]."), uIndex, MainMenuCountMax);
		return false;
	}

	if (this->m_uMenuCount[uIndex] >= SubMenuCountMax)
	{
		ErrorLog(TEXT("插入菜单失败，索引[%d]子菜单已满[%d]."), uIndex, SubMenuCountMax);
		return false;
	}

	PMenuInfo pMenuInfo = &this->m_MenuInfos[uIndex][this->m_uMenuCount[uIndex]];

	pMenuInfo->uId = MenuBaseId + uIndex * SubMenuCountMax + this->m_uMenuCount[uIndex];
	wcsncpy_s(pMenuInfo->sName, sName, NameLen);
	pMenuInfo->pfEnableCheck = pfEnableCheck;
	pMenuInfo->pfOnClick = pfOnClick;

	this->m_uMenuCount[uIndex]++;

	return true;
}

void MenuManager::OnStatusChange(ServiceStatus s)
{
	CMenu* pMainMenu = g_pServerFrameDlg->GetMenu();

	if (pMainMenu == NULL)
	{
		ErrorLog(TEXT("获取主菜单失败"));
		return;
	}

	for (uint i = 0; i < MainMenuCountMax; i++)
	{
		if (this->m_uMenuCount[i] == 0) continue;

		CMenu* pSubMenu = pMainMenu->GetSubMenu(i);

		if (pSubMenu == NULL)
		{
			ErrorLog(TEXT("设置状态时，获取子菜单[%d]失败!"), i);
			continue;
		}

		for (uint j = 0; j < SubMenuCountMax; j++)
		{
			PMenuInfo pMenuInfo = &this->m_MenuInfos[i][j];

			if (pMenuInfo->pfEnableCheck == NULL) continue;

			if (pMenuInfo->pfEnableCheck(s) == false)
			{
				pSubMenu->EnableMenuItem(pMenuInfo->uId, MF_DISABLED | MF_GRAYED);
			}
			else
			{
				pSubMenu->EnableMenuItem(pMenuInfo->uId, MF_ENABLED);
			}
		}
	}
	//mainMenu.GetSubMenu(0)->EnableMenuItem(5, MF_DISABLED | MF_GRAYED);

	/*
	//mainMenu.SET
	if (EnableMenuItem(GetMenu()->m_hMenu, 5, MF_DISABLED|MF_BYCOMMAND|MF_GRAYED) == TRUE)
	{
		MessageBox(L"11");
	}
	else
	{

		wchar sTemp[111];
		_stprintf_s(sTemp, TEXT("%d"), GetLastError());
		MessageBox(sTemp);
	}
	*/

	//this->GetDlgItem(5)->EnableWindow(FALSE);
}

void MenuManager::OnClick(uint uId)
{
	uint uMainId = (uId - MenuBaseId) / SubMenuCountMax;

	uint uSubId = (uId - MenuBaseId) % SubMenuCountMax;

	if (uMainId >= MainMenuCountMax || uSubId >= SubMenuCountMax)
	{
		ErrorLog(TEXT("错误，点击菜单[%d-%d-%d]失败，超出限制!"), uId, uMainId, uSubId);
		return;
	}

	PMenuInfo pMenuInfo = &this->m_MenuInfos[uMainId][uSubId];

	if (pMenuInfo->pfOnClick == NULL)
	{
		ErrorLog(TEXT("错误，点击菜单[%d-%d-%d]失败，未配置触发事件!"), uId, uMainId, uSubId);
		return;
	}

	pMenuInfo->pfOnClick();
}
