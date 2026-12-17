#include "../stdafx.h"


uint64 GameScene::SpeedToActionTime(uint64 u64Speed)
{
	// 移动速度 / 1000毫秒 则为1秒移动次数
	// 攻击速度 / 1000毫秒 则为1秒攻击次数

	// 1000毫秒 / 1秒动作次数 则为动作时间

	uint64 u64ActionTime = 1000000ULL / u64Speed;

	return u64ActionTime;
}


void GameScene::OnUnitEnter(GameUnit* pUnit, GameVec3 vecPos)
{
	GameVec3 vecPosTemp = vecPos;

	if (vecPos.x < 0 || vecPos.y < 0)
	{
		//获取起始点
		vecPosTemp = this->m_pSceneConfig->GetStartPoint();
	}

	GameVec2 pos = this->GetRangePos(vecPosTemp.x, vecPosTemp.y, vecPosTemp.z);

	Debug1Log(TEXT("单位[%d-%d] 等级[%llu] 进入场景[%d-%llu]"), pUnit->GetUnitKind(), pUnit->GetUnitId(), pUnit->GetUnitLevelInfo()->u64Level, this->GetSceneId(), this->GetRepId());

	this->UpdateUnitPos(pUnit, NULL, &pos);

	UnitSceneInfo info;
	info.pScene = this;

	pUnit->OnUnitSceneChange(&info);

	if (pUnit->GetController()->IsOnline())
	{
		PTableFrame->SetBatchEnable(pUnit->GetController()->GetConnInfo(), this->m_uBatchId, 1);

		this->BroadcastUnitEnter(pUnit, true, true);
	}
	else
	{
		this->BroadcastUnitEnter(pUnit, true, false);
	}
}

void GameScene::OnUnitLeave(GameUnit* pUnit, uint uNewSceneId, uint64 u64NewRepId, GameVec3 vecNewPos)
{
	auto pfnUnitLeave = [this, pUnit](bool bUpdateScene) {
		PUnitPosInfo pPosInfo = pUnit->GetUnitPosInfo();

		this->UpdateUnitPos(pUnit, &pPosInfo->vecPos, NULL);

		this->BroadcastUnitLeave(pUnit);

		if (bUpdateScene)
		{
			UnitSceneInfo info = { 0 };

			pUnit->OnUnitSceneChange(&info);
		}

		if (pUnit->GetController()->IsOnline())
		{
			PTableFrame->SetBatchEnable(pUnit->GetController()->GetConnInfo(), this->m_uBatchId, 0);
		}

		Debug1Log(TEXT("单位[%d-%d] 等级[%llu] 离开场景[%d-%llu]"), pUnit->GetUnitKind(), pUnit->GetUnitId(), pUnit->GetUnitLevelInfo()->u64Level, this->GetSceneId(), this->GetRepId());
	};

	if (IsValidMapId(uNewSceneId))
	{
		GameSceneManager* pSceneManager = GameSceneManager::GetInstance();

		GameScene* pScene = pSceneManager->GetActiveScene(uNewSceneId, u64NewRepId);

		if (pScene == NULL)
		{
			ErrorLog(TEXT("单位[%d-%d] 离开场景失败，目标场景[%d-%llu]申请失败."), pUnit->GetUnitKind(), pUnit->GetUnitId(), uNewSceneId, u64NewRepId);
			return;
		}

		pScene->Lock();

		pfnUnitLeave(false);

		pScene->OnUnitEnter(pUnit, vecNewPos);

		pScene->UnLock();
	}
	else
	{
		pfnUnitLeave(true);
	}
}

void GameScene::OnUnitOnline(GameUnit* pUnit, PGameController pController, bool bHasOnline)
{
	Debug1Log(TEXT("单位[%d-%d] 等级[%llu] 场景上线[%d-%llu]"),
		pUnit->GetUnitKind(), pUnit->GetUnitId(), pUnit->GetUnitLevelInfo()->u64Level, this->GetSceneId(), this->GetRepId());

	pUnit->BindController(pController);

	PTableFrame->SetBatchEnable(pUnit->GetController()->GetConnInfo(), this->m_uBatchId, 1);

	if (bHasOnline == false)
	{
		this->m_nOnlineRoleCount++;
	}

	//发送场景单位
	this->BroadcastUnitEnter(pUnit, false, true);

	pUnit->NoticeUnitOnline();
}

