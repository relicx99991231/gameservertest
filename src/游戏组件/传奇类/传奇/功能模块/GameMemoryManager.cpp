#include "../stdafx.h"

GameMemoryManager* g_pGameMemoryManager = NULL;


GameMemoryManager::GameMemoryManager()
{
	InitListHead(&this->m_lhIdleUnit);
	this->m_uIdleUnitCount = 0;

	this->m_uUnitIdIndex = 1;

	InitListHead(&this->m_lhIdleGoods);
	this->m_uIdleGoodsCount = 0;
	
	this->m_uBatchIdIndex = GameSceneIdMax + 1;

	InitListHead(&this->m_lhSceneIdle);

	this->m_uIdleSceneCount = 0;

	g_pGameMemoryManager = this;
}

GameMemoryManager::~GameMemoryManager()
{
	g_pGameMemoryManager = NULL;
}

GameMemoryManager* GameMemoryManager::GetInstance()
{
	return g_pGameMemoryManager;
}

bool GameMemoryManager::Initialize()
{
	/*单位相关*/
	InitListHead(&this->m_lhIdleUnit);
	this->m_uIdleUnitCount = 0;

	this->m_uUnitIdIndex = 1;

	/*物品相关*/
	InitListHead(&this->m_lhIdleGoods);
	this->m_uIdleGoodsCount = 0;

	/*场景相关*/
	this->m_uBatchIdIndex = GameSceneIdMax + 1;
	InitListHead(&this->m_lhSceneIdle);

	uint uHashTableShift = 20;
	uint uHashTableSize = 0xFFFFFFFFU >> uHashTableShift;
	uint uHashTableDefaultAllocNum = GameSceneIdMax;
	if (this->m_mapSceneObjectList.Initialize(uHashTableSize, uHashTableShift, 1, GameSceneIdMax) == false)
	{
		ErrorLog(TEXT("初始化场景对象列表失败!"));
		return false;
	}

	this->m_uIdleSceneCount = 0;




	//初始化时获取全局配置，预分配单位，物品，场景等内存数据



	return true;
}










void GameMemoryManager::CheckIdleCount()
{
	if (this->m_uIdleUnitCount < 10)
	{

	}

	if (this->m_uIdleGoodsCount < 10)
	{

	}

	if (this->m_uIdleSceneCount < 10)
	{

	}
}

GameUnit* GameMemoryManager::NewUnit()
{
	GameUnit* pUnit = GNew GameUnit();

	if (pUnit == NULL)
	{
		ErrorLog(TEXT("单位信息内存分配失败！"));
		return NULL;
	}

	return pUnit;
}

GameUnit* GameMemoryManager::AllocIdleUnit()
{
	GameUnit* pUnit = NULL;

	this->m_lockerIdleUnit.Lock();

	PListHead plhTemp = this->m_lhIdleUnit.Next;

	if (plhTemp != &this->m_lhIdleUnit)
	{
		pUnit = ListEntry(plhTemp, GameUnit, list);

		ListDel(plhTemp);

		this->m_uIdleUnitCount--;
	}

	this->m_lockerIdleUnit.UnLock();

	if (pUnit == NULL)
	{
		pUnit = this->NewUnit();
	}

	return pUnit;
}

void GameMemoryManager::ReleaseIdleUnit(GameUnit* pUnit)
{
	this->m_lockerIdleUnit.Lock();

	pUnit->Release();

	ListAddHead(&pUnit->list, &this->m_lhIdleUnit);

	this->m_uIdleUnitCount++;

	this->m_lockerIdleUnit.UnLock();
}


uint GameMemoryManager::AllocUnitId(uint uKind)
{
	uint uId = this->m_uUnitIdIndex;

	this->m_uUnitIdIndex++;

	return uId;
}

GoodsItem* GameMemoryManager::NewGoods()
{
	GoodsItem* pGds = GNew GoodsItem();

	if (pGds == NULL)
	{
		ErrorLog(TEXT("物品信息内存分配失败！"));
		return NULL;
	}

	return pGds;
}

GoodsItem* GameMemoryManager::AllocIdleGoods()
{
	GoodsItem* pGoods = NULL;

	this->m_lockerIdleGoods.Lock();

	PListHead plhTemp = this->m_lhIdleGoods.Next;

	if (plhTemp != &this->m_lhIdleGoods)
	{
		pGoods = ListEntry(plhTemp, GoodsItem, list);

		ListDel(plhTemp);

		this->m_uIdleGoodsCount--;
	}

	this->m_lockerIdleGoods.UnLock();

	if (pGoods == NULL)
	{
		pGoods = this->NewGoods();
	}

	return pGoods;
}

void GameMemoryManager::ReleaseIdleGoods(GoodsItem* pGoods)
{
	this->m_lockerIdleGoods.Lock();

	ListAddTail(&pGoods->list, &this->m_lhIdleGoods);

	this->m_uIdleGoodsCount++;

	this->m_lockerIdleGoods.UnLock();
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
		ErrorLog(TEXT("创建地图[%d-%llu]副本失败，内存分配失败"), uSceneId, u64RepId);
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

		this->m_uIdleSceneCount--;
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

	this->m_uIdleSceneCount++;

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
