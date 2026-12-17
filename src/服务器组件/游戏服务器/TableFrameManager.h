/*****************************************************************
* File Name		: TableFrameManager.h
* Description	: 
* Author		: 
* Date			: 2023-04-27 16:14:43
*****************************************************************/
#ifndef TableFrameManager_H_2023_04_27_16_14_43
#define TableFrameManager_H_2023_04_27_16_14_43





/*
 * 游戏启动，加载数据，创建桌子，初始化桌子。
 * 玩家登陆，登陆成功，查找有空位桌子，进入，广播进入，等待玩家发送场景消息，玩家准备。
 * 所有人准备，游戏开始（游戏开始根据具体游戏设定，某些游戏不需要处理开始，比如满足一定人数（准备或者没有准备），游戏会自动开始，也就是那些游戏从桌子创建起，就是开始状态）
 * 游戏结束。

 * 玩家请求离开，根据游戏类型，判断是否支持强制离开（以及离开时某些游戏数据的处理，比如押注，比如场景遗留子弹）
 * 
 * 
 * 
 * 
 * 
 * 房间分配桌子方式：
 *		1.自动分配玩家进入桌子
 *		2.由登录信息携带的桌子ID进入（匹配服务器请求游戏服务器分配一个空闲桌子Id）
 * 
 * 桌子开始方式：
 *		1.所有玩家准备好，游戏则开始
 *		2.指定数量的玩家准备好，倒计时结束则开始。
 *		2.进入游戏，准备好则开始
 *		3.进入游戏，倒计时结束则开始
 * 
 * 
 * 
 * 
 * 
 */


typedef std::map<ushort, TableFrame*>		TableFrameMap;

class TableFrameManager
{
private:
	TableFrameMap							m_mapTables;

	HINSTANCE								m_hModule;
	IModuleInterface *						m_pIModuleInterface;

public:
	TableFrameManager();

	~TableFrameManager();

	static TableFrameManager* GetInstance();

	bool Initialize()
	{
		bool bRet = this->InitTables();

		if (bRet == true)
		{
			PFrameService->m_ModuleRule.uDataSize = this->m_pIModuleInterface->GetUserDataSize();
			PFrameService->m_ModuleRule.uDataVersion = this->m_pIModuleInterface->GetUserDataVersion();
			PFrameService->m_ModuleRule.uStoreKeepSize = this->m_pIModuleInterface->GetUserDataStoreKeep();
		}

		return bRet;
	}

	bool InitTables()
	{
		this->m_hModule = LoadLibF(PFrameService->m_GameServerRule.sModuleName);

		if (this->m_hModule == NULL)
		{
			ErrorLog(TEXT("加载游戏[%s]模块[%s]失败"), PFrameService->m_GameRuntimeConfig.sName, PFrameService->m_GameServerRule.sModuleName);
			return false;
		}

		LPFN_CreateModuleInterface lpfnCreateModuleInterface = (LPFN_CreateModuleInterface)DllLoaderEngine->NGetProcAddress(this->m_hModule, CreateModuleInterfaceName);

		if (lpfnCreateModuleInterface == NULL)
		{
			ErrorLog(TEXT("加载游戏[%s]模块[%s]失败, 接口地址未获取到"), PFrameService->m_GameRuntimeConfig.sName, PFrameService->m_GameServerRule.sModuleName);
			return false;
		}

		IModuleInterface* pIModuleInterface = lpfnCreateModuleInterface(LoggerEngine);

		if (pIModuleInterface == NULL)
		{
			ErrorLog(TEXT("游戏[%s]模块[%s] 创建场景实例失败"), PFrameService->m_GameRuntimeConfig.sName, PFrameService->m_GameServerRule.sModuleName);
			return false;
		}

		for (ushort i = 1; i <= PFrameService->m_GameServerRule.usTableCount; i++)
		{
			ITableFrameSink* pITableFrameSink = pIModuleInterface->CreateTableFrameSink();

			if (pITableFrameSink == NULL)
			{
				ErrorLog(TEXT("游戏[%s]模块[%s] 创建桌子实例失败"), PFrameService->m_GameRuntimeConfig.sName, PFrameService->m_GameServerRule.sModuleName);
				return false;
			}

			TableFrame* pTable = GNew TableFrame(pITableFrameSink, i, PFrameService->m_GameServerRule.usTableUserCount);

			if (pTable == NULL)
			{
				ErrorLog(TEXT("游戏[%s]模块[%s] 创建桌子[%d]失败"), PFrameService->m_GameRuntimeConfig.sName, PFrameService->m_GameServerRule.sModuleName, i);
				return false;
			}

			if (pITableFrameSink->Initialize(pTable) == false)
			{
				ErrorLog(TEXT("游戏[%s]模块[%s] 桌子[%d]初始化失败"), PFrameService->m_GameRuntimeConfig.sName, PFrameService->m_GameServerRule.sModuleName, i);
				return false;
			}

			if (TableFrameManager::GetInstance()->InsertTable(i, pTable) == false)
			{
				return false;
			}
		}

		this->m_pIModuleInterface = pIModuleInterface;

		return true;
	}

public:
	bool InsertTable(ushort usTableId, TableFrame* pTable)
	{
		if (this->FindTable(usTableId) != NULL)
		{
			NormalLog(Log_TableFrameError, TEXT("桌子[%d]插入失败，已经存在相同桌子"), usTableId);
			return false;
		}

		this->m_mapTables[usTableId] = pTable;

		return true;
	}

	TableFrame* FindTable(ushort usTableId)
	{
		auto iter = this->m_mapTables.find(usTableId);

		if (iter == this->m_mapTables.end())
		{
			return NULL;
		}

		return iter->second;
	}

	TableFrame* FindCanSitTable()
	{
		for (auto iter = this->m_mapTables.begin(); iter != this->m_mapTables.end(); iter++)
		{
			TableFrame* pScene = iter->second;

			if (pScene->CanEnter() == false) continue;

			return pScene;
		}

		return NULL;
	}

	void CheckTableStart()
	{
		for (auto iter = this->m_mapTables.begin(); iter != this->m_mapTables.end(); iter++)
		{
			TableFrame* pTable = iter->second;

			pTable->CheckStart();
		}
	}

	void OnDispatchUser(GameUser* pGameUser)
	{
		//查找空闲桌子
		//插入玩家

		TableFrame* pTable = this->FindCanSitTable();

		if (pTable == NULL)
		{
			//这里可以考虑让玩家离线
			return;
		}

		pTable->OnUserEnter(pGameUser);
	}
};


#endif
