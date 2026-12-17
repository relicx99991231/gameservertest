#include "../stdafx.h"

GameRole::GameRole()
{
	this->m_cbHasRoleData = 0;

	this->m_cbDataLoadStatus = DSS_None;
	this->m_u64DataLoadTick = 0;

	this->m_cbDataSaveStatus = DSS_None;
	this->m_u64DataSaveTick = 0;

	this->m_cbSceneStatus = RSS_None;
	this->m_u64SceneStatusTick = 0;


	ZeroMemory(&this->m_ConnInfo, sizeof(this->m_ConnInfo));
	ZeroMemory(&this->m_ConnInfoScene, sizeof(this->m_ConnInfoScene));

	ZeroMemory(&this->m_RoleGameData, sizeof(this->m_RoleGameData));
}

GameRole::~GameRole()
{
	this->Release();
}

void GameRole::Release()
{
	this->m_cbHasRoleData = 0;
	this->m_cbDataLoadStatus = DSS_None;
	this->m_u64DataLoadTick = 0;

	this->m_cbDataSaveStatus = DSS_None;
	this->m_u64DataSaveTick = 0;

	ZeroMemory(&this->m_ConnInfo, sizeof(this->m_ConnInfo));
	ZeroMemory(&this->m_ConnInfoScene, sizeof(this->m_ConnInfoScene));

	ZeroMemory(&this->m_RoleGameData, sizeof(this->m_RoleGameData));

	__super::Release();
}

bool GameRole::InitFromCreate(wchar* sRoleName)
{
	GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

	PRoleGenRule pRoleGen = pGlobalData->GetRoleGenRule();

	this->m_UnitGameInfo.cbAIOpen = 1;
	this->m_UnitGameInfo.cbAlive = 1;

	//初始化基础信息
	ZeroMemory(this->m_BaseInfo.sName, sizeof(this->m_BaseInfo.sName));
	wcsncpy_s(this->m_BaseInfo.sName, sRoleName, GameUnitNameLen - 1);

	this->m_BaseInfo.cbSex = 0;

	//初始化等级信息
	//UnitLevelInfo							m_LevelInfo;
	this->m_LevelInfo.u64Level = pRoleGen->u64LevelDefault;
	this->m_LevelInfo.u64Exps = 0;

	this->m_RoleGameData.u64CreateDate = GetTimeCurrentR();

	this->m_RoleGameData.uBagUnlockSize = pRoleGen->uBagUnLockSizeDefault;

	return true;
}

bool GameRole::InitFromSaveData(byte * cbRoleData)
{
	GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

	PRoleGenRule pRoleGen = pGlobalData->GetRoleGenRule();

	this->m_UnitGameInfo.cbAIOpen = 1;
	this->m_UnitGameInfo.cbAlive = 1;

	PRoleDBVersion pVer = GameRoleDB::GetInstance()->GetRoleDBVersion();

	PRoleDataBaseInfo pBaseInfo = (PRoleDataBaseInfo)(cbRoleData[pVer->uBaseInfoOffset]);
	PGoodsItemInfo pEquip = (PGoodsItemInfo)(cbRoleData[pVer->uEquipItemOffset]);
	PGoodsItemInfo pBag = (PGoodsItemInfo)(cbRoleData[pVer->uBagItemOffset]);
	PSkillItemInfo pSkill = (PSkillItemInfo)(cbRoleData[pVer->uSkillItemOffset]);


	//基础信息
	wcsncpy_s(this->m_BaseInfo.sName, pBaseInfo->sRoleName, GameUnitNameLen);
	this->m_BaseInfo.cbSex = pBaseInfo->cbSex;

	this->m_LevelInfo.u64Level = pBaseInfo->u64Level;
	this->m_LevelInfo.u64Exps = pBaseInfo->u64Exps;

	//变量数据
	this->m_RoleGameData = pBaseInfo->gameData;

	CopyMemory(this->m_pEquip, pEquip, pVer->uEquipItemDataSize);
	CopyMemory(this->m_pBag, pBag, pVer->uBagItemDataSize);
	CopyMemory(this->m_pSkills, pSkill, pVer->uSkillItemDataSize);

	return true;
}

