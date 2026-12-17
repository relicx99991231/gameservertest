/*****************************************************************
* File Name		: GameUnit.h
* Description	: 
* Author		: 
* Date			: 2021-09-11 09:52:37
*****************************************************************/
#ifndef GameUnit_H_2021_09_11_09_52_37
#define GameUnit_H_2021_09_11_09_52_37

typedef struct UnitLooksInfo
{
	uint									uModelId;
	uint									uWeaponLooksId;
	uint									uClothingLooksId;
}*PUnitLooksInfo;

typedef struct UnitBaseInfo
{
	uint									uId;												//单位Id,用于查询单位数据时使用

	uint									uModelId;											//模型Id

	byte									cbSex;												//单位性别

	wchar									sName[GameUnitNameLen];								//单位名，创建单位时设置
}*PUnitBaseInfo;

typedef struct UnitMapInfo
{
	class GameScene*						pScene;
	GameVec2								pos;
}*PUnitMapInfo;

typedef struct UnitLevelInfo
{
	uint64									u64Level;											//等级
	uint64									u64Exps;											//经验值
}*PUnitLevelInfo;


typedef struct UnitAffixs
{
	int64									n64HP;												//生命值
	int64									n64MP;												//魔法值

	int64									n64AffixInfo[Affix_Max];
}*PUnitAffixs;