void GameScene::OnUnitOffline(GameUnit* pUnit)
{
	Debug1Log(TEXT("单位[%d-%d] 等级[%llu] 场景离线[%d-%llu]"),
		pUnit->GetUnitKind(), pUnit->GetUnitId(), pUnit->GetUnitLevelInfo()->u64Level, this->GetSceneId(), this->GetRepId());

	PTableFrame->SetBatchEnable(pUnit->GetController()->GetConnInfo(), this->m_uBatchId, 0);

	pUnit->BindController(NULL);

	if (this->m_nOnlineRoleCount <= 0)
	{
		ASSERT(0);
		ErrorLog(TEXT("单位[%d-%d] 离线失败，不应该到达此处."), pUnit->GetUnitKind(), pUnit->GetUnitId());
	}

	this->m_nOnlineRoleCount--;
}

void GameScene:: (GameUnit* pUnit, uint uMoveType, uint uDirection, PGameVec2 pOldPos, PGameVec2 pNewPos)
{
#if 0
	this->UpdateUnitPos(pUnit, pOldPos, pNewPos);

	SubGSGameUnitNotice_Move notice;
	ZeroMemory(&notice, sizeof(notice));

	pUnit->FillNoticeMove(&notice, uDirection, uMoveType);

	PUnitActionInfo pInfo = pUnit->GetUnitActionInfo();

	uint64 u64Speed = pUnit->GetMoveSpeed();

	//设置动画间隔
	uint64 u64ActionTime = this->SpeedToActionTime(u64Speed);
	pInfo->OnAction(u64ActionTime);

	notice.u64ActionTime = u64ActionTime;

	this->BroadcastMessage(MainId_GS_GameUnit, SubId_GS_GameUnit_Notice_Move, &notice, sizeof(notice));
#endif
}

