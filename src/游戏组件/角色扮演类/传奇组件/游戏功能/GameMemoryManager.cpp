#include "../stdafx.h"

GameMemoryManager* g_pGameMemoryManager = NULL;


GameMemoryManager::GameMemoryManager()
{
}

GameMemoryManager::~GameMemoryManager()
{

}

GameMemoryManager* GameMemoryManager::GetInstance()
{
	return g_pGameMemoryManager;
}

bool GameMemoryManager::Initialize()
{
	/*单位相关*/
	InitListHead(&this->m_lhIdleRole);
	InitListHead(&this->m_lhIdleMonster);





	/*场景相关*/
	this->m_uBatchIdIndex = GameSceneIdMax + 1;
	InitListHead(&this->m_lhSceneIdle);

	uint uHashTableShift = 20;
	uint uHashTableSize = 0xFFFFFFFFU >> uHashTableShift;
	uint uHashTableDefaultAllocNum = GameSceneIdMax;
	if (this->m_mapSceneObjectList.Initialize(uHashTableSize, uHashTableShift, 0, GameSceneIdMax) == false)
	{
		NormalLog(Log_Memory, TEXT("初始化场景对象列表失败!"));
		return false;
	}




	return true;
}










GameRole* GameMemoryManager::NewRole()
{
	GameRole* pRole = GNew GameRole();

	if (pRole == NULL)
	{
		NormalLog(Log_Memory, TEXT("角色信息内存分配失败！"));
		return NULL;
	}

	return pRole;
}

GameRole* GameMemoryManager::AllocIdleRole()
{
	GameRole* pRole = NULL;

	this->m_lockerIdleRole.Lock();

	PListHead plhTemp = this->m_lhIdleRole.Next;

	if (plhTemp != &this->m_lhIdleRole)
	{
		pRole = ListEntry(plhTemp, GameRole, list);

		ListDel(plhTemp);
	}

	this->m_lockerIdleRole.UnLock();

	if (pRole == NULL)
	{
		pRole = this->NewRole();
	}

	return pRole;
}

void GameMemoryManager::ReleaseIdleRole(GameRole* pRole)
{
	this->m_lockerIdleRole.Lock();

	pRole->Release();

	ListAddHead(&pRole->list, &this->m_lhIdleRole);

	this->m_lockerIdleRole.UnLock();
}

GameMonster* GameMemoryManager::AllocIdleMonster()
{
	GameMonster* pMonster = NULL;

	this->m_lockerIdleMonster.Lock();

	PListHead plhTemp = this->m_lhIdleMonster.Next;

	if (plhTemp != &this->m_lhIdleMonster)
	{
		pMonster = ListEntry(plhTemp, GameMonster, list);

		ListDel(plhTemp);
	}

	this->m_lockerIdleMonster.UnLock();

	if (pMonster == NULL)
	{
		NormalLog(Log_Memory, TEXT("怪物申请异常，已经没有足够的怪物可分配"));
	}

	return pMonster;
}

void GameMemoryManager::ReleaseIdleMonster(GameMonster* pMonster)
{
	this->m_lockerIdleMonster.Lock();

	ListAddTail(&pMonster->list, &this->m_lhIdleMonster);

	this->m_lockerIdleMonster.UnLock();
}








GoodsItemInfo* GameMemoryManager::NewGoods()
{
	GoodsItemInfo* pGds = GNew GoodsItemInfo();

	if (pGds == NULL)
	{
		NormalLog(Log_Memory, TEXT("物品信息内存分配失败！"));
		return NULL;
	}

	return pGds;
}

GameScene* GameMemoryManager::NewScene(uint uSceneId, uint64 u64RepId)
{
	this->m_lockerScene.Lock();

	if (this->m_uBatchIdIndex <= 0 || this->m_uBatchIdIndex == BatchIdAll)
	{
		this->m_uBatchIdIndex = 1;
	}

	GameScene* pScene = GNew GameScene(this->m_uBatchIdIndex);

	if (pScene == NULL)
	{
		this->m_lockerScene.UnLock();
		NormalLog(Log_Memory, TEXT("创建地图[%d-%llu]副本失败，内存分配失败"), uSceneId, u64RepId);
		return NULL;
	}

	this->m_uBatchIdIndex++;

	this->m_lockerScene.UnLock();

	return pScene;
}

GameScene* GameMemoryManager::AllocScene(uint uSceneId, uint64 u64RepId)
{
	this->m_lockerScene.Lock();

	PListHead pIter = this->m_lhSceneIdle.Next;

	GameScene* pScene = NULL;

	if (pIter != &this->m_lhSceneIdle)
	{
		ListDel(pIter);

		pScene = ListEntry(pIter, GameScene, list);
	}

	if (pScene == NULL)
	{
		pScene = this->NewScene(uSceneId, u64RepId);
	}

	this->m_lockerScene.UnLock();

	return pScene;
}

void GameMemoryManager::ReleaseScene(GameScene* pScene)
{
	this->m_lockerScene.Lock();

	ListAddTail(&pScene->list, &this->m_lhSceneIdle);

	this->m_lockerScene.UnLock();
}

PListHead GameMemoryManager::GetSceneObjectList(uint uWidth, uint uHeight)
{
	//uint64 u64Id = (((uint64)uWidth) << 32) | ((uint64)uHeight & 0xFFFFFFFF);
	uint64 u64Id = uWidth * uHeight;

	auto iter = this->m_mapSceneObjectList.find(u64Id);

	PListHead pHead = NULL;

	if (iter == this->m_mapSceneObjectList.end())
	{
		PListHead pTemp = GNew ListHead;
		InitListHead(pTemp);

		this->m_mapSceneObjectList[u64Id] = pTemp;

		pHead = pTemp;
	}
	else
	{
		pHead = iter->second;
	}

	return pHead;
}

PSceneObjectList GameMemoryManager::AllocSceneObjectList(int nWidth, int nHeight)
{
	this->m_lockerScene.Lock();

	PListHead pHead = this->GetSceneObjectList(nWidth, nHeight);

	PSceneObjectList pInfo = NULL;

	if (pHead != pHead->Next)
	{
		PListHead pTemp = pHead->Next;
		ListDel(pTemp);

		pInfo = ListEntry(pTemp, SceneObjectList, listunits);
	}

	this->m_lockerScene.UnLock();

	if (pInfo == NULL)
	{
		uint uSize = nWidth * nHeight;

		pInfo = GNew SceneObjectList[uSize];

		for (uint i = 0; i < uSize; i++)
		{
			InitListHead(&pInfo[i].listunits);
		}
	}

	return pInfo;
}

void GameMemoryManager::ReleaseSceneObjectList(int nWidth, int nHeight, PSceneObjectList pInfo)
{
	this->m_lockerScene.Lock();

	PListHead pHead = this->GetSceneObjectList(nWidth, nHeight);

	ListAddTail(&pInfo->listunits, pHead);

	this->m_lockerScene.UnLock();
}
