/*****************************************************************
* File Name		: GameMonster.h
* Description	: 
* Author		: 
* Date			: 2021-09-09 11:05:07
*****************************************************************/
#ifndef GameMonster_H_2021_09_09_11_05_07
#define GameMonster_H_2021_09_09_11_05_07

typedef struct EnemyInfo
{
	class GameUnit *						pUnit;
	uint64									u64Damage;
	uint64									u64AttackTick;
}*PEnemyInfo;

typedef struct OwnerInfo
{
	class GameUnit *						pOwner;
	uint64									u64LastAttackTick;
}*POwnerInfo;

typedef struct CrazyInfo
{
	bool									bCanCrazy;									//是否可狂暴
	byte									cbCrazyStatus;								//狂暴状态 0 未狂暴 1 狂暴1次 2 二次狂暴 ...
}*PCrazyInfo;

typedef struct RefreshInfo
{
	uint									uLeftRefreshTimes;							//剩余刷新次数
	uint									uRefreshInterval;							//刷新间隔
	uint64									u64NextRefreshTick;							//下次刷新时间
}*PRefreshInfo;

typedef struct MonAILogic
{
	CrazyInfo								crazy;
	RefreshInfo								refresh;

	OwnerInfo								owner;
	EnemyInfo								enemy;

	MonAILogic()
	{
		this->Reset();
	}

	void Reset()
	{
		ZeroMemory(&this->crazy, sizeof(this->crazy));
		ZeroMemory(&this->refresh, sizeof(this->refresh));

		ZeroMemory(&this->owner, sizeof(this->owner));
		ZeroMemory(&this->enemy, sizeof(this->enemy));
	}

	bool OnRefresh()
	{
		if (this->refresh.uLeftRefreshTimes <= 0) return false;

		if (this->refresh.u64NextRefreshTick > GetTickCount64R()) return false;

		this->refresh.uLeftRefreshTimes--;

		return true;
	}

	void OnDeath()
	{
		this->refresh.u64NextRefreshTick = GetTickCount64R() + this->refresh.uRefreshInterval;
	}
}*PMonAILogic;


class GameMonster : public GameUnit
{
private:
	uint									m_uMonId;									//怪物Id
	uint									m_uDBId;									//怪物DBId

	MonAILogic								m_AILogic;									//怪物AI

public:
	GameMonster(uint uMonId)
	{
		this->m_uMonId = uMonId;
	}

	~GameMonster()
	{

	}

	virtual uint GetUnitKind() { return UnitKind_Monster; }

	PMonAILogic GetAILogicInfo() { return &this->m_AILogic; }

	bool Build(uint uDBId, wchar * sName)
	{
		GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

		PMonDBInfo pInfo = pGlobalData->GetMonsterDBInfo(uDBId);

		if (pInfo == NULL)
		{
			ErrorLog(TEXT("构建怪物失败，获取怪物[%d]数据库信息失败"), uDBId);
			return false;
		}

		this->SetUnitId(this->m_uMonId);

		if (sName == NULL || sName[0] == 0)
		{
			wcsncpy_s(this->m_BaseInfo.sName, pInfo->sName, GameUnitNameLen);
		}
		else
		{
			wcsncpy_s(this->m_BaseInfo.sName, sName, GameUnitNameLen);
		}

		this->m_BaseInfo.cbSex = 0;
		this->m_BaseInfo.uModelId = pInfo->uModel;

		this->m_ActionInfo.Reset();
		this->m_ActionInfo.bAlive = false;

		ZeroMemory(&this->m_MapInfo, sizeof(this->m_MapInfo));

		this->m_LevelInfo.u64Level = pInfo->u64Level;
		this->m_LevelInfo.u64Exps = 0;

		ZeroMemory(&this->m_Affixs, sizeof(this->m_Affixs));

		this->m_pEquip = NULL;
		this->m_pBag = NULL;

		this->m_AILogic.Reset();

		return true;
	}

	bool Refresh()
	{
		if (this->m_AILogic.OnRefresh() == false) return false;

		this->m_ActionInfo.OnRevive();

		return true;
	}
};



#endif
