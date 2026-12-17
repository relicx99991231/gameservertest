#include "../stdafx.h"

GameUnit::GameUnit()
{
	InitListHead(&list);
	InitListHead(&listarray);

	ZeroMemory(&this->m_UnitId, sizeof(this->m_UnitId));
	ZeroMemory(&this->m_BaseInfo, sizeof(this->m_BaseInfo));
	
	this->m_ActionInfo.Reset();
	this->m_AILogic.Reset();

	ZeroMemory(&this->m_SceneInfo, sizeof(this->m_SceneInfo));
	ZeroMemory(&this->m_PosInfo, sizeof(this->m_PosInfo));
	ZeroMemory(&this->m_LevelInfo, sizeof(this->m_LevelInfo));

	ZeroMemory(&this->m_Affixs, sizeof(this->m_Affixs));

	this->m_uUnlockBagSize = 0;
	this->m_uUnlockStoreSize = 0;

	ZeroMemory(this->m_pEquip, sizeof(this->m_pEquip));
	ZeroMemory(this->m_pBag, sizeof(this->m_pBag));
	ZeroMemory(this->m_pStore, sizeof(this->m_pStore));

	this->m_pVariables = NULL;

	ZeroMemory(&this->m_Controller, sizeof(this->m_Controller));
}

GameUnit::~GameUnit()
{
	this->Release();
}

void GameUnit::ReleaseGoods()
{
	GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

	for (uint i = 0; i < UnitEquipSizeMax; i++)
	{
		if (this->m_pEquip[i] != NULL)
		{
			ListDel(&this->m_pEquip[i]->list);
			pGMM->ReleaseIdleGoods(this->m_pEquip[i]);
			this->m_pEquip[i] = NULL;
		}
	}

	for (uint i = 0; i < this->m_uUnlockBagSize; i++)
	{
		if (this->m_pBag[i] != NULL)
		{
			ListDel(&this->m_pBag[i]->list);
			pGMM->ReleaseIdleGoods(this->m_pBag[i]);
			this->m_pBag[i] = NULL;
		}
	}

	for (uint i = 0; i < this->m_uUnlockStoreSize; i++)
	{
		if (this->m_pStore[i] != NULL)
		{
			ListDel(&this->m_pStore[i]->list);
			pGMM->ReleaseIdleGoods(this->m_pStore[i]);
			this->m_pStore[i] = NULL;
		}
	}

	this->m_uUnlockBagSize = 0;
	this->m_uUnlockStoreSize = 0;
}

void GameUnit::ReleaseVariables()
{
	GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

	if (this->m_pVariables != NULL)
	{
		pGMM->ReleaseIdleVariables(this->m_pVariables);
		this->m_pVariables = NULL;
	}
}

void GameUnit::Release()
{
	if (this->list.Next != this->list.Prev ||
		this->list.Next != &this->list)
	{
		FatalLog(TEXT("释放单位数据异常，list未正确释放"));
	}

	if (this->listarray.Next != this->listarray.Prev ||
		this->listarray.Next != &this->listarray)
	{
		FatalLog(TEXT("释放单位数据异常，listarray未正确释放"));
	}

	if (this->m_SceneInfo.pScene != NULL)
	{
		FatalLog(TEXT("释放单位数据异常，mapinfo未正确释放"));
	}

	InitListHead(&list);
	InitListHead(&listarray);

	ZeroMemory(&this->m_UnitId, sizeof(this->m_UnitId));
	ZeroMemory(&this->m_BaseInfo, sizeof(this->m_BaseInfo));

	this->m_ActionInfo.Reset();
	this->m_AILogic.Reset();

	ZeroMemory(&this->m_SceneInfo, sizeof(this->m_SceneInfo));
	ZeroMemory(&this->m_PosInfo, sizeof(this->m_PosInfo));
	ZeroMemory(&this->m_LevelInfo, sizeof(this->m_LevelInfo));

	ZeroMemory(&this->m_Affixs, sizeof(this->m_Affixs));

	ZeroMemory(&this->m_Controller, sizeof(this->m_Controller));

	this->ReleaseGoods();

	this->ReleaseVariables();
}

bool GameUnit::Build(PUnitBuildInfo pInfo)
{
	this->m_UnitId = pInfo->id;

	this->m_BaseInfo = pInfo->base;

	this->m_LevelInfo = pInfo->level;

	GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

	GameGlobalData* pGGD = GameGlobalData::GetInstance();

	for (uint i = 0; i < UnitEquipSizeMax; i++)
	{
		PGoodsDBInfo pGds = pGGD->GetGoodsDBInfo(pInfo->goods.equip[i].uDBId);

		if (pGds == NULL) continue;

		PGoodsItem pItem = pGMM->AllocIdleGoods();

		if (pItem == NULL) return false;

		pItem->info = pInfo->goods.equip[i];

		this->m_pEquip[i] = pItem;
	}

	this->m_uUnlockBagSize = pInfo->goods.uUnlockBagSize;
	this->m_uUnlockStoreSize = pInfo->goods.uUnlockStoreSize;

	for (uint i = 0; i < this->m_uUnlockBagSize; i++)
	{
		PGoodsDBInfo pGds = pGGD->GetGoodsDBInfo(pInfo->goods.bag[i].uDBId);

		if (pGds == NULL) continue;

		PGoodsItem pItem = pGMM->AllocIdleGoods();

		if (pItem == NULL) return false;

		pItem->info = pInfo->goods.bag[i];

		this->m_pBag[i] = pItem;
	}

	for (uint i = 0; i < this->m_uUnlockStoreSize; i++)
	{
		PGoodsDBInfo pGds = pGGD->GetGoodsDBInfo(pInfo->goods.store[i].uDBId);

		if (pGds == NULL) continue;

		PGoodsItem pItem = pGMM->AllocIdleGoods();

		if (pItem == NULL) return false;

		pItem->info = pInfo->goods.store[i];

		this->m_pStore[i] = pItem;
	}

	return true;
}

