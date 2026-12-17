#include "../stdafx.h"

GameUnit* GameScene::GetNearestCanAttackUnitAllMap(GameUnit* pSkipUnit, uint uKind, uint uForceRange)
{
	int nWidth = this->m_pSceneBlockInfo->nWidth;
	int nHeight = this->m_pSceneBlockInfo->nHeight;

	PUnitMapInfo pSkipUnitMap = pSkipUnit->GetUnitMapInfo();

	//直接从列表寻找
	PListHead plhTemp = this->m_lhUnitList.Next;

	uint uDisMin = 0;
	GameUnit* pResult = NULL;

	while (plhTemp != &this->m_lhUnitList)
	{
		GameUnit* pUnitTemp = ListEntry(plhTemp, GameUnit, list);

		plhTemp = plhTemp->Next;

		if (pUnitTemp == pSkipUnit ||
			pUnitTemp->IsAlive() == false ||
			pUnitTemp->IsFighting() ||
			(pUnitTemp->GetUnitKind() & uKind) == 0)
		{
			continue;
		}

		PUnitMapInfo pTempUnitMap = pUnitTemp->GetUnitMapInfo();

		uint uDis = this->PosDistance(&pTempUnitMap->pos, &pSkipUnitMap->pos);

		if (pResult == NULL || uDisMin < uDis)
		{
			pResult = pUnitTemp;
		}
	}

	if (uForceRange > 0 && uDisMin > uForceRange) pResult = NULL;

	return pResult;
}

GameUnit* GameScene::GetNearestCanAttackUnit(int x, int y, int r, uint uKind)
{
	int nWidth = this->m_pSceneBlockInfo->nWidth;
	int nHeight = this->m_pSceneBlockInfo->nHeight;

	if (r > 20)
	{
		r = 20;
	}

	const GameVec2 vec8DirPos[Direction_Max] = {
		{ 0, -1 },
		{ 1, -1 },
		{ 1, 0 },
		{ 1, 1 },
		{ 0, 1 },
		{ -1, 1 },
		{ -1, 0 },
		{ -1, -1 }
	};

	for (int i = 1; i <= r; i++)
	{
		for (int j = 0; j < Direction_Max; j++)
		{
			int nPosX = x + vec8DirPos[j].x * i;
			int nPosY = y + vec8DirPos[j].y * i;

			if (nPosX < 0 || nPosX >= nWidth ||
				nPosY < 0 || nPosY >= nHeight) continue;

			int nPos = nPosX + nPosY * nWidth;

			PListHead plhTemp = this->m_pObjectList[nPos].listunits.Next;

			while (plhTemp != &this->m_pObjectList[nPos].listunits)
			{
				GameUnit* pTempUnit = ListEntry(plhTemp, GameUnit, listarray);

				if (pTempUnit->IsAlive() && pTempUnit->IsFighting() == false && (pTempUnit->GetUnitKind() & uKind) > 0)
				{
					return pTempUnit;
				}
			}
		}
	}

	return NULL;
}

