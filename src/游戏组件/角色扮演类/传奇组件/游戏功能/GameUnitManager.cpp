#include "../stdafx.h"


GameUnitManager* g_pGameUnitManager = NULL;

GameUnitManager::GameUnitManager()
{
	ZeroMemory(this->m_pNPCs, sizeof(this->m_pNPCs));
	ZeroMemory(this->m_pMonster, sizeof(this->m_pMonster));

	InitListHead(&this->m_lhIdleMonsters);

	this->m_pThread = NULL;

	g_pGameUnitManager = this;
}

GameUnitManager::~GameUnitManager()
{
	SafeDelete(this->m_pThread);

	for (uint i = 1; i <= GameMonsterCountMax; i++)
	{
		SafeDelete(this->m_pMonster[i - 1]);
	}

	g_pGameUnitManager = NULL;
}

GameUnitManager* GameUnitManager::GetInstance()
{
	return g_pGameUnitManager;
}

bool GameUnitManager::Initialize()
{
	uint uHashShift = 12;
	uint uHashSize = 0xffffffffU >> uHashShift;
	uint uAllocNum = 10;

	bool bRet = this->m_mapRoles.Initialize(uHashSize, uHashShift, uAllocNum);

	if (bRet == false)
	{
		ErrorLog(TEXT("单位管理模块初始化失败，角色表初始化错误"));
		return false;
	}

	this->m_pThread = GNew Thread([this]() {
		this->RoleTickEventThread();
		});

	if (this->m_pThread == NULL)
	{
		ErrorLog(TEXT("单位管理模块初始化失败 线程创建失败."));
		return false;
	}

	if (this->m_pThread->Start() == false)
	{
		ErrorLog(TEXT("单位管理模块初始化失败 线程启动失败."));
		return false;
	}

	for (uint i = 1; i <= GameMonsterCountMax; i++)
	{
		GameMonster* pMon = GNew GameMonster(i);

		if (pMon == NULL)
		{
			return false;
		}

		if (this->AddUnit(i, UnitKind_Monster, pMon) == false)
		{
			return false;
		}

		GameMemoryManager::GetInstance()->ReleaseIdleMonster(pMon);
	}

	return bRet;
}

bool GameUnitManager::AddUnit(uint uId, uint uKindId, GameUnit * pUnit)
{
	Locker* pLock = NULL;

	switch (uKindId)
	{
	case UnitKind_Monster:
		{
			pLock = &this->m_lockerMonster;

			pLock->Lock();

			if (uId <= 0 || uId > GameMonsterCountMax || this->m_pMonster[uId - 1] != NULL)
			{
				goto _err_exit;
			}

			this->m_pMonster[uId - 1] = (GameMonster*)pUnit;
		}
		break;
	case UnitKind_NPC:
		break;
	case UnitKind_Role:
		{
			pLock = &this->m_lockerRole;

			pLock->Lock();

			auto iter = this->m_mapRoles.find(uId);

			if (iter == this->m_mapRoles.end())
			{
				this->m_mapRoles[uId] = pUnit;
			}
			else
			{
				goto _err_exit;
			}
		}
		break;
	case UnitKind_Slave:
		break;
	}

	if (pLock) pLock->UnLock();

	return true;

_err_exit:
	if (pLock) pLock->UnLock();
	FatalLog(TEXT("添加单位失败，不应该存在此错误，单位[%d-%d]重复使用"), uId, uKindId);
	return false;
}

GameUnit* GameUnitManager::FindUnit(int uId, uint uKind)
{
	GameGlobalData* pGlobal = GameGlobalData::GetInstance();

	GameUnit* pResult = NULL;

	switch (uKind)
	{
	case UnitKind_Monster:
		{
			this->m_lockerMonster.Lock();

			if (uId > 0 && uId <= GameMonsterCountMax)
			{
				pResult = this->m_pMonster[uId - 1];
			}

			this->m_lockerMonster.UnLock();
		}
		break;
	case UnitKind_NPC:
		{
			this->m_lockerNPC.Lock();

			if (uId < GameNPCCountMax)
			{
				pResult = this->m_pNPCs[uId];
			}

			this->m_lockerNPC.UnLock();
		}
		break;
	case UnitKind_Role:
		{
			this->m_lockerRole.Lock();

			auto iter = this->m_mapRoles.find(uId);

			if (iter != this->m_mapRoles.end())
			{
				if (((GameRole *)(iter->second))->IsDataReady())
				{
					pResult = iter->second;
				}
			}

			this->m_lockerRole.UnLock();
		}
		break;
	case UnitKind_Slave:
		break;
	}

	return pResult;
}