GameScene* GameUnit::LockScene()
{
	while (true)
	{
		GameScene* pScene = this->m_SceneInfo.pScene;

		if (pScene == NULL) break;

		pScene->Lock();

		if (this->m_SceneInfo.pScene == pScene) return pScene;

		pScene->UnLock();
	}

	return NULL;
}

void GameUnit::UpdateLevelAffix(PUnitAffixs pTemp)
{
	uint uAffixId = this->m_LevelInfo.uLevelAffixId;

	if (uAffixId != 0)
	{
		//统计装备属性
		GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

		if (pGlobalData->GetAffix(uAffixId, (uint)this->m_LevelInfo.u64Level, pTemp->n64AffixInfo) == false)
		{
			ErrorLog(TEXT("计算单位[%d-%d]等级[%lld]属性[%d]异常"), this->GetUnitId(), this->GetUnitKind(), this->m_LevelInfo.u64Level, uAffixId);
			return;
		}
	}
}

void GameUnit::FillMsgUnitId(PUnitIdNet p)
{
	this->m_UnitId.ToNet(p);
}

void GameUnit::FillMsgUnitBaseInfo(PUnitBaseInfoNet p)
{
	this->m_BaseInfo.ToNet(p);
}

void GameUnit::FillMsgUnitHPMP(PUnitHPMPInfoNet p)
{
	p->n64HP = this->m_Affixs.n64HP;
	p->n64HPMax = this->m_Affixs.n64AffixInfo[Affix_HP];

	p->n64MP = this->m_Affixs.n64MP;;
	p->n64MPMax = this->m_Affixs.n64AffixInfo[Affix_MP];
}

void GameUnit::FillMsgUnitLevel(PUnitLevelInfoNet p)
{
	this->m_LevelInfo.ToNet(p);
}

void GameUnit::FillMsgUnitMapInfo(PUnitMapInfoNet p)
{
	GameScene* pScene = this->m_SceneInfo.pScene;

	if (pScene != NULL)
	{
		p->uSceneId = pScene->GetSceneId();
		p->u64RepId = pScene->GetRepId();
	}
}

void GameUnit::FillMsgUnitPosInfo(PUnitPosInfoNet p)
{
	this->m_PosInfo.ToNet(p);
}

void GameUnit::NoticeUnitOnline()
{
	//属性信息
	CMDRepGameUnitAffixUpdate affix = { 0 };
	this->m_UnitId.ToNet(&affix.id);
	this->m_Affixs.ToNet(&affix.affixs);

	PTableFrame->SendGameMessage(this->m_Controller.GetConnInfo(), CMD_S_GameUnitAffixUpdate, &affix, sizeof(affix));

	//物品信息
	CMDRepGameUnitGoods goods = { 0 };

	for (uint i = 0; i < UnitEquipSizeMax; i++)
	{

	}


	auto pfnNoticeGoods = [=, &goods]() {

		if (goods.usCount > 0)
		{
			PTableFrame->SendGameMessage(this->m_Controller.GetConnInfo(), CMD_S_GameUnitGoods, &goods, sizeof(goods));
		}

		ZeroMemory(&goods, sizeof(goods));
	};

	auto pfnNoticeGoodsEnd = [=]() {
		PTableFrame->SendGameMessage(this->m_Controller.GetConnInfo(), CMD_S_GameUnitGoods, NULL, 0);
	};

	auto pfnCopyGoodsInfo = [&pfnNoticeGoods, &goods](uint uPos, PGoodsItemInfo pGoods, PGoodsItemInfoNet pNetGoods) {

		pGoods->ToNet(uPos, pNetGoods);

		goods.usCount++;

		if (goods.usCount >= NoticeGoodsSize)
		{
			pfnNoticeGoods();
		}
	};

	//发送装备
	for (uint i = 0; i < UnitEquipSizeMax; i++)
	{
		if (IsValidGoodsId(this->m_pEquip[i]->info.uDBId))
		{
			pfnCopyGoodsInfo(GoodsPosEquipRangeMin + i, &this->m_pEquip[i]->info, &goods.items[goods.usCount]);
		}
	}

	//发送背包
	for (uint i = 0; i < this->m_uUnlockBagSize; i++)
	{
		if (IsValidGoodsId(this->m_pBag[i]->info.uDBId))
		{
			pfnCopyGoodsInfo(GoodsPosBagRangeMin + i, &this->m_pBag[i]->info, &goods.items[goods.usCount]);
		}
	}

	pfnNoticeGoods();
	pfnNoticeGoodsEnd();
}
