#include "stdafx.h"

GameLogic* g_pGameLogic = NULL;


GameLogic::GameLogic()
{
	this->m_pITableFrame = NULL;

	g_pGameLogic = this;
}

GameLogic::~GameLogic()
{

}

void GameLogic::Initialize(ITableFrame * pITableFrame)
{
	this->m_pITableFrame = pITableFrame;

	this->Clear();

	if (InitGameAllModules() == false)
	{
		ErrorLog(TEXT("游戏模块初始化失败"));
		return;
	}

	this->m_pITableFrame->SetGameTimer(TimerId_LogicBase, 1000, INFINITE);
}

void GameLogic::Reset()
{
	for (ushort i = 0; i < GamePlayerMax; i++)
	{
		this->m_GamePlayers[i].Reset();
	}
}

void GameLogic::Clear()
{
	for (ushort i = 0; i < GamePlayerMax; i++)
	{
		this->m_GamePlayers[i].Clear();
	}
}

bool GameLogic::OnGameMessage(ushort usMsgId, pvoid pvData, ushort usDataSize, IGameUserItem* pIUserItem)
{
	bool bSuccess = false;

	ushort usChairId = pIUserItem->GetChairId();


	switch (usMsgId)
	{
	case CMD_C_GameRoleInfo:
		{
			this->OnReqGameRoleInfo(pIUserItem);
		}
		break;
	case CMD_C_CreateGameRole:
		{
			ASSERT(usDataSize == sizeof(CMDReqCreateGameRole));

			if (usDataSize != sizeof(CMDReqCreateGameRole)) return false;

			PCMDReqCreateGameRole pReq = (PCMDReqCreateGameRole)pvData;

			pReq->Create();

			this->OnReqCreateGameRole(pReq, pIUserItem);
		}
		break;
	case CMD_C_JoinGame:
		{
			ASSERT(usDataSize == sizeof(CMDReqJoinGame));

			if (usDataSize != sizeof(CMDReqJoinGame)) return false;

			PCMDReqJoinGame pReq = (PCMDReqJoinGame)pvData;

			this->OnReqJoinGame(pReq, pIUserItem);
		}
		break;
	case CMD_C_GameUnitMove:
		{
			ASSERT(usDataSize == sizeof(CMDReqGameUnitMove));

			if (usDataSize != sizeof(CMDReqGameUnitMove)) return false;

			PCMDReqGameUnitMove pReq = (PCMDReqGameUnitMove)pvData;

			this->OnReqGameUnitMove(pReq, pIUserItem);
		}
		break;
	case CMD_C_GameUnitAttack:
		{
			ASSERT(usDataSize == sizeof(CMDReqGameUnitAttack));

			if (usDataSize != sizeof(CMDReqGameUnitAttack)) return false;

			PCMDReqGameUnitAttack pReq = (PCMDReqGameUnitAttack)pvData;

			this->OnReqGameUnitAttack(pReq, pIUserItem);
		}
		break;
	}




	return false;
}

bool GameLogic::OnGameTimer(uint uTimerId)
{
	bool bRet = false;

	switch (uTimerId)
	{
	case TimerId_LogicBase:
		break;
	}

	return bRet;
}

bool GameLogic::OnGameCommand(uint uCommandId, pvoid pData, ushort usDataSize)
{
	bool bRet = true;

	switch (uCommandId)
	{
	case CommandId_RoleLeave:
		{
			ASSERT(usDataSize == sizeof(GameCommandRoleLeave));

			if (usDataSize != sizeof(GameCommandRoleLeave)) return false;

			PGameCommandRoleLeave pCmd = (PGameCommandRoleLeave)pData;

			//this->OnGameCommandRoleLeave(pCmd);
		}
		break;
	default:
		bRet = false;
	}

	return bRet;
}

void GameLogic::OnGameScene(IGameUserItem * pIUserItem)
{
	ushort usChairId = pIUserItem->GetChairId();

	GamePlayer* pGamePlayer = &this->m_GamePlayers[usChairId];

	this->m_pITableFrame->SendGameScene(pIUserItem->GetConnInfo(), NULL, 0);
}

