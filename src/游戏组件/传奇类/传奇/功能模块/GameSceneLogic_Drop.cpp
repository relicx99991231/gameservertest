#include "../stdafx.h"

#if 0
void GameScene::OnDropGoods(GameRole* pRole, int64 n64ExDropRateRatio, uint uDropTableId, PDropTable pDropTableBase = NULL, bool bUseChilds = true)
{
	GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

	PDropTable pDropTable = pGlobalData->GetDropTable(uDropTableId);

	if (pDropTable == NULL) return;

	/*
	 * 遍历每一个掉落，如果掉落，那么针对每一个物品计算品质概率
	 */

	PDropTable pDropTableQuality = pDropTable;
	PDropTable pDropTableLevel = pDropTable;

	if (pDropTableBase != NULL)
	{
		if (pDropTableQuality->cbUseQuality == 0)
		{
			if (pDropTableBase->cbUseQuality) pDropTableQuality = pDropTableBase;
		}

		if (pDropTableLevel->cbUseLevelInc == 0)
		{
			if (pDropTableLevel->cbUseLevelInc) pDropTableLevel = pDropTableBase;
		}
	}

	for (uint i = 0; i < pDropTable->uCount; i++)
	{
		PDropItem pDropItem = &pDropTable->pItems[i];

		for (uint uDropTimes = 0; uDropTimes < pDropItem->uTimes; uDropTimes++)
		{
			uint uDropRate = pDropItem->uRate;

			if (pDropItem->cbOnlyThisDropRate == 0)
			{
				if (n64ExDropRateRatio > 0)
				{
					int64 n64DropRateTemp = uDropRate;
					n64DropRateTemp *= n64ExDropRateRatio;
					n64DropRateTemp /= PercentBase;

					uDropRate = (uint)n64DropRateTemp;
				}
			}

			if (HitRatio(uDropRate))
			{
				//爆物品
				uint uGdsId = 0;
				uint64 u64GdsCount = 0;
				pGlobalData->GetDropGoodsId(pDropItem, uGdsId, u64GdsCount);

				if (IsValidGoodsId(uGdsId))
				{
					pGlobalData->MakeDropGoods(NULL, uGdsId, u64GdsCount, pDropTableQuality, pDropTableLevel, this->m_uEndlessTowerLevel);
				}

			}
		}
	}

	if (bUseChilds)
	{
		for (uint i = 0; i < DropChildTableCountMax; i++)
		{
			if (pDropTable->uSubTableId[i] == 0) break;

			this->OnDropGoods(pRole, n64ExDropRateRatio, pDropTable->uSubTableId[i], pDropTable, false);
		}
	}
}
#endif