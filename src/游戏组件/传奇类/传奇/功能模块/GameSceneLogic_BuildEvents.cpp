#include "../stdafx.h"

void GameScene::PushSceneEvent(PSceneEvent pEvent)
{
	this->m_ctxInfo.locker.Lock();

	ListAddTail(&pEvent->lhEvent, &this->m_ctxInfo.list);

	this->m_ctxInfo.locker.UnLock();
}

void GameScene::BuildEventUnitEnter(uint uUnitId, uint uUnitKind, PGameVec3 vecPos)
{
	PSceneEventUnitEnter pEvent = PNew SceneEventUnitEnter();

	ZeroMemory(pEvent, sizeof(SceneEventUnitEnter));
	InitListHead(&pEvent->lhEvent);
	pEvent->eType = Event_UnitEnter;
	pEvent->uUnitId = uUnitId;
	pEvent->uUnitKind = uUnitKind;

	pEvent->vecEnterPos = *vecPos;
}

void GameScene::BuildEventUnitLeave(uint uUnitId, uint uUnitKind, uint uNewSceneId, uint64 u64NewSceneRepId, PGameVec3 vecNewPos)
{
	PSceneEventUnitLeave pEvent = PNew SceneEventUnitLeave();

	ZeroMemory(pEvent, sizeof(SceneEventUnitLeave));
	InitListHead(&pEvent->lhEvent);
	pEvent->eType = Event_UnitLeave;
	pEvent->uUnitId = uUnitId;
	pEvent->uUnitKind = uUnitKind;

	pEvent->uNewSceneId = uNewSceneId;
	pEvent->u64NewSceneRepId = u64NewSceneRepId;
	pEvent->vecNewPos = *vecNewPos;
}


void GameScene::BuildEventUnitOnline(uint uUnitId, uint uUnitKind, byte cbHasOnline, PGameController pController)
{
	PSceneEventUnitOnline pEvent = PNew SceneEventUnitOnline();

	ZeroMemory(pEvent, sizeof(SceneEventUnitOnline));
	InitListHead(&pEvent->lhEvent);
	pEvent->eType = Event_UnitOnline;
	pEvent->uUnitId = uUnitId;
	pEvent->uUnitKind = uUnitKind;

	pEvent->controller = *pController;
	pEvent->cbHasOnline = cbHasOnline;

	this->PushSceneEvent(pEvent);
}

void GameScene::BuildEventUnitOffline(uint uUnitId, uint uUnitKind)
{
	PSceneEventUnitOnline pEvent = PNew SceneEventUnitOnline();

	ZeroMemory(pEvent, sizeof(SceneEventUnitOnline));
	InitListHead(&pEvent->lhEvent);
	pEvent->eType = Event_UnitOffline;
	pEvent->uUnitId = uUnitId;
	pEvent->uUnitKind = uUnitKind;

	this->PushSceneEvent(pEvent);
}

void GameScene::BuildEventUnitMove(uint uUnitId, uint uUnitKind, Directions eMoveDirection, MoveTypes eMoveType)
{
	PSceneEventUnitMove pEvent = PNew SceneEventUnitMove();

	ZeroMemory(pEvent, sizeof(SceneEventUnitMove));
	InitListHead(&pEvent->lhEvent);
	pEvent->eType = Event_UnitMove;
	pEvent->uUnitId = uUnitId;
	pEvent->uUnitKind = uUnitKind;

	pEvent->eMoveDirection = eMoveDirection;
	pEvent->eMoveType = eMoveType;

	this->PushSceneEvent(pEvent);
}