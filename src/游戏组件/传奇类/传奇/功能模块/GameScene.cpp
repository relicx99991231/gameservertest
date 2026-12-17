#include "../stdafx.h"


GameScene::GameScene(uint uBatchId)
{
	InitListHead(&this->list);

	InitListHead(&this->m_ctxInfo.list);

	this->m_uBatchId = uBatchId;

	this->m_uSceneId = 0;
	this->m_u64RepId = 0;

	this->m_u64ActiveTick = GetTickCount64R();

	this->m_pSceneConfig = NULL;
	this->m_pSceneBlockInfo = NULL;

	InitListHead(&this->m_lhUnitList);
	InitListHead(&this->m_lhGoodsList);
	this->m_pObjectList = NULL;

	this->m_u64TimerTick = 0;

	this->m_nOnlineRoleCount = 0;
}

GameScene::~GameScene()
{

}

bool GameScene::Active(uint uSceneId, uint64 u64RepId)
{
	this->m_uSceneId = uSceneId;
	this->m_u64RepId = u64RepId;

	GameGlobalData* pGGD = GameGlobalData::GetInstance();
	GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

	this->m_pSceneConfig = pGGD->GetSceneConfig(uSceneId);

	if (this->m_pSceneConfig == NULL)
	{
		ErrorLog(TEXT("场景[%d]初始化失败，地图配置未找到。"), this->m_uSceneId);
		return false;
	}

	this->m_pSceneBlockInfo = this->m_pSceneConfig->pBlockInfo;

	this->m_pObjectList = 
		pGMM->AllocSceneObjectList(this->m_pSceneConfig->pBlockInfo->nWidth, 
			this->m_pSceneConfig->pBlockInfo->nHeight);

	if (this->m_pObjectList == NULL)
	{
		ErrorLog(TEXT("场景[%d]初始化失败，地图物体索引分配失败。"), this->m_uSceneId);
		return false;
	}

	this->OnActive();

	return true;
}

void GameScene::Release()
{
	GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

	if (this->m_pObjectList != NULL)
	{
		pGMM->ReleaseSceneObjectList(this->m_pSceneConfig->pBlockInfo->nWidth,
			this->m_pSceneConfig->pBlockInfo->nHeight, this->m_pObjectList);
	}

	this->m_uSceneId = 0;
	this->m_u64RepId = 0;

	this->m_pSceneConfig = NULL;
	this->m_pSceneBlockInfo = NULL;
	this->m_pObjectList = NULL;
}

uint64 GameScene::OnSceneEvent()
{
	uint64 u64TickCurr = GetTickCount64R();

	//检测定时器？
	this->m_ctxInfo.locker.Lock();

	ListHead* plhEventList = ListRemoveAll(&this->m_ctxInfo.list);

	this->m_ctxInfo.locker.UnLock();

	ListHead* plhPushBackEvents = NULL;

	if (plhEventList == NULL)
	{
		return GetTickCount64R() - u64TickCurr;
	}

	while (plhEventList)
	{
		ListHead* plhEvent = plhEventList;
		plhEventList = plhEventList->Next;

		if (plhEvent == plhEventList)
		{
			plhEventList = NULL;
		}
		else
		{
			ListDel(plhEvent);
		}

		PSceneEvent pEvent = ListEntry(plhEvent, SceneEvent, lhEvent);

		uint64 u64TickCurrent = GetTickCount64R();

		if (pEvent->u64DelayDeal < u64TickCurrent)
		{
			pEvent->bNeedDelayDeal = false;

			switch (pEvent->eType)
			{
			case Event_UnitEnter:
				{
					ErrorLog(TEXT("场景[%d]事件异常，不应该存在进入场景通知。"), this->m_uSceneId);
					//this->OnEventUnitEnter((PSceneEventUnitEnter)pEvent);
				}
				break;
			case Event_UnitLeave:
				{
					ErrorLog(TEXT("场景[%d]事件异常，不应该存在离开场景通知。"), this->m_uSceneId);
					//this->OnEventUnitLeave((PSceneEventUnitLeave)pEvent);
				}
				break;
			case Event_UnitOnline:
				{
					this->OnEventUnitOnline((PSceneEventUnitOnline)pEvent);
				}
				break;
			case Event_UnitOffline:
				{
					this->OnEventUnitOffline((PSceneEventUnitOffline)pEvent);
				}
				break;
			case Event_UnitMove:
				{
					this->OnEventUnitMove((PSceneEventUnitMove)pEvent);
				}
				break;
			case Event_UnitSkill:
				{
					this->OnEventUnitSkill((PSceneEventUnitSkill)pEvent);
				}
				break;
			case Event_UnitCommand:
				{
					this->OnEventUnitCommand((PSceneEventUnitCommand)pEvent);
				}
				break;
			}

			if (pEvent->bNeedDelayDeal)
			{
				pEvent->u64DelayDealTimes++;
			}
		}

		if (pEvent->bNeedDelayDeal)
		{
			if (plhPushBackEvents == NULL)
			{
				plhPushBackEvents = &pEvent->lhEvent;
			}
			else
			{
				ListAddTail(&pEvent->lhEvent, plhPushBackEvents);
			}
		}
		else
		{
			SafePDelete(pEvent);
		}
	}

	if (plhPushBackEvents != NULL)
	{
		this->m_ctxInfo.locker.Lock();

		ListAddListHead(plhPushBackEvents, &this->m_ctxInfo.list);

		this->m_ctxInfo.locker.UnLock();
	}

	return GetTickCount64R() - u64TickCurr;
}

void GameScene::SendConnMessage(ushort usCmdId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	PTableFrame->SendGameMessage(pConnInfo, usCmdId, pvData, usDataSize);
}

void GameScene::BroadcastMessage(ushort usCmdId, pvoid pvData, ushort usDataSize)
{
	if (this->HasOnlineRole() == false) return;

	PTableFrame->BroadcastGameMessage(usCmdId, pvData, usDataSize, this->m_uBatchId);
}
