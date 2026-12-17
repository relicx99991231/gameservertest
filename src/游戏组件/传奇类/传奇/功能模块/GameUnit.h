/*****************************************************************
* File Name		: GameUnit.h
* Description	: 
* Author		: 
* Date			: 2021-09-11 09:52:37
*****************************************************************/
#ifndef GameUnit_H_2021_09_11_09_52_37
#define GameUnit_H_2021_09_11_09_52_37


typedef struct UnitActionInfo
{
	bool									bCanInterrupt;								//当前动作是否可以被打断
	uint64									u64NextActionTick;							//下次动作时间

	bool									bAlive;										//是否活着

	uint64									u64DeathTick;								//死亡时间戳

	UnitActionInfo() {
		this->Reset();
	}

	void Reset() {
		this->bCanInterrupt = false;
		this->u64NextActionTick = 0;

		this->bAlive = true;

		this->u64DeathTick = 0;
	}

	bool CanDoAction(uint64 u64TickCurr)
	{
		if (this->u64NextActionTick <= u64TickCurr ||
			this->bCanInterrupt == true)
		{
			return true;
		}

		return false;
	}

	void OnAction(uint uActionTime, bool bCanInter = false)
	{
		this->bCanInterrupt = bCanInter;
		this->u64NextActionTick = GetTickCount64R() + uActionTime;
	}

	bool IsAlive() { return this->bAlive; }

	void OnDeath()
	{
		this->bAlive = false;
		this->u64DeathTick = GetTickCount64R();
	}

	void OnRevive()
	{
		this->Reset();
	}
}*PUnitActionInfo;

class GameUnit
{
public:
	ListHead								list;										//地图队列
	ListHead								listarray;									//地图坐标队列

protected:
	UnitId									m_UnitId;
	UnitBaseInfo							m_BaseInfo;

	UnitActionInfo							m_ActionInfo;
	UnitAILogic								m_AILogic;

	UnitSceneInfo							m_SceneInfo;
	UnitPosInfo								m_PosInfo;
	UnitLevelInfo							m_LevelInfo;

	UnitAffixs								m_Affixs;

	uint									m_uUnlockBagSize;
	uint									m_uUnlockStoreSize;
	PGoodsItem								m_pEquip[UnitEquipSizeMax];
	PGoodsItem								m_pBag[UnitBagSizeMax];
	PGoodsItem								m_pStore[UnitStoreSizeMax];

	PUnitVariables							m_pVariables;

	GameController							m_Controller;

	

public:
	GameUnit();
	~GameUnit();

	void ReleaseGoods();
	void ReleaseVariables();
	void Release();

public:
	bool Build(PUnitBuildInfo pInfo);

public:
	uint GetUnitId() { return this->m_UnitId.uId; }
	uint GetUnitKind() { return this->m_UnitId.uKind; }

	PUnitBaseInfo GetUnitBaseInfo() { return &this->m_BaseInfo; }
	PUnitActionInfo GetUnitActionInfo() { return &this->m_ActionInfo; }
	PUnitSceneInfo GetUnitSceneInfo() { return &this->m_SceneInfo; }
	PUnitPosInfo GetUnitPosInfo() { return &this->m_PosInfo; }
	PUnitLevelInfo GetUnitLevelInfo() { return &this->m_LevelInfo; }
	PUnitAILogic GetUnitAILogic() { return &this->m_AILogic; }

	bool IsSameScene(GameScene* pScene) { return this->m_SceneInfo.pScene == pScene ? true : false; }
	bool IsAlive() { return this->m_ActionInfo.IsAlive(); }

	int64 GetAffix(uint uAffix) { return this->m_Affixs.n64AffixInfo[uAffix]; }
	PUnitAffixs GetAllAffix() { return &this->m_Affixs; }

	GameScene * LockScene();
	

	//连接绑定
	void BindController(PGameController pController)
	{
		if (pController != NULL)
		{
			this->m_Controller = *pController;
		}
		else
		{
			ZeroMemory(&this->m_Controller, sizeof(this->m_Controller));
		}
	}

	PGameController GetController() { return &this->m_Controller; }

	//事件接口

	virtual void OnUnitDeath()
	{
		this->m_ActionInfo.OnDeath();
	}

	virtual void OnUnitRevive()
	{
		this->m_ActionInfo.OnRevive();

		this->OnAttributeChange(true);
	}

	void OnUnitDirectionChange(uint uDirection)
	{
		this->m_PosInfo.uDir = uDirection;
	}

	void OnUnitPosChange(PGameVec2 pPos)
	{
		this->m_PosInfo.vecPos = *pPos;
	}

	void OnUnitSceneChange(PUnitSceneInfo pSceneInfo)
	{
		this->m_SceneInfo.pScene = pSceneInfo->pScene;
	}

	void OnUnitHPChange(int64 n64Change)
	{
		if (n64Change == 0) return;

		this->m_Affixs.n64HP += n64Change;

		if (this->m_Affixs.n64HP < 0) ASSERT(0);
	}

	void OnEquipChange()
	{
		this->OnAttributeChange();
	}

	virtual void UpdateLevelAffix(PUnitAffixs pTemp);

	//战斗属性相关接口

	void UpdateOtherAffixs(PUnitAffixs pTemp)
	{
		//等级属性
		this->UpdateLevelAffix(pTemp);

		//称号属性
		
		//地图属性
		
	}

