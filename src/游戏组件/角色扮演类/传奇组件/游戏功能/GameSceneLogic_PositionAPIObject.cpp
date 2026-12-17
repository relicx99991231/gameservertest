#include "../stdafx.h"


void GameScene::PosAddGoods(GoodsItemInfo* pGds, int nPosX, int nPosY)
{
	int nPos = nPosX + nPosY * this->GetSceneWidth();

	ListAddTail(&pGds->list, &this->m_pObjectList[nPos].listgoods);
}

void GameScene::PosDelGoods(GoodsItemInfo* pGds, int nPosX, int nPosY)
{
	int nPos = nPosX + nPosY * this->GetSceneWidth();

	ListDel(&pGds->list);
}

void GameScene::PosAddUnit(GameUnit* pUnit, int nPosX, int nPosY)
{
	int nPos = nPosX + nPosY * this->GetSceneWidth();

	ListAddTail(&pUnit->listarray, &this->m_pObjectList[nPos].listunits);
}

void GameScene::PosDelUnit(GameUnit* pUnit, int nPosX, int nPosY)
{
	int nPos = nPosX + nPosY * this->GetSceneWidth();

	ListDel(&pUnit->listarray);
}

void GameScene::UpdateUnitPos(GameUnit* pUnit, PGameVec2 pOldPos, PGameVec2 pNewPos)
{
	if (pOldPos != NULL && pNewPos != NULL)
	{
		this->PosDelUnit(pUnit, pOldPos->x, pOldPos->y);
		this->PosAddUnit(pUnit, pNewPos->x, pNewPos->y);

		pUnit->OnUnitPosChange(pNewPos);
	}
	else if (pOldPos == NULL && pNewPos != NULL)
	{
		ListAddTail(&pUnit->list, &this->m_lhUnitList);
		this->PosAddUnit(pUnit, pNewPos->x, pNewPos->y);

		UnitMapInfo info;
		info.pScene = this;
		info.pos = *pNewPos;

		pUnit->OnUnitMapChange(&info);
	}
	else if (pOldPos != NULL && pNewPos == NULL)
	{
		this->PosDelUnit(pUnit, pOldPos->x, pOldPos->y);
		ListDel(&pUnit->list);

		UnitMapInfo info = { 0 };

		pUnit->OnUnitMapChange(&info);
	}
}

bool GameScene::UnitTryStepMove(PGameVec2 pOldPos, PGameVec2 pNewPos, int nStep, Directions eDir, bool bNeedMoveAll)
{
	int nCanMoveStep = 0;

	int nX = pOldPos->x;
	int nY = pOldPos->y;

	int nXInc = 0;
	int nYInc = 0;

	switch (eDir)
	{
	case Direction_T:
		nYInc = -1;
		break;
	case Direction_RT:
		nXInc = 1;
		nYInc = -1;
		break;
	case Direction_R:
		nXInc = 1;
		break;
	case Direction_RB:
		nXInc = 1;
		nYInc = 1;
		break;
	case Direction_B:
		nYInc = 1;
		break;
	case Direction_LB:
		nXInc = -1;
		nYInc = 1;
		break;
	case Direction_L:
		nXInc = -1;
		break;
	case Direction_LT:
		nXInc = -1;
		nYInc = -1;
		break;
	}

	int nWidth = this->m_pSceneBlockInfo->nWidth;
	int nHeight = this->m_pSceneBlockInfo->nHeight;

	while (nCanMoveStep < nStep)
	{
		nX += nXInc;
		nY += nYInc;

		if (nX < 0 || nX >= nWidth ||
			nY < 0 || nY >= nHeight) break;

		int nPos = nX + nY * this->GetSceneWidth();

		if (this->IsPosCanPlaceUnit(nPos, false))
		{
			nCanMoveStep++;
			continue;
		}

		break;
	}

	if (bNeedMoveAll && nCanMoveStep != nStep)
	{
		return false;
	}

	pNewPos->x = pOldPos->x + nXInc * nCanMoveStep;
	pNewPos->y = pOldPos->y + nYInc * nCanMoveStep;

	return true;
}