void GameScene::OnSceneUnitAILogic()
{
	/*
	 * 遍历所有单位
	 * 判断是否需要操作
	 *
	 * 判断当前是否为自动模式，以及当前是否有足够的自动时间
	 *
	 * 动作类型（走，跑，飞行，攻击）
	 * 动作冷却时间
	 *
	 *
	 */
#if 0
	PGlobalConstants pConstants = GameGlobalData::GetInstance()->GetGlobalConstants();

	GameVec3 vecDirectionInc[Direction_Max][Direction_Max] = { 0 };

	[=, &vecDirectionInc]() {
		for (uint i = 0; i < Direction_Max; i++)
		{
			vecDirectionInc[i][0].z = i;
			vecDirectionInc[i][7].z = (i + 4) % Direction_Max;
			if ((RandS() % 100) > 50) { vecDirectionInc[i][1].z = (i + 1) % Direction_Max; }
			else { vecDirectionInc[i][2].z = (i - 1) % Direction_Max; }

			if ((RandS() % 100) > 50) { vecDirectionInc[i][3].z = (i + 2) % Direction_Max; }
			else { vecDirectionInc[i][4].z = (i - 2) % Direction_Max; }

			if ((RandS() % 100) > 50) { vecDirectionInc[i][5].z = (i + 3) % Direction_Max; }
			else { vecDirectionInc[i][6].z = (i - 3) % Direction_Max; }

			this->DirectionInc(vecDirectionInc[i][0].x, vecDirectionInc[i][0].y, vecDirectionInc[i][0].z, 1);
			this->DirectionInc(vecDirectionInc[i][1].x, vecDirectionInc[i][1].y, vecDirectionInc[i][1].z, 1);
			this->DirectionInc(vecDirectionInc[i][2].x, vecDirectionInc[i][2].y, vecDirectionInc[i][2].z, 1);
			this->DirectionInc(vecDirectionInc[i][3].x, vecDirectionInc[i][3].y, vecDirectionInc[i][3].z, 1);
			this->DirectionInc(vecDirectionInc[i][4].x, vecDirectionInc[i][4].y, vecDirectionInc[i][4].z, 1);
			this->DirectionInc(vecDirectionInc[i][5].x, vecDirectionInc[i][5].y, vecDirectionInc[i][5].z, 1);
			this->DirectionInc(vecDirectionInc[i][6].x, vecDirectionInc[i][6].y, vecDirectionInc[i][6].z, 1);
			this->DirectionInc(vecDirectionInc[i][7].x, vecDirectionInc[i][7].y, vecDirectionInc[i][7].z, 1);
		}
	}();

	auto pfnAIMoveByDirection = [=, &vecDirectionInc](GameUnit* pUnit, PUnitGameInfo pInfo, PGameVec2 pPos, uint uDir) {

		int nWidth = this->m_pSceneBlockInfo->nWidth;
		int nHeight = this->m_pSceneBlockInfo->nHeight;

		for (int i = 0; i < Direction_Max; i++)
		{
			int nX = pPos->x + vecDirectionInc[uDir][i].x;
			int nY = pPos->y + vecDirectionInc[uDir][i].y;

			if (nX < 0 || nX >= nWidth ||
				nY < 0 || nY >= nHeight) continue;

			int nPos = nX + nY * nWidth;

			if (this->IsPosCanPlaceUnit(nPos, false) == false) continue;

			GameVec2 vecNowPos = { nX, nY };

			this->OnUnitMove(pUnit, MoveType_Run, vecDirectionInc[uDir][i].z, pPos, &vecNowPos);

			if (i == 0)
			{
				//单位无障碍移动，重置障碍时间
				if (pConstants->ai.uHardToMoveTime == 0)
				{
					pInfo->u64HardToMoveTick = GetTickCount64R() + 3600 * 24 * 365;
				}
				else
				{
					pInfo->u64HardToMoveTick = GetTickCount64R() + pConstants->ai.uHardToMoveTime;
				}

			}

			return;
		}
	};

	auto pfnUnitAILogic = [=](GameUnit* pUnit) {
		uint64 u64TickCurr = GetTickCount64R();

		PUnitGameInfo pInfo = pUnit->GetUnitGameInfo();

		if (pInfo->CanDoAnimation(u64TickCurr) == false) return;

		if (pInfo->cbAIOpen == 0) return;

		UnitMapInfo mapInfoSelf = pUnit->GetMapInfo();

		if (pInfo->pTarget != NULL)
		{
			//判断目标是否在攻击范围内，如果不是，往目标移动
			if (pInfo->pTarget->IsAlive() == false ||
				//pTarget->IsHide() == true || //目标隐身
				pInfo->IsLoseTargetTick(u64TickCurr))
			{
				pInfo->LoseTarget();
				return;
			}

			PUnitGameInfo pTargetGameInfo = pInfo->pTarget->GetUnitGameInfo();

			if (pTargetGameInfo->pTarget != NULL && pTargetGameInfo->pTarget != pUnit)
			{
				pInfo->LoseTarget();
				return;
			}

			UnitMapInfo mapInfoTarget = pInfo->pTarget->GetMapInfo();

			if (mapInfoTarget.pScene != this)
			{
				pInfo->LoseTarget();
				return;
			}
			else
			{

				uint uAttackRange = (uint)pUnit->GetAttackRange();

				uint uDis = this->PosDistance(&mapInfoSelf.pos, &mapInfoTarget.pos);

				uDis *= PercentBase;

				if (uDis <= uAttackRange)
				{
					this->OnUnitAttack(pUnit, pInfo->pTarget);
					return;
				}

				//判断是否在扫描范围内，
				//如果在扫描范围内，判断则移动，
				//如果不在扫描范围内，暂时立即丢失目标。
				uint uScanRange = (uint)pUnit->GetScanRange();

				if (uDis <= uScanRange || RandS() % 100 < 50)
				{
					uint uDir = this->GetAITargetDirection(&mapInfoSelf.pos, &mapInfoTarget.pos);

					if (uDir != Direction_Max)
					{
						pfnAIMoveByDirection(pUnit, pInfo, &mapInfoSelf.pos, uDir);
					}

					return;
				}

				pInfo->LoseTarget();
			}
		}
		else
		{
			//寻找范围内的目标
			uint uKind = pUnit->GetUnitKind();

			uint uScanRange = (uint)pUnit->GetScanRange();
			uScanRange /= PercentBase;

			switch (uKind)
			{
			case UnitKind_Role:
				{
					//角色寻找整个地图距离最近的单位
					GameUnit* pUnitTemp = this->GetNearestCanAttackUnitAllMap(pUnit, UnitKind_Monster, 9999);

					pInfo->pTarget = pUnitTemp;

					//如果未找到
					//则
				}
				break;
			case UnitKind_Monster:
				{
					//怪物寻找搜寻范围内最近的单位

					GameUnit* pUnitTemp = this->GetNearestCanAttackUnitAllMap(pUnit, UnitKind_Role, uScanRange);

					pInfo->pTarget = pUnitTemp;
				}
				break;
			}
		}
	};

	uint64 u64TickCurr = GetTickCount64R();

	auto pfnUnitDeathLogic = [=, &pConstants, &u64TickCurr](GameUnit* pUnit) {

		PUnitGameInfo pGameInfo = pUnit->GetUnitGameInfo();

		uint uUnitKind = pUnit->GetUnitKind();

		switch (uUnitKind)
		{
		case UnitKind_Monster:
			{
				if (u64TickCurr > (pGameInfo->u64DeathTick + pConstants->endlesstower.uClearDeathMonTime))
				{
					this->RemoveMonster(pUnit);
				}
			}
			break;
		case UnitKind_Role:
			{
				if (u64TickCurr > (pGameInfo->u64DeathTick + pConstants->endlesstower.uRoleAliveTime))
				{
					this->OnUnitAlive(pUnit);
				}
			}
			break;
		}


	};




	PListHead plhUnit = this->m_lhUnitList.Next;

	while (plhUnit != &this->m_lhUnitList)
	{
		GameUnit* pUnit = ListEntry(plhUnit, GameUnit, list);

		plhUnit = plhUnit->Next;

		if (pUnit->IsAlive() == false)
		{
			pfnUnitDeathLogic(pUnit);
			continue;
		}

		pfnUnitAILogic(pUnit);
	}

#endif
}