void GameScene::OnUnitAttack(GameUnit* pAttacker, GameUnit* pTarget)
{
#if 0
	PUnitAffixs pAffixsAttacker = pAttacker->GetAllAffix();
	PUnitAffixs pAffixsTarget = pTarget->GetAllAffix();

	PUnitActionInfo pAttackerAction = pAttacker->GetUnitActionInfo();
	PUnitActionInfo pTargetAction = pTarget->GetUnitActionInfo();

	pAttackerAction->OnFight();
	pTargetAction->OnFight();

	SubGSGameUnitNotice_Attack notice;
	ZeroMemory(&notice, sizeof(notice));

	pAttacker->FillNoticeUnitBase(&notice);
	notice.uTargetId = pTarget->GetUnitId();
	notice.uTargetKind = pTarget->GetUnitKind();

	auto pfnDamageRun = [=, &pAttacker, &pTarget, &pAffixsAttacker, &pAffixsTarget, &notice]() {

		GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

		int64 n64CurrentDamage = 0;

		//计算闪避
		if (pAffixsAttacker->n64AffixInfo[Affix_HitValue] < pAffixsTarget->n64AffixInfo[Affix_EvadeValue])
		{
			PAffixRule pAffixEvade = pGlobalData->GetAffixRule(Affix_EvadeValue);

			int64 n64EvadeValue = pAffixsTarget->n64AffixInfo[Affix_EvadeValue] - pAffixsAttacker->n64AffixInfo[Affix_HitValue];

			if (pAffixEvade->n64TotalMax > 0 && n64EvadeValue > pAffixEvade->n64TotalMax)
			{
				n64EvadeValue = pAffixEvade->n64TotalMax;
			}

			uint uEvade = (uint)((n64EvadeValue) * (RandRatioBase / PercentBase));

			if (HitRatio(uEvade))
			{
				notice.uMissTimes++;
				return;
			}
		}

		//基础攻击计算
		int64 n64DC = pAffixsAttacker->n64AffixInfo[Affix_DC];
		int64 n64AC = pAffixsTarget->n64AffixInfo[Affix_AC];

		//攻击浮动计算
		{
			uint uAttackAdjustBase = PercentBase - pGlobalData->GetGlobalConstants()->fight.nAttackMinRange + 1;

			int nDCRatio = RandS() % uAttackAdjustBase + pGlobalData->GetGlobalConstants()->fight.nAttackMinRange;


			n64DC = (n64DC * nDCRatio) / PercentBase;
		}

		//物理穿透
		if (pAffixsAttacker->n64AffixInfo[Affix_PhysicPenetrateRatio] > 0)
		{
			int64 n64PenetrateValue = pAffixsAttacker->n64AffixInfo[Affix_PhysicPenetrateRatio];

			PAffixRule pAffixPenetrate = pGlobalData->GetAffixRule(Affix_PhysicPenetrateRatio);

			if (pAffixPenetrate->n64TotalMax > 0 && n64PenetrateValue > pAffixPenetrate->n64TotalMax)
			{
				n64PenetrateValue = pAffixPenetrate->n64TotalMax;
			}

			n64AC = n64AC - n64AC * n64PenetrateValue / PercentBase;
		}

		if (n64AC < 0) n64AC = 0;

		//基础伤害
		if (n64DC > n64AC) n64CurrentDamage = n64DC - n64AC;

		//暴击计算
		if (n64CurrentDamage > 0 && pAffixsAttacker->n64AffixInfo[Affix_PhysicCritRate] > 0)
		{
			int64 n64CritValue = pAffixsAttacker->n64AffixInfo[Affix_PhysicCritRate];

			PAffixRule pAffixCrit = pGlobalData->GetAffixRule(Affix_PhysicCritRate);

			uint uCritRate = (uint)n64CritValue;
			int64 n64CritDamage = pAffixCrit->n64ExValues[0];

			if (pAffixCrit->n64TotalMax > 0 && n64CritValue > pAffixCrit->n64TotalMax)
			{
				uCritRate = (uint)pAffixCrit->n64TotalMax;
				n64CritDamage = n64CritDamage + (n64CritValue - pAffixCrit->n64TotalMax);
			}

			uCritRate = uCritRate * (RandRatioBase / PercentBase);

			if (HitRatio(uCritRate))
			{
				notice.uCritTimes++;

				n64CurrentDamage = n64CurrentDamage + (n64CurrentDamage * n64CritDamage) / PercentBase;
			}
		}

		//伤害吸收
		if (n64CurrentDamage > 0 && pAffixsAttacker->n64AffixInfo[Affix_PhysicDrainRatio] > 0)
		{
			int64 n64DrainValue = pAffixsAttacker->n64AffixInfo[Affix_PhysicDrainRatio];

			PAffixRule pAffixDrain = pGlobalData->GetAffixRule(Affix_PhysicDrainRatio);

			if (pAffixDrain->n64TotalMax > 0 && n64DrainValue > pAffixDrain->n64TotalMax)
			{
				n64DrainValue = pAffixDrain->n64TotalMax;
			}

			notice.n64DamageDrain = n64CurrentDamage * n64DrainValue / PercentBase;

			n64CurrentDamage = n64CurrentDamage - n64CurrentDamage * n64DrainValue / PercentBase;
		}

		//秒杀等计算

		notice.n64AttackDamage += n64CurrentDamage;

		//以下是最终结算

		//判断扣血是否足够
		if (pAffixsTarget->n64HP <= n64CurrentDamage)
		{
			notice.cbDie = 1;
			notice.n64AttackDamage = pAffixsTarget->n64HP;
			pAffixsTarget->n64HP = 0;
		}
		else
		{
			pAffixsTarget->n64HP -= n64CurrentDamage;
		}

		//吸血计算
		if (pAffixsAttacker->n64AffixInfo[Affix_PhysicVampireRatio] > 0)
		{
			int64 n64VampireValue = pAffixsAttacker->n64AffixInfo[Affix_PhysicVampireRatio];

			PAffixRule pAffixVampire = pGlobalData->GetAffixRule(Affix_PhysicVampireRatio);

			if (pAffixVampire->n64TotalMax > 0 && n64VampireValue > pAffixVampire->n64TotalMax)
			{
				n64VampireValue = pAffixVampire->n64TotalMax;
			}

			int64 n64Vampire = n64CurrentDamage * n64VampireValue / PercentBase;

			if ((pAffixsAttacker->n64HP + n64Vampire) >= pAffixsAttacker->n64AffixInfo[Affix_HP])
			{
				n64Vampire = pAffixsAttacker->n64AffixInfo[Affix_HP] - pAffixsAttacker->n64HP;
			}

			pAffixsAttacker->n64HP += n64Vampire;
			notice.n64Vampire += n64Vampire;
		}

		return;
	};

	uint64 u64Speed = pAffixsAttacker->n64AffixInfo[Affix_AttackSpeed];

	uint64 u64AnimationTime = this->SpeedToAnimationTime(u64Speed);

	while (true)
	{
		notice.uAttackTimes++;
		notice.u64AnimationTime += u64AnimationTime;
		//伤害计算

		pfnDamageRun();

		if (notice.cbDie == 0)
		{
			if (notice.u64AnimationTime < 1000) continue;

			break;
		}

		break;
	}

	notice.n64HPTarget = pAffixsTarget->n64HP;
	notice.n64HPAttacker = pAffixsAttacker->n64HP;

	pAttackerGameInfo->UpdateAnimationTick(notice.u64AnimationTime);

	this->BroadcastMessage(MainId_GS_GameUnit, SubId_GS_GameUnit_Notice_Attack, &notice, sizeof(notice));

	if (notice.cbDie == 1)
	{
		this->OnUnitDeath(pTarget, pAttacker);
	}
#endif
}