GameRole* GameUnitManager::FindRoleInstance(int uId, bool bCreate)
{
	GameRole* pRole = NULL;

	this->m_lockerRole.Lock();

	auto iter = this->m_mapRoles.find(uId);

	if (iter != this->m_mapRoles.end())
	{
		pRole = (GameRole*)(iter->second);
	}

	this->m_lockerRole.UnLock();

	if (pRole == NULL && bCreate == true)
	{
		pRole = GameMemoryManager::GetInstance()->AllocIdleRole();

		if (pRole == NULL)
		{
			return NULL;
		}

		pRole->SetUnitId(uId);

		if (this->AddUnit(uId, UnitKind_Role, pRole) == false)
		{
			FatalLog(TEXT("查找角色信息失败，严重的代码异常，不应该存在此错误"));
			SafeDelete(pRole);
			return NULL;
		}

		pRole->SetDataLoadStatus(DLS_None);

		this->PrepareRoleData(pRole);
	}

	return pRole;
}

void GameUnitManager::PrepareRoleData(GameRole* pRole)
{
	uint64 u64DataLoadTick = pRole->GetDataLoadTick();

	if ((u64DataLoadTick + 5000LL) > GetTickCount64R()) return;
	
	FileReq_LoadRoleData Req;
	ZeroMemory(&Req, sizeof(Req));

	Req.uRoleId = pRole->GetUnitId();

	if (FileEngine->SendFileRequest(FileRequest_LoadRoleData, &Req, sizeof(Req)))
	{
		pRole->SetDataLoadStatus(DLS_Loading);
	}
}

void GameUnitManager::OnRoleDataLoadSuccess(uint uRoleId, byte cbNewRole, byte * cbRoleData)
{
	GameRole* pRole = this->FindRoleInstance(uRoleId);

	if (pRole == NULL)
	{
		FatalLog(TEXT("角色数据加载代码存在错误，不应该出现此处逻辑"));
		return;
	}

	if (pRole->IsDataReady())
	{
		FatalLog(TEXT("角色数据加载代码存在错误，不应该出现此处逻辑"));
		return;
	}

	if (pRole->InitFromSaveData(cbRoleData))
	{
		pRole->SetDataLoadStatus(DLS_LoadSuccess);

		pRole->JoinScene();
	}
	else
	{
		pRole->SetDataLoadStatus(DLS_LoadFailure);
	}
}

void GameUnitManager::OnRoleDataLoadFailure(uint uRoleId)
{
	GameRole* pRole = this->FindRoleInstance(uRoleId);

	if (pRole == NULL)
	{
		FatalLog(TEXT("角色数据加载代码存在错误，不应该出现此处逻辑"));
		return;
	}

	pRole->SetDataLoadStatus(DLS_LoadFailure);
}

void GameUnitManager::OnRoleDataSaveSuccess(uint uRoleId)
{

}

void GameUnitManager::OnRoleDataSaveFailure(uint uRoleId)
{

}



void GameUnitManager::RoleTickEventThread()
{
	uint64 u64TickCurr = GetTickCount64R();

	this->m_ctxInfo.locker.Lock();

	ListHead* plhEventList = ListRemoveAll(&this->m_ctxInfo.list);

	this->m_ctxInfo.locker.UnLock();

	ListHead* plhPushBackEvents = NULL;

	while (plhEventList)
	{
		ListHead* plhEvent = plhEventList;
		plhEventList = plhEventList->Next;

		if (plhEvent == plhEventList)
		{
			plhEventList = NULL;
		}
		else
		{
			ListDel(plhEvent);
		}

		PUnitTickEvent pEvent = ListEntry(plhEvent, UnitTickEvent, lhEvent);

		bool bNotReExecute = true;

		if (pEvent->u64DelayDeal < u64TickCurr)
		{
			/*
			switch (pEvent->eType)
			{
			case UnitEvent_DelayPrepareData:
				{
					CommandReq_PrepareRoleData Req;
					ZeroMemory(&Req, sizeof(Req));

					Req.uRoleId = pEvent->uUnitId;

					CommandEngine->SendCommand(CommandRequest_PrepareRoleData, &Req, sizeof(Req));
				}
				break;
			case UnitEvent_DelayEnterScene:
				{
					CommandReq_UnitEnterScene Req;
					ZeroMemory(&Req, sizeof(Req));

					Req.uUnitId = pEvent->uUnitId;
					Req.uUnitKind = pEvent->uKindId;

					CommandEngine->SendCommand(CommandRequest_UnitEnterScene, &Req, sizeof(Req));
				}
				break;

			}
			*/
		}
		else
		{
			bNotReExecute = false;
		}

		if (bNotReExecute == false)
		{
			if (plhPushBackEvents == NULL)
			{
				plhPushBackEvents = &pEvent->lhEvent;
			}
			else
			{
				ListAddTail(&pEvent->lhEvent, plhPushBackEvents);
			}
		}
		else
		{
			SafePDelete(pEvent);
		}
	}

	if (plhPushBackEvents != NULL)
	{
		this->m_ctxInfo.locker.Lock();

		ListAddListHead(plhPushBackEvents, &this->m_ctxInfo.list);

		this->m_ctxInfo.locker.UnLock();
	}

	uint64 u64TickDis = GetTickCount64R() - u64TickCurr;

	if (u64TickDis < 30)
	{
		Waiting(30);
	}
	else
	{
		Waiting(0);
	}
}