#include "../stdafx.h"


GameUnitManager* g_pGameUnitManager = NULL;

GameUnitManager::GameUnitManager()
{
	g_pGameUnitManager = this;
}

GameUnitManager::~GameUnitManager()
{
	g_pGameUnitManager = NULL;
}

GameUnitManager* GameUnitManager::GetInstance()
{
	return g_pGameUnitManager;
}

bool GameUnitManager::Initialize()
{
	uint uHashShift = 12;
	uint uHashSize = 0xffffffffU >> uHashShift;
	uint uAllocNum = 10;

	bool bRet = this->m_mapUnits.Initialize(uHashSize, uHashShift, uAllocNum);

	if (bRet == false)
	{
		ErrorLog(TEXT("单位管理模块初始化失败，角色表初始化错误"));
		return false;
	}

	return bRet;
}

void GameUnitManager::BindUnit(uint uId, uint uKindId, GameUnit * pUnit)
{
	uint64 u64Id = ((uint64)uId << 32) | uKindId;

	this->m_locker.Lock();

	this->m_mapUnits[u64Id] = pUnit;

	this->m_locker.UnLock();
}

void GameUnitManager::UnBindUnit(uint uId, uint uKindId)
{
	uint64 u64Id = ((uint64)uId << 32) | uKindId;

	GameUnit* pUnit = NULL;

	this->m_locker.Lock();

	auto iter = this->m_mapUnits.find(u64Id);

	if (iter != this->m_mapUnits.end())
	{
		pUnit = iter->second;

		this->m_mapUnits.erase(u64Id);
	}

	this->m_locker.UnLock();

	if (pUnit)
	{
		GameMemoryManager::GetInstance()->ReleaseIdleUnit(pUnit);
	}
}

GameUnit * GameUnitManager::FindUnit(uint uId, uint uKind)
{
	GameUnit * pUnit = NULL;

	uint64 u64Id = ((uint64)uId << 32) | uKind;

	this->m_locker.Lock();

	auto iter = this->m_mapUnits.find(uId);

	if (iter != this->m_mapUnits.end())
	{
		pUnit = iter->second;
	}

	this->m_locker.UnLock();

	return pUnit;
}