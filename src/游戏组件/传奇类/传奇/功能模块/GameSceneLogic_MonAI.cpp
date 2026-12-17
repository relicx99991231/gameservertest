#include "../stdafx.h"

void GameScene::OnMonsterAI(GameUnit* pUnit)
{
	//判断是否死亡
	//若死亡 判断是否可刷新 并且返回


	if (pUnit->IsAlive() == false)
	{
		/*
		if (pUnit->Refresh() == false)
		{
			return;
		}
		*/

		//刷新怪物
		this->OnUnitRefresh(pUnit);
		
		return;
	}

	//判断扫描范围内是否有敌人
	//若没有 随机移动 并且返回
	PUnitPosInfo pMap = pUnit->GetUnitPosInfo();
	//uint pUnit->GetScanRange();

	//this->GetNearestCanAttackUnit(pMap->pos.x, pMap->pos.y, )

	
	//若存在敌人，开始攻击


}


bool GameScene::GenerateMonster(uint uMonDBId, wchar* sName,
	GameVec3 vecPos, std::function<void(GameUnit *)> pfOnGen)
{
	PMonDBInfo pMonDB = GameGlobalData::GetInstance()->GetMonsterDBInfo(uMonDBId);
	GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

	if (pMonDB == NULL)
	{
		ErrorLog(TEXT("地图[%d-%llu] 创建怪物[%d]失败，怪物数据未配置！"), this->GetSceneId(), this->GetRepId(), uMonDBId);
		return false;
	}

	//使用内存管理模块分配怪物
	GameUnit* pMonster = pGMM->AllocIdleUnit();

	if (pMonster == NULL)
	{
		ErrorLog(TEXT("地图[%d-%llu] 创建怪物[%d]失败，没有足够的内存！"), this->GetSceneId(), this->GetRepId(), uMonDBId);
		return false;
	}

	UnitBuildInfo build = { 0 };
	build.id.uId = pGMM->AllocUnitId(UnitKind_Monster);
	build.id.uKind = UnitKind_Monster;

	build.base = pMonDB->base;

	if (sName != NULL)
	{
		wcsncpy_s(build.base.sName, sName, GameUnitNameLen);
	}

	build.map.uSceneId = this->GetSceneId();
	build.map.u64RepId = this->GetRepId();
	build.map.uHomeSceneId = this->GetSceneId();

	build.pos.uDir = Direction_T;

	build.level.u64Level = pMonDB->u64Level;
	build.level.uLevelAffixId = pMonDB->uAffixId;

	if (pMonster->Build(&build) == false)
	{
		pGMM->ReleaseIdleUnit(pMonster);

		ErrorLog(TEXT("地图[%d-%llu] 创建怪物[%d]失败，构建失败！"), this->GetSceneId(), this->GetRepId(), uMonDBId);
		return false;
	}

	pfOnGen(pMonster);

	this->OnUnitEnter(pMonster, vecPos);

	return true;
}

void GameScene::LogicMonGen()
{
	GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

	PSceneMonGenRule pMonGen = pGlobalData->GetSceneMonGenRule(this->m_uSceneId);

	if (pMonGen == NULL || pMonGen->uSize == 0) return;

	for (uint i = 0; i < pMonGen->uSize; i++)
	{
		PSceneMonGenItem pItem = &pMonGen->pItems[i];

		RefreshInfo ri;

		ri.uLeftRefreshTimes = pItem->uRefreshTimes == 0 ? -1 : pItem->uRefreshTimes;
		ri.uRefreshInterval = pItem->uRefreshInterval;
		ri.u64NextRefreshTick = GetTickCount64R();

		for (uint uCount = 0; uCount < pItem->uCount; uCount++)
		{
			this->GenerateMonster(pItem->uMonDBId, pItem->sName, pItem->vecPos, [=](GameUnit * pMon) {
					PUnitAILogic pAILogic = pMon->GetUnitAILogic();

					pAILogic->refresh = ri;

					pMon->OnUnitDeath();

				});
		}
	}
}