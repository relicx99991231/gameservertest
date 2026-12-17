#include "../stdafx.h"

bool InitializeGameMemoryManager()
{
	InfoLog(TEXT("正在初始化内存管理模块"));

	GameMemoryManager* p = GNew GameMemoryManager();

	if (p == NULL)
	{
		ErrorLog(TEXT("内存管理模块初始化失败，内存分配失败"));
		return false;
	}

	if (p->Initialize() == false)
	{
		ErrorLog(TEXT("内存管理模块初始化失败"));
		return false;
	}

	return true;
}

bool InitializeGlobalData()
{
	InfoLog(TEXT("正在初始化全局数据"));

	GameGlobalData* p = GNew GameGlobalData();

	if (p == NULL)
	{
		ErrorLog(TEXT("全局数据管理模块初始化失败，内存分配失败"));
		return false;
	}

	if (p->Initialize() == false)
	{
		ErrorLog(TEXT("全局数据管理模块初始化失败"));
		return false;
	}

	return true;
}

bool InitializeGameUnitManager()
{
	InfoLog(TEXT("正在初始化单位管理模块"));

	GameUnitManager* p = GNew GameUnitManager();

	if (p == NULL)
	{
		ErrorLog(TEXT("单位管理模块初始化失败，内存分配失败"));
		return false;
	}

	if (p->Initialize() == false)
	{
		ErrorLog(TEXT("单位管理模块初始化失败"));
		return false;
	}

	return true;
}

bool InitializeGameSceneManager()
{
	InfoLog(TEXT("正在初始化场景管理模块"));

	GameSceneManager* p = GNew GameSceneManager();

	if (p == NULL)
	{
		ErrorLog(TEXT("场景管理模块初始化失败，内存分配失败"));
		return false;
	}

	if (p->Initialize() == false)
	{
		ErrorLog(TEXT("场景管理模块初始化失败"));
		return false;
	}

	return true;
}

bool InitGameAllModules()
{
	bool bRet = true;

	//初始化内存管理模块
	bRet = bRet && InitializeGameMemoryManager();

	//初始化全局数据
	bRet = bRet && InitializeGlobalData();

	//初始化单位管理模块
	bRet = bRet && InitializeGameUnitManager();

	//初始化游戏场景
	bRet = bRet && InitializeGameSceneManager();

	return bRet;
}

void UnInitGameAllModules()
{
	GameGlobalData* pGameGlobalData = GameGlobalData::GetInstance();
	SafeDelete(pGameGlobalData);

	//GameSceneManager
}