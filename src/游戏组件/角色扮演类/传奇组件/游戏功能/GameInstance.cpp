#include "../stdafx.h"



bool InitializeGlobalData()
{
	InfoLog(TEXT("正在初始化全局数据"));

	GameGlobalData* p = GNew GameGlobalData();

	if (p == NULL)
	{
		ErrorLog(TEXT("全局数据管理模块初始化失败，内存分配失败"));
		return false;
	}

	return p->Initialize();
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

	return p->Initialize();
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

	return p->Initialize();
}

bool InitializeGameRoleDBManager()
{
	InfoLog(TEXT("正在初始化角色数据管理模块"));

	//创建目录，如果不存在
	FileSystem::CreateFileDirectory(Databases_RoleDB_DBFileFormats);
	FileSystem::CreateFileDirectory(Databases_RoleDB_DBFileBakFormats);

	GameRoleDB* p = GNew GameRoleDB();

	if (p == NULL)
	{
		ErrorLog(TEXT("角色数据模块初始化失败，内存分配失败"));
		return false;
	}

	return p->Initialize();
}


bool InitGameAllModules()
{
	bool bRet = true;

	//初始化单位管理模块
	bRet = bRet && InitializeGameUnitManager();

	//初始化全局数据
	bRet = bRet && InitializeGlobalData();

	//初始化全局数据
	bRet = bRet && InitializeGameSceneManager();

	//初始化全局数据
	bRet = bRet && InitializeGameRoleDBManager();

	return bRet;
}

void UnInitGameAllModules()
{
	GameGlobalData* pGameGlobalData = GameGlobalData::GetInstance();
	SafeDelete(pGameGlobalData);

	//GameSceneManager
}