void GameLogic::SendConnNotice(PConnInfo pConn, const wchar* sMsg, uint uFlag)
{
	CMDRepNotice Rep = { 0 };
#pragma warning(disable: 4996)
	wcsncpy((wchar*)Rep.sMsgs, sMsg, GameNoticeLen);
#pragma warning(default: 4996)
	Rep.uFlags = uFlag;
}

bool GameLogic::OnReqGameRoleInfo(IGameUserItem* pIUserItem)
{
	ushort usChairId = pIUserItem->GetChairId();

	GamePlayer* pGamePlayer = &this->m_GamePlayers[usChairId];

	PRoleGameDatas pRoleDatas = pGamePlayer->GetRoleGameDatas();

	CMDRepGameRoles Rep = { 0 };

	Rep.cbGaming = pGamePlayer->IsGaming() ? 1 : 0;
	Rep.cbChoosedRoleIndex = pGamePlayer->GetChoosedRoleIndex();

	for (uint i = 0; i < GameRoleCountMax; i++)
	{
		PRoleGameData pTemp = &pRoleDatas->datas[i];

		if (pTemp->id.uId == 0) continue;

		PCMDRepGameRoleInfo pRoleInfo = &Rep.roles[i];

		pTemp->id.ToNet(&pRoleInfo->id);
		pTemp->base.ToNet(&pRoleInfo->base);
		pTemp->level.ToNet(&pRoleInfo->level);

		Rep.roles[i].u64CreateDate = pTemp->u64CreateDate;
		Rep.roles[i].u64TotalOnlineTime = pTemp->u64TotalOnlineTime;
	}

	this->m_pITableFrame->SendGameMessage(pIUserItem->GetConnInfo(), CMD_S_GameRoleInfo, &Rep, sizeof(Rep));

	return true;
}

bool GameLogic::OnReqCreateGameRole(PCMDReqCreateGameRole pReq, IGameUserItem* pIUserItem)
{
	ushort usChairId = pIUserItem->GetChairId();

	GamePlayer* pGamePlayer = &this->m_GamePlayers[usChairId];

	if (pGamePlayer->IsGaming())
	{
		//发送错误提示
		this->SendConnNotice(pIUserItem->GetConnInfo(), TEXT("当前正在游戏中，无法创建角色！"), NoticeFlag_Alert);
		return true;
	}

	if (pGamePlayer->CanCreateRole() == false)
	{
		//发送错误提示
		this->SendConnNotice(pIUserItem->GetConnInfo(), TEXT("无法再创建更多角色！"), NoticeFlag_Alert);
		return true;
	}


	PRoleGameDatas pRoleDatas = pGamePlayer->GetRoleGameDatas();

	GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

	PGlobalConstants pGlobalConstants = pGlobalData->GetGlobalConstants();
	PRoleGenRule pGen = pGlobalData->GetRoleGenRule();

	uint uSceneId = pGlobalConstants->scene.GetBaseScene();

	PSceneConfig pSceneConfig = pGlobalData->GetSceneConfig(uSceneId);

	for (uint i = 0; i < GameRoleCountMax; i++)
	{
		if (pRoleDatas->datas[i].id.uId != 0) continue;
		
		RoleGameData data = { 0 };

		data.id.uId = pIUserItem->GetUserId() * 10 + i;
		data.id.uKind = UnitKind_Role;

		data.base.uModelId = pReq->uModelId;
		data.base.cbSex = pReq->cbSex;
		wcsncpy_s(data.base.sName, (wchar *)pReq->sRoleName, GameUnitNameLen);

		data.map.uSceneId = uSceneId;
		data.map.u64RepId = pGlobalConstants->scene.cbBaseSceneRep == 0 ? 0 : data.id.uId;
		data.map.uHomeSceneId = uSceneId;

		data.pos.uDir = Direction_T;
		data.pos.vecPos.x = -1;
		data.pos.vecPos.y = -1;

		data.level.u64Level = pGen->u64LevelDefault;
		data.level.u64Exps = 0;

		data.goods.uUnlockBagSize = pGen->uUnlockBagSize;
		data.goods.uUnlockStoreSize = pGen->uUnlockStoreSize;

		//创建物品


		data.u64CreateDate = GetTimeCurrentR();

		pRoleDatas->datas[i] = data;

		this->OnReqGameRoleInfo(pIUserItem);

		return true;
	}

	//发送错误提示
	this->SendConnNotice(pIUserItem->GetConnInfo(), TEXT("角色创建失败，请联系管理员！"), NoticeFlag_Alert);

	return true;
}

