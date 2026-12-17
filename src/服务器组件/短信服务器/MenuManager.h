/*****************************************************************
* File Name		: MenuManager.h
* Description	: 
* Author		: 
* Date			: 2021-01-17 16:14:59
*****************************************************************/
#ifndef MenuManager_H_2021_01_17_16_14_59
#define MenuManager_H_2021_01_17_16_14_59



class MenuManager
{
public:
	MenuManager();
	~MenuManager();

public:
	static MenuManager* GetInstance();

	bool Initialize();

	bool PushMenu(uint uIndex, wchar * sName, PFNEnableCheck pfEnableCheck, PFNOnClick pfOnClick);

	void OnStatusChange(ServiceStatus s);

	void OnClick(uint uId);

private:
	CMenu								m_MainMenu;
	CMenu								m_MainChilds[MainMenuCountMax];
	wchar								m_sMainMenus[MainMenuCountMax][NameLen];
	MenuInfo							m_MenuInfos[MainMenuCountMax][SubMenuCountMax];
	uint								m_uMenuCount[MainMenuCountMax];
};




#endif
