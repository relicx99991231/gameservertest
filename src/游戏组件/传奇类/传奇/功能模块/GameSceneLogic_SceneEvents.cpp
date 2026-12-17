#include "../stdafx.h"


void GameScene::OnEventUnitEnter(PSceneEventUnitEnter pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		ErrorLog(TEXT("单位[%d-%d] 进入场景失败，找不到单位数据."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	this->OnUnitEnter(pUnit, pEvent->vecEnterPos);
}

void GameScene::OnEventUnitLeave(PSceneEventUnitLeave pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		ErrorLog(TEXT("单位[%d-%d] 离开场景失败，未找到指定单位."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->IsSameScene(this) == false)
	{
		Warn3Log(TEXT("单位[%d-%d] 离开场景失败，单位已经离开."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	this->OnUnitLeave(pUnit, pEvent->uNewSceneId, pEvent->u64NewSceneRepId, pEvent->vecNewPos);
}

void GameScene::OnEventUnitOnline(PSceneEventUnitOnline pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		ErrorLog(TEXT("单位[%d-%d] 上线失败，未找到指定单位."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->GetUnitKind() != UnitKind_Role)
	{
		ErrorLog(TEXT("单位[%d-%d] 上线失败，目前不支持非角色单位上线."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->IsSameScene(this) == false)
	{
		Warn3Log(TEXT("单位[%d-%d] 离开场景失败，单位已经离开."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	this->OnUnitOnline(pUnit, &pEvent->controller, &pEvent->cbHasOnline);
}

void GameScene::OnEventUnitOffline(PSceneEventUnitOffline pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		ErrorLog(TEXT("单位[%d-%d] 离线失败，未找到指定单位."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->GetUnitKind() != UnitKind_Role)
	{
		ErrorLog(TEXT("单位[%d-%d] 离线失败，目前不支持非角色单位离线."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->IsSameScene(this) == false)
	{
		Warn3Log(TEXT("单位[%d-%d] 离线失败，单位已经离开."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	this->OnUnitOffline(pUnit);
}

void GameScene::OnEventUnitMove(PSceneEventUnitMove pEvent)
{
	GameUnit* pUnit = GameUnitManager::GetInstance()->FindUnit(pEvent->uUnitId, pEvent->uUnitKind);

	if (pUnit == NULL)
	{
		ErrorLog(TEXT("单位[%d-%d] 移动失败，未找到指定单位."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	if (pUnit->IsSameScene(this) == false)
	{
		Warn3Log(TEXT("单位[%d-%d] 移动失败，单位已经离开."), pEvent->uUnitKind, pEvent->uUnitId);
		return;
	}

	PUnitPosInfo pPos = pUnit->GetUnitPosInfo();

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

	posOld = pPos->vecPos;

	if (this->UnitTryStepMove(&posOld, &posNew, nStep, pEvent->eMoveDirection, true) == false)
	{
		
		//移动失败
		//发送单位坐标
	}
	else
	{
		this->OnUnitMove(pUnit, pEvent->eMoveType, pEvent->eMoveDirection, &posOld, &posNew);
	}
}

void GameScene::OnEventUnitSkill(PSceneEventUnitSkill pEvent){}
void GameScene::OnEventUnitCommand(PSceneEventUnitCommand pEvent){}