bool GameLogic::OnReqJoinGame(PCMDReqJoinGame pReq, IGameUserItem* pIUserItem)
{
	ushort usChairId = pIUserItem->GetChairId();

	GamePlayer* pGamePlayer = &this->m_GamePlayers[usChairId];

	byte cbIndex = pReq->cbRoleIndex;

	if (pGamePlayer->IsGaming())
	{
		cbIndex = pGamePlayer->GetChoosedRoleIndex();
	}

	if (cbIndex == 0 || cbIndex > GameRoleCountMax)
	{
		return true;
	}

	PRoleGameDatas pRoleGameDatas = pGamePlayer->GetRoleGameDatas();

	if (pRoleGameDatas->datas[cbIndex - 1].id.uId == 0)
	{
		this->SendConnNotice(pIUserItem->GetConnInfo(), TEXT("客户端数据异常，请退出或者更新客户端！"), NoticeFlag_Alert | NoticeFlag_Quit);
		return true;
	}

	PRoleGameData pRoleData = &pRoleGameDatas->datas[cbIndex - 1];

	GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

	GameScene* pScene = NULL;
	bool bHasOnline = false;

	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pRoleData->id.uId, pRoleData->id.uKind);

	if (pUnit == NULL)
	{
		//开始创建单位
		UnitBuildInfo build = { 0 };
		build.id = pRoleData->id;
		build.base = pRoleData->base;

		build.map = pRoleData->map;
		build.pos = pRoleData->pos;

		build.level = pRoleData->level;
		build.goods = pRoleData->goods;

		pUnit = pGMM->AllocIdleUnit();

		if (pUnit == NULL)
		{
			this->SendConnNotice(pIUserItem->GetConnInfo(), TEXT("进入游戏失败，服务器繁忙，请稍后再试！"), NoticeFlag_Alert | NoticeFlag_Quit);
			return true;
		}

		if (pUnit->Build(&build) == false)
		{
			pGMM->ReleaseIdleUnit(pUnit);

			this->SendConnNotice(pIUserItem->GetConnInfo(), TEXT("进入游戏失败，服务器繁忙，请稍后再试！！"), NoticeFlag_Alert | NoticeFlag_Quit);
			return true;
		}

		pScene = GameSceneManager::GetInstance()->GetActiveScene(build.map.uSceneId, build.map.u64RepId);

		if (pScene == NULL)
		{
			this->SendConnNotice(pIUserItem->GetConnInfo(), TEXT("进入游戏失败，服务器繁忙，请稍后再试！！！"), NoticeFlag_Alert | NoticeFlag_Quit);
			return true;
		}

		pScene->Lock();

		pScene->OnUnitEnter(pUnit, {build.pos.vecPos.x, build.pos.vecPos.y, 0});
	}
	else
	{
		//上线
		GameScene* pScene = pUnit->LockScene();

		if (pScene == NULL)
		{
			this->SendConnNotice(pIUserItem->GetConnInfo(), TEXT("游戏数据异常，请联系管理员！"), NoticeFlag_Alert | NoticeFlag_Quit);
			return true;
		}

		bHasOnline = true;
	}

	GameController controller = { 0 };
	controller.id = pRoleData->id;
	controller.usChairId = usChairId;
	controller.conn = *pIUserItem->GetConnInfo();

	pScene->OnUnitOnline(pUnit, &controller, bHasOnline);

	return true;
}

bool GameLogic::OnReqGameUnitMove(PCMDReqGameUnitMove pReq, IGameUserItem* pIUserItem)
{
	return false;
}

bool GameLogic::OnReqGameUnitAttack(PCMDReqGameUnitAttack pReq, IGameUserItem* pIUserItem)
{
	return false;
}