void GameRole::MakeRoleSaveData(byte* cbRoleData)
{
	PRoleDBVersion pVer = GameRoleDB::GetInstance()->GetRoleDBVersion();

	PRoleDataBaseInfo pBaseInfo = (PRoleDataBaseInfo)(cbRoleData[pVer->uBaseInfoOffset]);
	PGoodsItemInfo pEquip = (PGoodsItemInfo)(cbRoleData[pVer->uEquipItemOffset]);
	PGoodsItemInfo pBag = (PGoodsItemInfo)(cbRoleData[pVer->uBagItemOffset]);
	PSkillItemInfo pSkill = (PSkillItemInfo)(cbRoleData[pVer->uSkillItemOffset]);


	pBaseInfo->uRoleId = this->m_BaseInfo.uId;
	wcsncpy_s(pBaseInfo->sRoleName, this->m_BaseInfo.sName, GameUnitNameLen);
	pBaseInfo->cbSex = this->m_BaseInfo.cbSex;

	pBaseInfo->u64Level = this->m_LevelInfo.u64Level;
	pBaseInfo->u64Exps = this->m_LevelInfo.u64Exps;

	pBaseInfo->uSceneId = this->m_MapInfo.pScene->GetSceneId();
	pBaseInfo->u64RepId = this->m_MapInfo.pScene->GetRepId();
	pBaseInfo->vecPos = this->m_MapInfo.pos;

	this->m_RoleGameData.Copy(&pBaseInfo->gameData);

	if(pVer->uEquipItemDataSize) CopyMemory(pEquip, this->m_pEquip, pVer->uEquipItemDataSize);
	if (pVer->uBagItemDataSize) CopyMemory(pBag, this->m_pBag, pVer->uBagItemDataSize);
	if (pVer->uSkillItemDataSize) CopyMemory(pSkill, this->m_pSkills, pVer->uSkillItemDataSize);
}

void GameRole::UpdateConnInfo(PConnInfo pConnInfo)
{
	if (pConnInfo)
	{
		this->m_ConnInfo = *pConnInfo;
		this->m_ConnInfo.uUserId = this->GetUnitId();
	}
	else
	{
		this->m_ConnInfo.uUserId = 0;
		this->m_ConnInfo.uGateSocket = 0;
		this->m_ConnInfo.uUserSocket = 0;
		this->m_ConnInfo.uUserAddress = 0;
	}
}

void GameRole::UpdateConnInfoScene(PConnInfo pConnInfo)
{
	if (pConnInfo)
	{
		this->m_ConnInfoScene = *pConnInfo;
		this->m_ConnInfoScene.uUserId = this->GetUnitId();
	}
	else
	{
		this->m_ConnInfoScene.uUserId = 0;
		this->m_ConnInfoScene.uGateSocket = 0;
		this->m_ConnInfoScene.uUserSocket = 0;
		this->m_ConnInfoScene.uUserAddress = 0;
	}
}

bool GameRole::OnOnline(PConnInfo pConnInfo)
{
	bool bNeedInsertGate = true;
	bool bHasOnline = false;

	if (this->m_ConnInfo.uUserId != 0)
	{
		if (this->m_ConnInfo.uGateSocket != pConnInfo->uGateSocket ||
			this->m_ConnInfo.uUserSocket != pConnInfo->uUserSocket)
		{
			wchar sAddress[IPLen] = { 0 };
			ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
			Debug1Log(TEXT("玩家[%d - %s] 相同机器多SOCKET连接"), this->m_ConnInfo.uUserId, sAddress);

			PFrameService->SendRoleMessage(MainId_GS_Login, SubId_GS_Login_Rep_RoleLoginOtherPlace, NULL, 0, &this->m_ConnInfo);

			PFrameService->RemoveGateRole(pConnInfo->uGateSocket, this);
		}
		else
		{
			//证明该玩家重复登录，不需要再加入
			wchar sAddress[IPLen] = { 0 };
			ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
			Warn3Log(TEXT("客户端可能存在异常，玩家[%d - %s]重复登录"), this->m_ConnInfo.uUserId, sAddress);

			bNeedInsertGate = false;
		}

		bHasOnline = true;
	}

	this->UpdateConnInfo(pConnInfo);

	wchar sAddress[IPLen] = { 0 };
	ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
	Debug1Log(TEXT("玩家[%d - %s] 上线."), this->m_ConnInfo.uUserId, sAddress);

	//发送登录成功
	SubGSLoginRep_LoginSuccess Rep;
	ZeroMemory(&Rep, sizeof(Rep));

	PFrameService->SendRoleMessage(MainId_GS_Login, SubId_GS_Login_Rep_RoleLoginSuccess, &Rep, sizeof(Rep), &this->m_ConnInfo);

	return bNeedInsertGate;
}

