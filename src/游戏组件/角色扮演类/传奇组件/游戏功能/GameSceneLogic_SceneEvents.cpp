#include "../stdafx.h"



void GameScene::OnEventUnitEnter(PSceneEventUnitEnter pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		NormalLog(Log_SceneError, TEXT("单位[%d-%d] 进入场景失败，找不到单位数据."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->IsTransing() == false)
	{
		NormalLog(Log_SceneWarning, TEXT("单位[%d-%d] 进入场景失败，已进入其他场景."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	GameVec2 pos = this->GetRangePos(pEvent->vecEnterPos.x, pEvent->vecEnterPos.y, pEvent->vecEnterPos.z);

	NormalLog(Log_SceneDebug, TEXT("单位[%d-%d] 等级[%llu] 进入场景[%d-%llu]"), pUnit->GetUnitKind(), pUnit->GetUnitId(), pUnit->GetUnitLevelInfo()->u64Level, this->GetSceneId(), this->GetRepId());

	this->UpdateUnitPos(pUnit, NULL, &pos);

	this->BroadcastUnitEnter(pUnit, true, false);
}

void GameScene::OnEventUnitLeave(PSceneEventUnitLeave pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		NormalLog(Log_SceneError, TEXT("单位[%d-%d] 离开场景失败，未找到指定单位."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->IsSameScene(this) == false)
	{
		NormalLog(Log_SceneWarning, TEXT("单位[%d-%d] 离开场景失败，单位已经离开."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	auto pfnUnitLeave = [this, pUnit]() {
		PUnitMapInfo pMapInfo = pUnit->GetUnitMapInfo();

		this->UpdateUnitPos(pUnit, &pMapInfo->pos, NULL);

		this->BroadcastUnitLeave(pUnit);

		NormalLog(Log_SceneDebug, TEXT("单位[%d-%d] 等级[%llu] 离开场景[%d-%llu]"), pUnit->GetUnitKind(), pUnit->GetUnitId(), pUnit->GetUnitLevelInfo()->u64Level, this->GetSceneId(), this->GetRepId());
	};

	if (IsValidMapId(pEvent->uNewSceneId))
	{
		GameSceneManager* pSceneManager = GameSceneManager::GetInstance();

		GameScene* pScene = pSceneManager->GetActiveScene(pEvent->uNewSceneId, pEvent->u64NewSceneRepId);

		if (pScene == NULL)
		{
			NormalLog(Log_SceneError, TEXT("单位[%d-%d] 离开场景失败，目标场景[%d-%llu]申请失败."), pEvent->uUnitKind, pEvent->uUnitId, pEvent->uNewSceneId, pEvent->u64NewSceneRepId);
			return;
		}

		pfnUnitLeave();

		pScene->BuildEventUnitEnter(pEvent->uUnitId, pEvent->uUnitKind, &pEvent->vecNewPos);
	}
	else
	{
		pfnUnitLeave();
	}

	return;
}

void GameScene::OnEventUnitOnline(PSceneEventUnitOnline pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		NormalLog(Log_SceneError, TEXT("单位[%d-%d] 上线失败，未找到指定单位."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->GetUnitKind() != UnitKind_Role)
	{
		NormalLog(Log_SceneError, TEXT("单位[%d-%d] 上线失败，不应该到达此处."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->IsSameScene(this) == false)
	{
		NormalLog(Log_SceneWarning, TEXT("单位[%d-%d] 离开场景失败，单位已经离开."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}


	NormalLog(Log_SceneDebug, TEXT("单位[%d-%d] 等级[%llu] 场景上线[%d-%llu]"),
		pUnit->GetUnitKind(), pUnit->GetUnitId(), pUnit->GetUnitLevelInfo()->u64Level, this->GetSceneId(), this->GetRepId());

	GameRole* pRole = (GameRole*)pUnit;

	pRole->UpdateConnInfoScene(&pEvent->connInfo);

	pRole->SceneNoticeOnline();

	{
		//设置批次ID
		SubGateNotice_NetBatchId notice = { 0 };
		notice.uBatchId = this->m_uBatchId;
		notice.uNetSocketId = pEvent->connInfo.uUserSocket;
		notice.uUserId = pEvent->connInfo.uUserId;

		PFrameService->SendMessage(pEvent->connInfo.uGateSocket, MainId_Gate_Notice, SubId_Gate_Notice_NetBatchId, &notice, sizeof(notice));
	}

	if (pEvent->cbHasOnline == 0)
	{
		this->m_nOnlineRoleCount++;
	}

	{
		//发送场景怪物
		this->BroadcastUnitEnter(pUnit, false, true);
	}
}

void GameScene::OnEventUnitOffline(PSceneEventUnitOffline pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		NormalLog(Log_SceneError, TEXT("单位[%d-%d] 离线失败，未找到指定单位."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->GetUnitKind() != UnitKind_Role)
	{
		NormalLog(Log_SceneError, TEXT("单位[%d-%d] 离线失败，不应该到达此处."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	NormalLog(Log_SceneDebug, TEXT("单位[%d-%d] 等级[%llu] 场景离线[%d-%llu]"),
		pUnit->GetUnitKind(), pUnit->GetUnitId(), pUnit->GetUnitLevelInfo()->u64Level, this->GetSceneId(), this->GetRepId());

	GameRole* pRole = (GameRole*)pUnit;

	pRole->UpdateConnInfoScene(NULL);

	if (this->m_nOnlineRoleCount <= 0)
	{
		ASSERT(0);
		NormalLog(Log_SceneError, TEXT("单位[%d-%d] 离线失败，不应该到达此处."), pEvent->uUnitKind, pEvent->uUnitId);
	}

	this->m_nOnlineRoleCount--;
}

void GameScene::OnEventUnitMove(PSceneEventUnitMove pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		NormalLog(Log_SceneError, TEXT("单位[%d-%d] 移动失败，未找到指定单位."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->IsSameScene(this) == false)
	{
		NormalLog(Log_SceneWarning, TEXT("单位[%d-%d] 移动失败，单位已经离开."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	PUnitMapInfo pMap = pUnit->GetUnitMapInfo();

	int nStep = 1;

	switch (pEvent->eMoveType)
	{
	case MoveType_Walk:
		nStep = 1;
		break;
	case MoveType_Run:
		nStep = 2;
		break;
	}

	GameVec2 posOld, posNew;

	posOld = pMap->pos;

	if (this->UnitTryStepMove(&posOld, &posNew, nStep, pEvent->eMoveDirection, true) == false)
	{
		//移动失败
		//发送移动失败消息
		SubSceneNotice_NetUnitMoveFail notice = { 0 };
	}
	else
	{
		this->OnUnitMove(pUnit, pEvent->eMoveType, pEvent->eMoveDirection, &posOld, &posNew);
	}
}

