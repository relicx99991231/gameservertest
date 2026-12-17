#include "../stdafx.h"

bool GameScene::PointToPos(int x, int y, int& pos)
{
	if (x < 0 || x >= this->m_pSceneBlockInfo->nWidth ||
		y < 0 || y >= this->m_pSceneBlockInfo->nHeight)
	{
		return false;
	}

	pos = x + y * this->m_pSceneBlockInfo->nWidth;

	return true;
}

int GameScene::PointToPosForce(int x, int y)
{
	return x + y * this->m_pSceneBlockInfo->nWidth;
}

bool GameScene::IsPosHasAliveUnit(int pos)
{
	PListHead pHead = &this->m_pObjectList[pos].listunits;

	PListHead pNext = pHead->Next;

	while (pNext != pHead)
	{
		GameUnit* pUnit = ListEntry(pNext, GameUnit, listarray);

		if (pUnit->IsAlive()) return true;
	}

	return false;
}

bool GameScene::IsPosCanPlaceUnit(int nPos, bool bCrossAble)
{
	if (this->m_pSceneBlockInfo->pSceneBlockItems == NULL || this->m_pSceneBlockInfo->pSceneBlockItems[nPos].cbForbidMove == 0)
	{
		if (bCrossAble || this->IsPosHasAliveUnit(nPos) == false)
		{
			return true;
		}
	}

	return false;
}

GameVec2 GameScene::GetRandPos()
{
	int nWidth = this->m_pSceneBlockInfo->nWidth;
	int nHeight = this->m_pSceneBlockInfo->nHeight;

	int nX = RandS() % nWidth;
	int nY = RandS() % nHeight;

	int nOffset = nY * nWidth + nX;

	if (this->m_pSceneBlockInfo->pSceneBlockItems[nOffset].cbForbidMove == 0)
	{
		return { nX, nY };
	}
	else
	{
		int nRand = RandS() % Direction_Max;

		nOffset = this->m_pSceneBlockInfo->pSceneBlockItems[nOffset].nRandMoveablePos[nRand];

		nX = nOffset % nWidth;
		nY = nOffset / nWidth;

		return { nX, nY };
	}
}

GameVec2 GameScene::GetRangePos(int x, int y, int r)
{
	int nWidth = this->m_pSceneBlockInfo->nWidth;
	int nHeight = this->m_pSceneBlockInfo->nHeight;

	if (x < 0 || y < 0 || r < 0)
	{
		return this->GetRandPos();
	}

	//随机选择一个坐标
	//然后在半径范围内

	for (int i = -r; i <= r; i++)
	{
		int destX = x + RandS() % (2 * r + 1) - r;
		int destY = y + RandS() % (2 * r + 1) - r;

		if (destX < 0 || destX >= nWidth ||
			destY < 0 || destY >= nHeight) continue;

		int nPos = destX + destY * nWidth;

		int nRand = RandS() % Direction_Max;

		int nOffset = this->m_pSceneBlockInfo->pSceneBlockItems[nPos].nNearMoveablePos[nRand];

		int nX = nOffset % nWidth;
		int nY = nOffset / nWidth;

		return { nX, nY };
	}

	return this->GetRandPos();
}

void GameScene::DirectionInc(int& x, int& y, uint uDir, uint uStep)
{
	int nXInc = 0;
	int nYInc = 0;

	switch (uDir)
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

	x = nXInc * uStep;
	y = nYInc * uStep;
}

uint GameScene::PosDistance(PGameVec2 pA, PGameVec2 pB)
{
	auto a = pA->x - pB->x;
	auto b = pA->y - pB->y;

	if (a < 0) a *= -1;
	if (b < 0) b *= -1;

	return (uint)(a > b ? a : b);
}

uint GameScene::GetTargetDirection(PGameVec2 pFrom, PGameVec2 pTo)
{
	uint uDir = Direction_Max;

	if (pFrom->x > pTo->x)
	{
		if (pFrom->y > pTo->y)
		{
			uDir = Direction_LT;
		}
		else if (pFrom->y == pTo->y)
		{
			uDir = Direction_L;
		}
		else
		{
			uDir = Direction_LB;
		}
	}
	else if (pFrom->x == pTo->x)
	{
		if (pFrom->y > pTo->y)
		{
			uDir = Direction_T;
		}
		else if (pFrom->y == pTo->y)
		{

		}
		else
		{
			uDir = Direction_B;
		}
	}
	else
	{
		if (pFrom->y > pTo->y)
		{
			uDir = Direction_RT;
		}
		else if (pFrom->y == pTo->y)
		{
			uDir = Direction_R;
		}
		else
		{
			uDir = Direction_RB;
		}
	}

	return uDir;
};