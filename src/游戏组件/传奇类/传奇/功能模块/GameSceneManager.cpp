#include "../stdafx.h"

GameSceneManager* g_pGameSceneManager = NULL;

GameSceneManager::GameSceneManager()
{
	ZeroMemory(this->m_pThreadsNormal, sizeof(this->m_pThreadsNormal));
	ZeroMemory(this->m_pThreadsGroup, sizeof(this->m_pThreadsGroup));

	ZeroMemory(&this->m_ProcessInfo, sizeof(this->m_ProcessInfo));
	ZeroMemory(this->m_ProcessInfoGroup, sizeof(this->m_ProcessInfoGroup));

	InitListHead(&this->m_ProcessInfo.lhScenes);

	for (uint i = 0; i < GameSceneGroupCountMax; i++)
	{
		InitListHead(&this->m_ProcessInfoGroup[i].lhScenes);
	}

	g_pGameSceneManager = this;
}

GameSceneManager::~GameSceneManager()
{
	g_pGameSceneManager = NULL;
}

GameSceneManager* GameSceneManager::GetInstance()
{
	return g_pGameSceneManager;
}

bool GameSceneManager::InitHashTables()
{
	uint uHashTableShiftNormal = 20;
	uint uHashTableSizeNormal = 0xFFFFFFFFU >> uHashTableShiftNormal;

	uint uHashTableShiftEndless = 10;
	uint uHashTableSizeEndless = 0xFFFFFFFFU >> uHashTableShiftEndless;

	uint uHashTableShiftBlockUnitInfo = 20;
	uint uHashTableSizeBlockUnitInfo = 0xFFFFFFFFU >> uHashTableShiftBlockUnitInfo;

	for (uint i = 1; i <= GameSceneIdMax; i++)
	{
		PSceneConfig pConfig = GameGlobalData::GetInstance()->GetSceneConfig(i);

		if (pConfig == NULL) continue;
		
		if (pConfig->cbEndlessMap == 0)
		{
			if (this->m_mapScenes[i - 1].Initialize(uHashTableSizeNormal, uHashTableShiftNormal, 1, 0) == false)
			{
				ErrorLog(TEXT("游戏场景管理初始化失败，HashTable[%d]初始化失败."), i);
				return false;
			}
		}
		else
		{
			if (this->m_mapScenes[i - 1].Initialize(uHashTableSizeEndless, uHashTableShiftEndless, 1, 4096) == false)
			{
				ErrorLog(TEXT("游戏场景管理初始化失败，HashTable[%d]初始化失败."), i);
				return false;
			}
		}
	}

	return true;
}

bool GameSceneManager::Initialize()
{
	if (this->InitHashTables() == false) return false;

	GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

	PGlobalConstants pGlobal = pGlobalData->GetGlobalConstants();

	for (uint i = 0; i < pGlobal->scene.uSceneThreadNormalCount; i++)
	{
		this->m_pThreadsNormal[i] = GNew Thread([this]() {
			this->SceneDealerThread(&this->m_ProcessInfo, false);
			});

		if (this->m_pThreadsNormal[i] == NULL)
		{
			ErrorLog(TEXT("场景管理线程[%d] 创建失败."));
			return false;
		}

		if (this->m_pThreadsNormal[i]->Start() == false)
		{
			ErrorLog(TEXT("场景管理线程[%d] 启动失败."));
			return false;
		}
	}

	for (uint i = 0; i < pGlobal->scene.uSceneThreadGroupCount; i++)
	{
		PSceneProcessInfo pInfo = &this->m_ProcessInfoGroup[i];

		this->m_pThreadsGroup[i] = GNew Thread([this, pInfo]() {
			this->SceneDealerThread(pInfo, true);
		});

		if (this->m_pThreadsGroup[i] == NULL)
		{
			ErrorLog(TEXT("场景管理线程[%d] 创建失败."));
			return false;
		}

		if (this->m_pThreadsGroup[i]->Start() == false)
		{
			ErrorLog(TEXT("场景管理线程[%d] 启动失败."));
			return false;
		}
	}

	//创建所有基础场景
	for (uint i = 1; i < GameSceneIdMax; i++)
	{
		PSceneConfig pSceneConfig = pGlobalData->GetSceneConfig(i);

		if (pSceneConfig == NULL) continue;

		GameScene * pScene = GetActiveScene(i, 0);

		if (pScene == NULL) {
			return false;
		}

		Debug4Log(TEXT("创建场景: [%d - %s] 成功"), pSceneConfig->sName);
	}

	return true;
}