void GameScene::OnUnitAlive(GameUnit* pUnit)
{
#if 0
	pUnit->OnUnitAlive();

	SubGSGameUnitNotice_UnitAlive notice;
	ZeroMemory(&notice, sizeof(notice));

	pUnit->FillNoticeUnitAlive(&notice);

	this->BroadcastMessage(MainId_GS_GameUnit, SubId_GS_GameUnit_Notice_UnitAlive, &notice, sizeof(notice));
#endif
}

void GameScene::OnUnitDeath(GameUnit* pDieUnit, GameUnit* pAttackerUnit)
{
#if 0
	uint uUnitKindDie = pDieUnit->GetUnitKind();
	uint uUnitKindAttacker = pAttackerUnit->GetUnitKind();

	//单位死亡
	PUnitGameInfo pDieUnitGameInfo = pDieUnit->GetUnitGameInfo();
	pDieUnit->OnUnitDeath();
	pDieUnitGameInfo->u64DeathTick = GetTickCount64R();

	GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

	//判断是否为怪物死亡
	if ((uUnitKindAttacker == UnitKind_Role /*|| uUnitKindAttacker == UnitKind_Slave*/) &&
		uUnitKindDie == UnitKind_Monster)
	{
		GameRole* pRoleAttacker = (GameRole*)pAttackerUnit;
		GameMonster* pMonster = (GameMonster*)pDieUnit;

		//进入爆率逻辑
		uint uDBId = pMonster->GetMonDBId();
		PMonDBInfo pDBInfo = pGlobalData->GetMonsterDBInfo(uDBId);

		PMonEventTable pEventTable = NULL;

		if (pDBInfo != NULL) pEventTable = pGlobalData->GetMonEventTable(pDBInfo->uEventId);

		if (pEventTable != NULL)
		{
			//计算玩家爆率
			PAffixRule pAffixDropRate = pGlobalData->GetAffixRule(Affix_DropRate);

			int64 n64DropRate = pRoleAttacker->GetAffix(Affix_DropRate);

			if (pAffixDropRate->n64TotalMax > 0 && n64DropRate > pAffixDropRate->n64TotalMax)
			{
				n64DropRate = pAffixDropRate->n64TotalMax;
			}

			//爆装备
			this->OnDropGoods((GameRole*)pRoleAttacker, n64DropRate, pEventTable->death.uDropTableId);


			//判断怪物当前是否有子怪物
			//pEventTable->death
		}

		//重置刷怪时间
		this->m_u64EndlessTowerRefreshTick = GetTickCount64R() + pGlobalData->GetGlobalConstants()->endlesstower.uRefreshMonTime;
	}
	else if (uUnitKindAttacker == UnitKind_Monster && uUnitKindDie == UnitKind_Role)
	{
		//删除玩家不能击败的怪物。
		this->RemoveMonster(pAttackerUnit);

		//重置刷怪时间
		this->m_u64EndlessTowerRefreshTick = GetTickCount64R() + pGlobalData->GetGlobalConstants()->endlesstower.uRefreshMonTime;
	}

	SubGSGameUnitNotice_UnitDeath notice;
	ZeroMemory(&notice, sizeof(notice));

	pDieUnit->FillNoticeUnitBase(&notice);

	this->BroadcastMessage(MainId_GS_GameUnit, SubId_GS_GameUnit_Notice_UnitDeath, &notice, sizeof(notice));
#endif
}

void GameScene::OnUnitHPChange(GameUnit* pUnit, int64 n64Change)
{
#if 0
	pUnit->OnUnitHPChange(n64Change);

	SubGSGameUnitNotice_HPMPChange notice;
	ZeroMemory(&notice, sizeof(notice));

	//pUnit->FillNoticeUnitHPChange(&notice);

#endif
}

void GameScene::OnUnitRefresh(GameUnit* pUnit)
{
#if 0
	SubGSGameUnitNotice_Refresh notice;
	ZeroMemory(&notice, sizeof(notice));

	pUnit->FillNoticeUnitRefresh(&notice);

	this->BroadcastMessage(MainId_GS_GameUnit, SubId_GS_GameUnit_Notice_UnitRefresh, &notice, sizeof(notice));
#endif
}