void GameRole::OnOffline()
{
	wchar sAddress[IPLen] = { 0 };
	ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
	Debug1Log(TEXT("玩家[%d - %s] 离线."), this->m_ConnInfo.uUserId, sAddress);

	this->UpdateConnInfo(NULL);

	this->NoticeSceneOffline();
}

void GameRole::NoticeSceneOnline()
{
	GameScene* pScene = this->m_MapInfo.pScene;

	if (pScene != NULL)
	{
		PSceneEventUnitOnline pEvent = PNew SceneEventUnitOnline();

		if (pEvent == NULL)
		{
			ErrorLog(TEXT("玩家上线异常，申请内存失败"));
			return;
		}

		ZeroMemory(pEvent, sizeof(SceneEventUnitOnline));

		InitListHead(&pEvent->lhEvent);
		pEvent->eType = Event_UnitOnline;
		pEvent->uUnitId = this->GetUnitId();
		pEvent->uUnitKind = this->GetUnitKind();

		pEvent->connInfo = this->m_ConnInfo;

		pScene->PushSceneEvent(pEvent);
	}
}


void GameRole::NoticeSceneOffline()
{
	GameScene* pScene = this->m_MapInfo.pScene;

	if (pScene != NULL)
	{
		PSceneEventUnitOffline pEvent = PNew SceneEventUnitOffline();

		if (pEvent == NULL)
		{
			ErrorLog(TEXT("玩家离线异常，申请内存失败"));
			return;
		}

		ZeroMemory(pEvent, sizeof(SceneEventUnitOnline));

		InitListHead(&pEvent->lhEvent);
		pEvent->eType = Event_UnitOffline;
		pEvent->uUnitId = this->GetUnitId();
		pEvent->uUnitKind = this->GetUnitKind();

		pScene->PushSceneEvent(pEvent);
	}
}


bool GameRole::JoinScene()
{
	/*
	 * 创建数据时
	 * 切换场景时
	 * 
	 * 
	 */

	uint uSceneId = 0;
	uint64 u64RepId = 0;

	if (IsValidMapId(this->m_uNextSceneId))
	{
		uSceneId = this->m_uNextSceneId;
		u64RepId = this->m_u64NextSceneRepId;
	}
	else
	{
		uSceneId = this->m_RoleGameData.uHomeSceneId;

		PSceneConfig pConfig = GameGlobalData::GetInstance()->GetSceneConfig(uSceneId);

		if (pConfig->cbRep)
		{
			u64RepId = this->GetUnitId();
		}
	}

	GameScene* pScene = GameSceneManager::GetInstance()->GetActiveScene(uSceneId, u64RepId);

	if (pScene == NULL)
	{
		//跑到这里证明系统存在问题

		return false;
	}

	PSceneEventUnitEnter pEvent = PNew SceneEventUnitEnter();

	if (pEvent == NULL)
	{
		ErrorLog(L"角色进入场景异常，事件内存分配失败.");
		return false;
	}

	ZeroMemory(pEvent, sizeof(SceneEventUnitEnter));

	InitListHead(&pEvent->lhEvent);
	pEvent->eType = Event_UnitEnter;
	pEvent->uUnitId = this->GetUnitId();
	pEvent->uUnitKind = UnitKind_Role;

	pScene->PushSceneEvent(pEvent);

	return true;
}

void GameRole::SceneNoticeOnline()
{
	//发送玩家基础数据
	this->SceneNoticeRoleBaseInfo();

	//发送等级信息
	this->SceneNoticeRoleLevelInfo();

	//发送场景信息
	this->SceneNoticeRoleSceneInfo();

	//发送物品信息
	this->SceneNoticeRoleGoods();

	//发送技能信息
	this->SceneNoticeRoleSkill();

	//发送词缀信息
	this->SceneNoticeRoleAffixs();

}

void GameRole::SceneNoticeRoleBaseInfo()
{
	SubGSGameRoleNotice_RoleBaseInfo rep = { 0 };

	rep.uId = this->GetUnitId();
	wcsncpy_s(rep.sName, this->m_BaseInfo.sName, GameUnitNameLen);

	this->SceneSendMessage(MainId_GS_GameRole, SubId_GS_GameRole_Notice_RoleBaseInfo, &rep, sizeof(rep));
}