void GameSceneManager::PushProcessScene(GameScene* pScene)
{
	uint uGroup = pScene->GetSceneGroup();

	PSceneProcessInfo pProcessInfo = NULL;

	if (IsValidMapGroupId(uGroup))
	{
		pProcessInfo = &this->m_ProcessInfoGroup[uGroup - 1];
	}
	else
	{
		pProcessInfo = &this->m_ProcessInfo;
	}

	this->PushProcessScene(pProcessInfo, pScene);
}

void GameSceneManager::PushProcessScene(PSceneProcessInfo pInfo, GameScene* pScene)
{
	this->m_locker.Lock();

	ListAddTail(&pScene->list, &pInfo->lhScenes);
	pInfo->uCount++;

	this->m_locker.UnLock();
}

GameScene* GameSceneManager::PopProcessScene(PSceneProcessInfo pInfo)
{
	this->m_locker.Lock();

	PListHead plhScene = pInfo->pIter;
	GameScene* pScene = NULL;

	pInfo->pIter = pInfo->pIter->Next;

	if (plhScene != &pInfo->lhScenes)
	{
		ListDel(plhScene);

		pScene = ListEntry(plhScene, GameScene, list);

		pInfo->uCount--;
	}

	this->m_locker.UnLock();

	return pScene;
}

GameScene* GameSceneManager::GetActiveScene(uint uSceneId, uint64 u64RepId)
{
	PSceneConfig pConfig = GameGlobalData::GetInstance()->GetSceneConfig(uSceneId);

	GameScene* pScene = NULL;

	this->m_locker.Lock();

	SceneMap* pMap = &this->m_mapScenes[uSceneId - 1];

	auto iter = pMap->find(u64RepId);

	if (iter == pMap->end())
	{
		GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

		pScene = pGMM->AllocScene(uSceneId, u64RepId);

		if (pScene != NULL)
		{
			if (pScene->Active(uSceneId, u64RepId) == false)
			{
				pScene->Release();
				pGMM->ReleaseScene(pScene);
				pScene = NULL;
			}
			else
			{
				(*pMap)[u64RepId] = pScene;

				this->PushProcessScene(pScene);
			}
		}
	}
	else
	{
		pScene = iter->second;
	}

	if (pScene != NULL) pScene->OnActive();

	this->m_locker.UnLock();

	return pScene;
}

void GameSceneManager::SceneDealerThread(PSceneProcessInfo pInfo, bool bGroupScene)
{
	//this function logic:
	// first check if the scene count is 0, if the scene count is 0, wait 1 second and return
	// then pop the scene from the list and process it use OnSceneLogic()
	// then check if the scene need to be released use IsNeedRelease()
	// if the scene need to be released, release it use pScene->Release() and pGMM->ReleaseScene(pScene).
	// if the scene need not to be released, push it back to the list use PushProcessScene(pInfo, pScene)
	// if the scene count is 0, wait 1 second and return
	// if bGroupScene is true, the max process count is uSceneCount
	// if bGroupScene is false, the max process count is (uSceneCount / GameGlobalData::GetInstance()->GetGlobalConstants()->scene.uSceneNormalThreadCount) + 1


	uint uSceneCount = pInfo->uCount;
	uint uHasProcessCount = 0;
	uint uThreadCount = GameGlobalData::GetInstance()->GetGlobalConstants()->scene.uSceneThreadNormalCount;
	uint uNeedProcessCount = uSceneCount;

	if (!bGroupScene)
	{
		uNeedProcessCount = uSceneCount / uThreadCount + 1;

		if (uNeedProcessCount > uSceneCount) uNeedProcessCount = uSceneCount;
	}

	GameScene* pScene = NULL;
	GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

	if (uSceneCount == 0)
	{
		Waiting(1000);
		return;
	}

	while (uHasProcessCount < uSceneCount)
	{
		pScene = this->PopProcessScene(pInfo);

		if (pScene != NULL)
		{
			pScene->OnSceneLogic();

			this->m_locker.Lock();

			if (pScene->IsNeedRelease())
			{
				//释放
				pScene->Release();
				pGMM->ReleaseScene(pScene);
			}
			else
			{
				this->PushProcessScene(pInfo, pScene);
			}

			this->m_locker.UnLock();

			uHasProcessCount++;
		}
		else
		{
			Waiting(1000);
			return;
		}
	}

	Waiting(1);
}