	void UpdateEquipAffixs(PUnitAffixs pTemp)
	{
		//统计装备属性
		GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

		for (uint i = 0; i < UnitEquipSizeMax; i++)
		{
			if (this->m_pEquip[i] == NULL) continue;

			PGoodsItem pGds = this->m_pEquip[i];

			PGoodsDBInfo pDBInfo = pGlobalData->GetGoodsDBInfo(pGds->info.uDBId);

			if (pDBInfo == NULL) continue;

			//获取基础属性
			pGlobalData->GetAffix(pDBInfo->uBaseAffixId, pGds->info.u64Level, pTemp->n64AffixInfo);

			//获取附加属性
			for (uint idAffix = 0; idAffix < GoodsAffixMax; idAffix++)
			{
				if (pGds->info.usAffixTypes[idAffix] == Affix_None) break;

				pTemp->n64AffixInfo[pGds->info.usAffixTypes[idAffix]] += pGds->info.n64AffixValues[idAffix];
			}
		}
	}

	void CalcAffixs(PUnitAffixs pTemp)
	{
#define CalcAffixCount			6

		int nIndexCalc[CalcAffixCount] = {
			Affix_HP,
			Affix_MP,
			Affix_DC,
			Affix_MC,
			Affix_AC,
			Affix_MAC
		};

		int nIndexRatio[CalcAffixCount] = {
			Affix_HPRatio,
			Affix_MPRatio,
			Affix_DCRatio,
			Affix_MCRatio,
			Affix_ACRatio,
			Affix_MACRatio,
		};

		for (int i = 0; i < CalcAffixCount; i++)
		{
			if (pTemp->n64AffixInfo[nIndexRatio[i]] > 0)
			{
				pTemp->n64AffixInfo[nIndexCalc[i]] += pTemp->n64AffixInfo[nIndexCalc[i]] * pTemp->n64AffixInfo[nIndexRatio[i]] / PercentBase;
			}
		}
	}

	void OnAttributeChange(bool bFirst = false)
	{
		UnitAffixs infoTemp = { 0 };

		this->UpdateOtherAffixs(&infoTemp);
		this->UpdateEquipAffixs(&infoTemp);
		this->CalcAffixs(&infoTemp);

		uint64 u64RatioHP = PercentBase;
		uint64 u64RatioMP = PercentBase;

		if (bFirst == false)
		{
			if (this->m_Affixs.n64AffixInfo[Affix_HP] > 0)
			{
				u64RatioHP = this->m_Affixs.n64HP * PercentBase / this->m_Affixs.n64AffixInfo[Affix_HP];

				if (u64RatioHP > PercentBase) u64RatioHP = PercentBase;
			}
			
			if (this->m_Affixs.n64AffixInfo[Affix_MP] > 0)
			{
				u64RatioMP = this->m_Affixs.n64MP * PercentBase / this->m_Affixs.n64AffixInfo[Affix_MP];

				if (u64RatioMP > PercentBase) u64RatioMP = PercentBase;
			}

			
		}

		CopyMemory(this->m_Affixs.n64AffixInfo, infoTemp.n64AffixInfo, sizeof(this->m_Affixs.n64AffixInfo));

		this->m_Affixs.n64HP = this->m_Affixs.n64AffixInfo[Affix_HP] * u64RatioHP / PercentBase;
		this->m_Affixs.n64MP = this->m_Affixs.n64AffixInfo[Affix_MP] * u64RatioMP / PercentBase;
	}


	//消息
public:
	void FillMsgUnitId(PUnitIdNet p);
	void FillMsgUnitBaseInfo(PUnitBaseInfoNet p);
	void FillMsgUnitHPMP(PUnitHPMPInfoNet p);
	void FillMsgUnitLevel(PUnitLevelInfoNet p);
	void FillMsgUnitMapInfo(PUnitMapInfoNet p);
	void FillMsgUnitPosInfo(PUnitPosInfoNet p);



	void MakeMsgUnitEnter(PCMDRepGameUnitEnter p)
	{
		this->FillMsgUnitId(&p->id);
		this->FillMsgUnitBaseInfo(&p->base);

		this->FillMsgUnitHPMP(&p->hpmp);
		this->FillMsgUnitLevel(&p->level);
		this->FillMsgUnitPosInfo(&p->pos);
	}

	void MakeMsgUnitLeave(PCMDRepGameUnitLeave p)
	{
		this->FillMsgUnitId(&p->id);
	}

	void MakeMsgUnitMove(PCMDRepGameUnitMove p, uint uDirection, uint uMoveType)
	{
		this->FillMsgUnitId(&p->id);

		p->uMoveType = uMoveType;
		p->uDirection = uDirection;
		p->u64TickStartMove = GetTickCount64R();

		this->FillMsgUnitPosInfo(&p->pos);
	}

	void MakeMsgUnitHPMP(PCMDRepGameUnitHPMPUpdate p)
	{
		this->FillMsgUnitId(&p->id);
		this->FillMsgUnitHPMP(&p->hpmp);
	}

	void MakeMsgUnitLevelExp(PCMDRepGameUnitLvExpUpdate p)
	{
		this->FillMsgUnitId(&p->id);
		this->FillMsgUnitLevel(&p->level);
	}

	void MakeMsgUnitDeath(PCMDRepGameUnitDeath p)
	{
		this->FillMsgUnitId(&p->id);
	}

	void MakeMsgUnitAlive(PCMDRepGameUnitAlive p)
	{
		this->FillMsgUnitId(&p->id);
		this->FillMsgUnitHPMP(&p->hpmp);
		this->FillMsgUnitPosInfo(&p->pos);
	}

	void MakeMsgUnitRefresh(PCMDRepGameUnitRefresh p)
	{
		this->FillMsgUnitId(&p->id);
		this->FillMsgUnitBaseInfo(&p->base);

		this->FillMsgUnitHPMP(&p->hpmp);
		this->FillMsgUnitLevel(&p->level);
		this->FillMsgUnitPosInfo(&p->pos);
	}

	void NoticeUnitOnline();
};






#endif
