#include "../stdafx.h"

void GameScene::OnMonsterAI(GameMonster * pMon)
{
	//判断是否死亡
	//若死亡 判断是否可刷新 并且返回


	if (pMon->IsAlive() == false)
	{
		if (pMon->Refresh() == false)
		{
			return;
		}

		//刷新怪物
		this->OnUnitRefresh(pMon);
		
		return;
	}

	//判断扫描范围内是否有敌人
	//若没有 随机移动 并且返回
	PUnitMapInfo pMap = pMon->GetUnitMapInfo();
	uint pMon->GetScanRange();

	this->GetNearestCanAttackUnit(pMap->pos.x, pMap->pos.y, )

	
	//若存在敌人，开始攻击


}


bool GameScene::GenerateMonster(uint uMonDBId, wchar* sName,
	int nX, int nY, int nR, std::function<void(GameMonster *)> pfOnGen)
{
	GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

	//使用内存管理模块分配怪物
	GameMonster* pMonster = pGMM->AllocIdleMonster();

	if (pMonster == NULL)
	{
		return false;
	}

	if (pMonster->Build(uMonDBId, sName) == false)
	{
		ErrorLog(TEXT("添加怪物失败，构建怪物数据失败."));
		return false;
	}

	pfOnGen(pMonster);

	SceneEventUnitEnter enter;
	enter.uUnitId = pMonster->GetUnitId();
	enter.uUnitKind = pMonster->GetUnitKind();
	enter.vecEnterPos.x = nX;
	enter.vecEnterPos.y = nY;
	enter.vecEnterPos.z = nR;

	this->OnEventUnitEnter(&enter);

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

		if (pItem->cbValid == 0) continue;

		RefreshInfo ri;

		ri.uLeftRefreshTimes = pItem->uRefreshTimes == 0 ? -1 : pItem->uRefreshTimes;
		ri.uRefreshInterval = pItem->uRefreshInterval;
		ri.u64NextRefreshTick = GetTickCount64R();

		for (uint uCount = 0; uCount < pItem->uCount; uCount++)
		{
			this->GenerateMonster(pItem->uMonDBId, pItem->sName,
				pItem->nPosX, pItem->nPosY, pItem->nRange, 
				[=](GameMonster * pMon) {
					PMonAILogic pAILogic = pMon->GetAILogicInfo();

					pAILogic->crazy.bCanCrazy = pItem->cbSupportCrazy == 0 ? false : true;

					pAILogic->refresh.uLeftRefreshTimes = pItem->uRefreshTimes == 0 ? -1 : pItem->uRefreshTimes;
					pAILogic->refresh.uRefreshInterval = pItem->uRefreshInterval;
					pAILogic->refresh.u64NextRefreshTick = GetTickCount64R();
				});
		}
	}
}