#include "../stdafx.h"

void GameScene::OnSceneTimer()
{
	uint64 u64TickCurrent = GetTickCount64R();
	//每隔1秒执行一次
	if (this->m_u64TimerTick > u64TickCurrent) return;

	this->m_u64TimerTick = u64TickCurrent + 1000;

	//刷怪逻辑

	auto pfnMobMonsterLogic = [=]() {
		if (this->m_u64EndlessTowerRefreshTick < u64TickCurrent)
		{
			bool bHasAliveMonster = false;

			PListHead plhUnit = this->m_lhUnitList.Next;

			while (plhUnit != &this->m_lhUnitList)
			{
				GameUnit* pUnit = ListEntry(plhUnit, GameUnit, list);

				plhUnit = plhUnit->Next;

				if (pUnit->IsAlive() == false)
				{
					continue;
				}

				uint uKind = pUnit->GetUnitKind();

				if (uKind == UnitKind_Monster)
				{
					bHasAliveMonster = true;
					break;
				}
			}

			if (bHasAliveMonster == false)
			{
				GameGlobalData* pGlobalData = GameGlobalData::GetInstance();
				PSceneMonGenRuleEndlessTower pMonGen = pGlobalData->GetSceneMonGenRuleEndlessTower(this->m_uSceneId);

				uint uRand = RandS() % pMonGen->uWeights[MonGroupSize - 1];

				PSceneMonGenItem pItem = NULL;

				for (int i = 0; i < MonGroupSize; i++)
				{
					if (uRand < pMonGen->uWeights[i])
					{
						pItem = &pMonGen->items[i];
						break;
					}
				}

				if (pItem != NULL)
				{
					//开始刷新怪物
					uint uNeedMobCount = pItem->uCount;

					/*
					auto pfnGetDeathMonster = [=]() {
						PListHead plhUnit = this->m_lhUnitList.Next;

						while (plhUnit != &this->m_lhUnitList)
						{
							GameUnit* pUnit = ListEntry(plhUnit, GameUnit, list);

							if (pUnit->IsAlive()) continue;

							if (pUnit->GetUnitKind() == UnitKind_Monster)
							{
								return (GameMonster *)pUnit;
							}
						}

						return (GameMonster *)NULL;
					};
					*/

					while (uNeedMobCount > 0)
					{
						//获取怪物刷新坐标
						if (this->InsertMonster(pItem->uMonGroupId, pItem->uEventId, pItem->nPosX, pItem->nPosY, pItem->nRange) == false) break;

						uNeedMobCount--;
					}

					if (uNeedMobCount == 0)
					{
						this->m_u64EndlessTowerRefreshTick = -1;
					}

				}
			}
		}
	};




	pfnMobMonsterLogic();





	/*
	 * 判断当前怪物等级是否与设置相符，如果不符，直接清除当前怪物。
	 * 每次请求进入下一层都要校验是否击杀特定BOSS，如果未击杀则不能进入下一层。
	 * 当请求进入下一层之后，则会立即设置，同时进入下一层
	 * 角色死亡，返回上一层，清空当前怪物。
	 *
	 * 角色选择进入下一层，刷新下一层BOSS。
	 *
	 * 角色修改难度，直接修改地图信息，等待刷新
	 *
	 * 角色击杀怪物，等待下次刷新。
	 *
	 *
	 *
	 * 怪物死亡：
	 *			添加击杀怪物数量。
	 *
	 * 玩家死亡：
	 *			设置当前场景等级，等待复活。
	 *
	 * 定时检测：
	 *			判断当前场景是否有怪，如果有，那么校验怪物属性是否一致，如果一致，那么不处理，如果不一致，那么清空怪物。
	 *			如果没有怪，那么判断是否达到刷新怪物时间，如果达到，那么刷新怪物，否则不处理。
	 *
	 * 玩家选择进入下一层：
	 *			判断击杀数量是否满足，判断玩家是否活着，如果活着，那么修改当前
	 *
	 *
	 *
	 *
	 *
	 *
	 */
}