typedef struct UnitActionInfo
{
	uint64									u64StartTick;								//开始时间
	uint									uAction;									//动作
	uint									uDirection;									//开始方向

	bool									bCanInterrupt;								//当前动作是否可以被打断
	uint64									u64NextActionTick;							//下次动作时间

	bool									bAlive;										//是否活着
	byte									bFighting;									//是否在战斗中

	uint64									u64DeathTick;								//死亡时间戳
	uint64									u64FightingTick;							//战斗时间戳（脱离战斗判断）

	UnitActionInfo() {
		this->Reset();
	}

	void Reset() {
		this->u64StartTick = GetTickCount64R();
		this->uAction = UnitActionState_Idle;
		this->uDirection = Direction_T;

		this->bCanInterrupt = false;
		this->u64NextActionTick = 0;

		this->bAlive = true;
		this->bFighting = false;

		this->u64DeathTick = 0;
		this->u64FightingTick = 0;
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
	bool IsFighting() { return this->bFighting; }
	void UpdateFighting(uint64 u64TickCurr)
	{
#define OutOfFightingTime		(10000ULL)

		if ((this->u64FightingTick + OutOfFightingTime) < u64TickCurr)
		{
			this->bFighting = false;
		}
	}

	void OnFight()
	{
		this->u64FightingTick = GetTickCount64R();
		this->bFighting = true;
	}

	void OnDeath()
	{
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
	UnitBaseInfo							m_BaseInfo;
	UnitLooksInfo							m_LooksInfo;
	UnitActionInfo							m_ActionInfo;

	UnitMapInfo								m_MapInfo;
	UnitLevelInfo							m_LevelInfo;

	UnitAffixs								m_Affixs;

	PGoodsItemInfo							m_pEquip;
	PGoodsItemInfo							m_pBag;

protected:
	GameUnit();

	~GameUnit();

public:
	void ReleaseGoods();
	virtual void Release(bool bDelete = false);

public:
	PUnitBaseInfo GetUnitBaseInfo() { return &this->m_BaseInfo; }
	PUnitActionInfo GetUnitActionInfo() { return &this->m_ActionInfo; }
	PUnitMapInfo GetUnitMapInfo() { return &this->m_MapInfo; };
	PUnitLevelInfo GetUnitLevelInfo() { return &this->m_LevelInfo; }

	bool IsTransing() { return this->m_MapInfo.pScene == NULL ? true : false; }
	bool IsSameScene(GameScene* pScene) { return this->m_MapInfo.pScene == pScene ? true : false; }
	bool IsAlive() { return this->m_ActionInfo.IsAlive(); }
	bool IsFighting() { return this->m_ActionInfo.IsFighting(); }

	void SetUnitId(uint uId) { this->m_BaseInfo.uId = uId; }
	uint GetUnitId() { return this->m_BaseInfo.uId; }

	virtual uint GetUnitKind() = 0;
	

	uint64 GetScanRange() { return this->GetAffix(Affix_ScanRange); }
	uint64 GetAttackRange() { return this->GetAffix(Affix_AttackRange); }
	uint64 GetMoveSpeed() { return this->GetAffix(Affix_MoveSpeed); }
	int64 GetAffix(uint uAffix) { return this->m_Affixs.n64AffixInfo[uAffix]; }
	PUnitAffixs GetAllAffix() { return &this->m_Affixs; }
	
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

	void OnUnitPosChange(PGameVec2 pPos)
	{
		this->m_MapInfo.pos = *pPos;
	}

	void OnUnitMapChange(PUnitMapInfo pMapInfo)
	{
		this->m_MapInfo.pScene = pMapInfo->pScene;
		this->m_MapInfo.pos = pMapInfo->pos;
	}

	void OnUnitHPChange(int64 n64Change)
	{
		if (n64Change == 0) return;

		this->m_Affixs.n64HP += n64Change;

		if (this->m_Affixs.n64HP < 0) ASSERT(0);
	}

	void OnLooksChange()
	{
		GameGlobalData* pGlobalData = GameGlobalData::GetInstance();
		PGlobalConstants pConstants = pGlobalData->GetGlobalConstants();

		this->m_LooksInfo.uModelId = this->m_BaseInfo.uModelId;
		
		uint uWeaponGoodsPos = pConstants->unit.uWeaponGoodsPos;
		uint uClothingGoodsPos = pConstants->unit.uClothGoodsPos;

		if (this->m_pEquip != NULL)
		{
			PGoodsItemInfo pGdsWeapon = &this->m_pEquip[uWeaponGoodsPos];
			PGoodsItemInfo pGdsCloth = &this->m_pEquip[uClothingGoodsPos];

			PGoodsDBInfo pWeaponDB = pGlobalData->GetGoodsDBInfo(pGdsWeapon->uId);
			PGoodsDBInfo pClothingDB = pGlobalData->GetGoodsDBInfo(pGdsCloth->uId);

			if (pWeaponDB != NULL) this->m_LooksInfo.uWeaponLooksId = pWeaponDB->uLooksId;
			if (pClothingDB != NULL) this->m_LooksInfo.uClothingLooksId = pClothingDB->uLooksId;
		}
	}

	void OnEquipChange()
	{
		this->OnAttributeChange();
		this->OnLooksChange();
	}

	virtual uint GetLevelAffixId() { return 0; }

	virtual void UpdateLevelAffix(PUnitAffixs pTemp)
	{
		uint uAffixId = this->GetLevelAffixId();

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



		PListHead plhNext = this->m_lhGoodsEquip.Next;

		while (plhNext != &this->m_lhGoodsEquip)
		{
			PGoodsItemInfo pGds = ListEntry(plhNext, GoodsItemInfo, list);

			PGoodsDBInfo pDBInfo = pGlobalData->GetGoodsDBInfo(pGds->uId);

			if (pDBInfo == NULL) continue;

			for (uint idAffix = 0; idAffix < GoodsBaseAffixMax; idAffix++)
			{
				if (pGds->usBaseAffixTypes[idAffix] == Affix_None) break;

				pTemp->n64AffixInfo[pGds->usBaseAffixTypes[idAffix]] += pGds->n64BaseAffixValues[idAffix];
			}

			for (uint idAffix = 0; idAffix < GoodsExAffixMax; idAffix++)
			{
				if (pGds->usExAffixTypes[idAffix] == Affix_None) break;

				pTemp->n64AffixInfo[pGds->usExAffixTypes[idAffix]] += pGds->n64ExAffixValues[idAffix];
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
	void FillNoticeUnitBase(PSubGSGameUnitNoticeUnitBase pNotice)
	{
		pNotice->uUnitId = this->GetUnitId();
		pNotice->uUnitKind = this->GetUnitKind();
	}

	void FillNoticeUnitEnter(PSubGSGameUnitNotice_UnitEnter pNotice)
	{
		this->FillNoticeUnitBase(pNotice);

		pNotice->looks.uModelId = this->m_LooksInfo.uModelId;
		pNotice->looks.uWeaponLooksId = this->m_LooksInfo.uWeaponLooksId;
		pNotice->looks.uClothingLooksId = this->m_LooksInfo.uClothingLooksId;

		pNotice->cbSex = this->m_BaseInfo.cbSex;
		wcsncpy_s(pNotice->sUnitName, this->m_BaseInfo.sName, GameUnitNameLen);

		pNotice->n64HP = this->m_Affixs.n64HP;
		pNotice->n64HPMax = this->GetAffix(Affix_HP);
		pNotice->n64MP = this->m_Affixs.n64MP;
		pNotice->n64MPMax = this->GetAffix(Affix_MP);

		pNotice->u64Level = this->m_LevelInfo.u64Level;
		pNotice->vecPos.x = this->m_MapInfo.pos.x;
		pNotice->vecPos.y = this->m_MapInfo.pos.y;
	}

	void FillNoticeMove(PSubGSGameUnitNotice_Move pNotice, uint uDirection, uint uMoveType)
	{
		this->FillNoticeUnitBase(pNotice);

		pNotice->uMoveType = uMoveType;
		pNotice->uDirection = uDirection;

		pNotice->vecNowPos.x = this->m_MapInfo.pos.x;
		pNotice->vecNowPos.y = this->m_MapInfo.pos.y;
	}

	void FillNoticeUnitAlive(PSubGSGameUnitNotice_UnitAlive pNotice)
	{
		this->FillNoticeUnitBase(pNotice);

		pNotice->n64HP = this->m_Affixs.n64HP;
		pNotice->n64HPMax = this->GetAffix(Affix_HP);

		pNotice->n64MP = this->m_Affixs.n64MP;
		pNotice->n64MPMax = this->GetAffix(Affix_MP);

		pNotice->vecPos.x = this->m_MapInfo.pos.x;
		pNotice->vecPos.y = this->m_MapInfo.pos.y;
	}

	void FillNoticeUnitRefresh(PSubGSGameUnitNotice_UnitRefresh pNotice)
	{
		this->FillNoticeUnitBase(pNotice);


	}
};






#endif