void GameRole::SceneNoticeRoleLevelInfo()
{
	SubGSGameRoleNotice_RoleLevelInfo rep = { 0 };

	rep.u64Level = this->m_LevelInfo.u64Level;
	rep.u64Exps = this->m_LevelInfo.u64Exps;

	this->SceneSendMessage(MainId_GS_GameRole, SubId_GS_GameRole_Notice_RoleLevelInfo, &rep, sizeof(rep));
}

void GameRole::SceneNoticeRoleSceneInfo()
{
	SubGSGameRoleNotice_RoleSceneInfo rep = { 0 };

	UnitMapInfo temp = this->m_MapInfo;

	if (temp.pScene != NULL)
	{
		rep.uSceneId = temp.pScene->GetSceneId();
		rep.nPosX = temp.pos.x;
		rep.nPosY = temp.pos.y;
	}

	this->SceneSendMessage(MainId_GS_GameRole, SubId_GS_GameRole_Notice_RoleSceneInfo, &rep, sizeof(rep));
}

void GameRole::SceneNoticeRoleGoods()
{
	SubGSGameRoleNotice_RoleGoods gds = { 0 };

	auto pfnNoticeGoods = [=, &gds]() {

		if (gds.usCount > 0)
		{
			this->SceneSendMessage(MainId_GS_GameRole, SubId_GS_GameRole_Notice_RoleGoods, &gds, sizeof(gds));
		}

		ZeroMemory(&gds, sizeof(gds));
	};

	auto pfnNoticeGoodsEnd = [=]() {
		this->SceneSendMessage(MainId_GS_GameRole, SubId_GS_GameRole_Notice_RoleGoods, NULL, 0);
	};

	auto pfnCopyGoodsInfo = [&pfnNoticeGoods, &gds](uint uPos, PGoodsItemInfo pGoods, PGoodsItemInfoNet pNetGoods) {

		pGoods->ToNet(uPos, pNetGoods);
		
		gds.usCount++;

		if (gds.usCount >= NoticeGoodsSize)
		{
			pfnNoticeGoods();
		}
	};

	//发送装备
	for (uint i = 0; i < this->m_uEquipSize; i++)
	{
		if (IsValidGoodsId(this->m_pEquip[i].uId))
		{
			pfnCopyGoodsInfo(GoodsPosEquipRangeMin + i, &this->m_pEquip[i], &gds.items[gds.usCount]);
		}
	}

	pfnNoticeGoods();




	//发送背包
	for (uint i = 0; i < this->m_RoleGameData.uBagUnlockSize; i++)
	{
		if (IsValidGoodsId(this->m_pBag[i].uId))
		{
			pfnCopyGoodsInfo(GoodsPosBagRangeMin + i, &this->m_pBag[i], &gds.items[gds.usCount]);
		}
	}

	pfnNoticeGoods();






	//发送仓库




	//结束发送
	pfnNoticeGoodsEnd();
}

void GameRole::SceneNoticeRoleSkill()
{

}

void GameRole::SceneNoticeRoleAffixs()
{
	SubGSGameRoleNotice_RoleAffixs rep;
	ZeroMemory(&rep, sizeof(rep));

	rep.n64HP = this->m_Affixs.n64HP;
	rep.n64MP = this->m_Affixs.n64MP;
	CopyMemory(rep.n64Affixs, this->m_Affixs.n64AffixInfo, sizeof(rep.n64Affixs));

	this->SceneSendMessage(MainId_GS_GameRole, SubId_GS_GameRole_Notice_MonsterKills, &rep, sizeof(rep));
}

void GameRole::SceneNoticeRoleUpdateGoods(uint uPos, PGoodsItemInfo pGdsInfo)
{
	SubGSGameRoleNotice_UpdateGoods rep;
	ZeroMemory(&rep, sizeof(rep));

	pGdsInfo->ToNet(uPos, &rep.item);

	this->SceneSendMessage(MainId_GS_GameRole, SubId_GS_GameRole_Notice_UpdateGoods, &rep, sizeof(rep));
}

void GameRole::SceneNoticeError(ushort usMainId, ushort usSubId, wchar* sErrMsg)
{
	DebugRequest(usMainId, usSubId, TEXT("条件未满足"), &this->m_ConnInfoScene);
}

void GameRole::SceneSendMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	PFrameService->SendRoleMessage(usMainId, usSubId, pvData, usDataSize, &this->m_ConnInfoScene);
}
