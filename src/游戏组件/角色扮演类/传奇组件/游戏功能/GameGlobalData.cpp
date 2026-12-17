#include "../stdafx.h"

GameGlobalData* g_pGameGlobalData = NULL;

GameGlobalData::GameGlobalData()
{
	//词缀相关
	ZeroMemory(this->m_AffixRule, sizeof(this->m_AffixRule));
	ZeroMemory(this->m_AffixTable, sizeof(this->m_AffixTable));

	//物品相关
	ZeroMemory(this->m_GoodsConfigure, sizeof(this->m_GoodsConfigure));
	ZeroMemory(&this->m_GoodsGenRule, sizeof(this->m_GoodsGenRule));
	ZeroMemory(this->m_GoodsDB, sizeof(this->m_GoodsDB));

	ZeroMemory(this->m_SceneConfig, sizeof(this->m_SceneConfig));
	ZeroMemory(this->m_SceneBlockInfoNormal, sizeof(this->m_SceneBlockInfoNormal));
	ZeroMemory(this->m_SceneBlockInfoEndless, sizeof(this->m_SceneBlockInfoEndless));
	
	//装备栏表
	ZeroMemory(this->m_EquipTable, sizeof(this->m_EquipTable));

	//等级表
	ZeroMemory(this->m_LevelTable, sizeof(this->m_LevelTable));

	//爆率表
	ZeroMemory(this->m_DropTable, sizeof(this->m_DropTable));

	//怪物相关
	ZeroMemory(&this->m_MonsterDB, sizeof(this->m_MonsterDB));
	ZeroMemory(this->m_MonEventTable, sizeof(this->m_MonEventTable));
	ZeroMemory(this->m_SceneMonGenRule, sizeof(this->m_SceneMonGenRule));

	//NPC相关
	ZeroMemory(this->m_SceneNPCGenRule, sizeof(this->m_SceneNPCGenRule));

	//角色相关
	ZeroMemory(&this->m_RoleGenRule, sizeof(this->m_RoleGenRule));

	//全局常量配置
	ZeroMemory(&this->m_GlobalConstants, sizeof(this->m_GlobalConstants));

	g_pGameGlobalData = this;
}

GameGlobalData::~GameGlobalData()
{
	this->UnInitialize();

	g_pGameGlobalData = NULL;
}

GameGlobalData* GameGlobalData::GetInstance()
{
	return g_pGameGlobalData;
}



bool GameGlobalData::Initialize()
{
	bool bRet =
		//词缀
		LoadAffixRule(this) &&
		LoadAffixTable(this) &&

		//物品
		LoadGoodsConfigure(this) &&
		LoadGoodsDB(this) &&
		LoadGoodsGenRule(this) &&

		LoadGameSceneConfigs(this) &&

		//装备栏
		LoadEquipTable(this) &&

		//等级表
		LoadLevelTable(this) &&

		//爆率表
		LoadDropTable(this) &&

		//怪物相关
		LoadMonsterDB(this) &&
		LoadMonEventTable(this) &&
		LoadSceneMonGenRule(this) &&

		//NPC相关
		LoadSceneNPCGenRule(this) &&

		//角色相关
		LoadRoleGenRule(this) &&

		//全局常量配置
		LoadGlobalConstants(this);


	if (bRet == false)
	{
		this->UnInitialize();
	}

	return bRet;
}

void GameGlobalData::UnInitialize()
{
	//词缀
	UnLoadAffixRule(this);
	UnLoadAffixTable(this);

	//物品
	UnLoadGoodsConfigure(this);
	UnLoadGoodsDB(this);
	UnLoadGoodsGenRule(this);

	//地图
	UnLoadGameSceneBlocks(this);
	UnLoadGameSceneConfigs(this);

	//装备栏
	UnLoadEquipTable(this);

	//等级表
	UnLoadLevelTable(this);

	//爆率表
	UnLoadDropTable(this);

	//怪物相关
	UnLoadMonsterDB(this);
	UnLoadMonEventTable(this);
	UnLoadSceneMonGenRule(this);

	//NPC相关
	UnLoadSceneNPCGenRule(this);

	//角色相关
	UnLoadRoleGenRule(this);

	//全局常量配置
	UnLoadGlobalConstants(this);
}

PAffixRule GameGlobalData::GetAffixRule(uint uId)
{
	return &this->m_AffixRule[uId];
}

PAffixTable GameGlobalData::GetAffixTable(uint uTableId)
{
	if (uTableId <= 0 || uTableId > AffixTableSize)
	{
		ErrorLog(TEXT("获取词缀表[%d]配置失败，索引无效"), uTableId);
		return NULL;
	}

	PAffixTable pTable = &this->m_AffixTable[uTableId - 1];

	if (pTable->uId == 0)
	{
		InfoLog(TEXT("警告：获取词缀表[%d]配置失败，尚未配置。"), uTableId);
		return NULL;
	}

	return pTable;
}

PAffixItem GameGlobalData::GetAffix(uint uTableId, uint uIndex)
{
	PAffixTable pTable = this->GetAffixTable(uTableId);

	if (pTable == NULL) return NULL;

	if (uIndex <= 0 || uIndex > pTable->uSize)
	{
		InfoLog(TEXT("警告：获取词缀表[%d]配置失败，索引[%d]超出配置范围。"), uTableId, uIndex);
		return NULL;
	}

	return &(pTable->pItems[uIndex - 1]);
}

bool GameGlobalData::GetAffix(uint uTableId, uint uIndex, int64 n64Affixs[Affix_Max])
{
	PAffixItem pAffix = this->GetAffix(uTableId, uIndex);

	if (pAffix == NULL) return false;

	for (uint i = 0; i < AffixItemCount; i++)
	{
		uint uTypeBase = pAffix->uTypes[i];

		if (uTypeBase != 0)
		{
			n64Affixs[uTypeBase] += pAffix->affixs[i];
		}
	}

	return true;
}

PGoodsConfigure GameGlobalData::GetGoodsConfigure(uint uKind)
{
	if (IsValidGoodsKind(uKind) == false)
	{
		return NULL;
	}

	if (this->m_GoodsConfigure[uKind - 1].uKind == 0)
	{
		return NULL;
	}

	return &this->m_GoodsConfigure[uKind - 1];
}

PGoodsGenAffix GameGlobalData::GetGoodsGenAffixNormal(uint uKindId)
{
	if (this->m_GoodsGenRule.cfgAffixNormal[uKindId].cbOk != 1) return NULL;

	return &this->m_GoodsGenRule.cfgAffixNormal[uKindId];
}

PGoodsGenAffix GameGlobalData::GetGoodsGenAffixEndlessTower(uint uKindId)
{
	if (this->m_GoodsGenRule.cfgAffixEndlessTower[uKindId].cbOk != 1) return NULL;

	return &this->m_GoodsGenRule.cfgAffixEndlessTower[uKindId];
}

PGoodsDBInfo GameGlobalData::GetGoodsDBInfo(uint uId)
{
	if (IsValidGoodsId(uId) == false)
	{
		return NULL;
	}

	PGoodsDBInfo pInfo = &this->m_GoodsDB[uId - 1];

	if (IsValidGoodsId(pInfo->uId) == false)
	{
		return NULL;
	}

	return pInfo;
}

void GameGlobalData::MakeGoods(PGoodsItemInfo pGdsInfo, uint uGoodsId, uint64 u64Count, uint uLevel, uint uQuality)
{
	pGdsInfo->uId = uGoodsId;
	pGdsInfo->uLevel = uLevel;
	pGdsInfo->uQuality = uQuality;
	pGdsInfo->u64Count = u64Count;
}

auto pfnIsBaseAffix = [](ushort usAffixType) {
	if (usAffixType == Affix_HP ||
		usAffixType == Affix_MP ||
		usAffixType == Affix_DC ||
		usAffixType == Affix_MC ||
		usAffixType == Affix_AC ||
		usAffixType == Affix_MAC) return true;

	return false;
};

void GameGlobalData::MakeDropGoods(PGoodsItemInfo pGdsInfo, uint uGoodsId, uint64 u64Count, PDropTable pDropTableQuality, PDropTable pDropTableLevel, uint uLevelBase)
{
	PGoodsDBInfo pGdsDB = this->GetGoodsDBInfo(uGoodsId);

	if (u64Count == 0)
	{
		ErrorLog(TEXT("创建物品[%d]异常，数量[%llu]无效"), uGoodsId, u64Count);
		return;
	}

	uint uQuality = 0;
	uint uLevel = uLevelBase;

	if (u64Count > 1)
	{
		if (pGdsDB->u64CountMax != 1)
		{
			ErrorLog(TEXT("创建物品[%d]异常，非叠加物品，创建时使用了错误数量[%llu]"), uGoodsId, u64Count);
			return;
		}
	}
	else
	{
		//生成品质
		if (pDropTableQuality != NULL && pDropTableQuality->cbUseQuality != 0)
		{
			if (pDropTableQuality->uQualityWeight[QualityType_Max - 1] > 0)
			{
				uint uRand = RandS() % pDropTableQuality->uQualityWeight[QualityType_Max - 1];

				for (uint i = 0; i < QualityType_Max; i++)
				{
					if (uRand < pDropTableQuality->uQualityWeight[i])
					{
						uQuality = i;
						break;
					}
				}
			}
		}

		//生成等级
		if (pDropTableLevel != NULL && pDropTableLevel->cbUseLevelInc != 0)
		{
			if (pDropTableLevel->uLevelIncWeight[LevelIncSize - 1] > 0)
			{
				uint uRand = RandS() % pDropTableLevel->uLevelIncWeight[LevelIncSize - 1];

				for (uint i = 0; i < LevelIncSize; i++)
				{
					if (uRand < pDropTableLevel->uLevelIncWeight[i])
					{
						uLevel += i;
					}
				}
			}
		}

		PGoodsConfigure pGdsCfg = this->GetGoodsConfigure(pGdsDB->uKind);
		PGoodsGenAffix pGenAffix = this->GetGoodsGenAffixEndlessTower(pGdsDB->uKind);

		if (pGdsCfg != NULL && pGenAffix != NULL)
		{
			int64 n64Affixs[Affix_Max] = { 0 };

			this->GetAffixAutoIncrease(pGenAffix->uBaseAffixBindId[uQuality], uLevel, n64Affixs);

			uint uAffixRatioMin = pGenAffix->uBaseAffixRatioMin[uQuality];
			uint uAffixRatioMax = pGenAffix->uBaseAffixRatioMax[uQuality];

			uint uIndex = 0;

			for (uint i = 0; i <= Affix_Max; i++)
			{
				if (n64Affixs[i] > 0)
				{
					if (pfnIsBaseAffix(i))
					{
						pGdsInfo->usBaseAffixTypes[uIndex] = i;
						pGdsInfo->n64BaseAffixValues[uIndex] = n64Affixs[i];

						uint uRand = RandS() % (uAffixRatioMax - uAffixRatioMin) + uAffixRatioMin;

						pGdsInfo->n64BaseAffixValues[uIndex] = pGdsInfo->n64BaseAffixValues[uIndex] * uRand / PercentBase;

						uIndex++;
					}
					else
					{
						pGdsInfo->usBaseAffixTypes[uIndex] = i;
						pGdsInfo->n64BaseAffixValues[uIndex] = n64Affixs[i];

						uIndex++;
					}
				}
			}

			uIndex = 0;

			if (pGdsCfg->uAffixCount > 0)
			{
				uint uExAffixCount = pGenAffix->uExAffixCount[uQuality];

				for (uint i = 0; i < uExAffixCount; i++)
				{
					uint uRand = RandS() % pGdsCfg->uAffixCount;
					ushort usAffixType = pGdsCfg->uAffixList[uRand];

					PAffixRule pRule = this->GetAffixRule(pGdsCfg->uAffixList[uRand]);

					if (pfnIsBaseAffix(usAffixType))
					{
						uint uRangeMax = (uint)n64Affixs[usAffixType];

						uint uValue = RandS() % uRangeMax;

						pGdsInfo->n64ExAffixValues[uIndex] = uValue;
					}
					else
					{
						//非基础词缀不支持单条无限制
						if (pRule->n64SingleMax > 0)
						{
							uint uRange = (uint)(pRule->n64SingleMax - pRule->n64SingleMin);

							uint uValue = RandS() % uRange;

							pGdsInfo->n64ExAffixValues[uIndex] = pRule->n64SingleMin + uValue;
						}
					}

					if (pGdsInfo->n64ExAffixValues[uIndex] <= 0)
					{
						pGdsInfo->n64ExAffixValues[uIndex] = 0;
					}
					else
					{
						pGdsInfo->usExAffixTypes[uIndex] = usAffixType;
						uIndex++;
					}
				}
			}

			
		}
	}

	this->MakeGoods(pGdsInfo, uGoodsId, u64Count, uLevel, uQuality);
}

PSceneConfig GameGlobalData::GetSceneConfig(uint uSceneId)
{
	if (IsValidMapId(uSceneId) == false)
	{
		ErrorLog(TEXT("获取地图[%d]配置信息失败，不应该出现此错误"), uSceneId);
		return NULL;
	}

	if (IsValidMapId(this->m_SceneConfig[uSceneId - 1].uSceneId) == false)
	{
		return NULL;
	}

	return &this->m_SceneConfig[uSceneId - 1];
}

PSceneBlockInfo GameGlobalData::GetSceneBlockInfo(uint uResId)
{
	PSceneBlockInfo pBlock = NULL;

	if (uResId <= 0 || uResId > GameSceneBlockSize)
	{
		ErrorLog(TEXT("地图信息[%d] 加载失败，无效资源Id"), uResId);
		return NULL;
	}

	uint uBlockId = uResId - 1;

	pBlock = &this->m_SceneBlockInfo[uBlockId];

	if (pBlock->cbLoad == 0)
	{
		if (LoadSceneBlockInfo(pBlock, uResId) == false)
		{
			return NULL;
		}
	}

	return pBlock;
}

PEquipTable GameGlobalData::GetEquipTable(uint uTableId)
{
	if (uTableId <= 0 || uTableId > EquipTableSize)
	{
		return NULL;
	}

	if (this->m_EquipTable[uTableId - 1].uId == 0)
	{
		return NULL;
	}

	return &this->m_EquipTable[uTableId - 1];
}

PLevelTable GameGlobalData::GetLevelTable(uint uTableId)
{
	if (uTableId <= 0 || uTableId > LevelTableSize)
	{
		return NULL;
	}

	if (this->m_LevelTable[uTableId - 1].uId == 0)
	{
		return NULL;
	}

	return &this->m_LevelTable[uTableId - 1];
}

PDropTable GameGlobalData::GetDropTable(uint uTableId)
{
	if (uTableId <= 0 || uTableId > DropTableSize)
	{
		return NULL;
	}

	if (this->m_DropTable[uTableId - 1].uId == 0)
	{
		return NULL;
	}

	return &this->m_DropTable[uTableId - 1];
}

void GameGlobalData::GetDropGoodsId(PDropItem pDropItem, uint &uGdsId, uint64 &u64GdsCount)
{
	uGdsId = 0;
	u64GdsCount = 0;

	if (pDropItem->uGdsListWeight[DropItemGoodsCountMax - 1] > 0)
	{
		uint uRandWeight = RandS() % pDropItem->uGdsListWeight[DropItemGoodsCountMax - 1];

		for (uint i = 0; i < DropItemGoodsCountMax; i++)
		{
			if (uRandWeight < pDropItem->uGdsListWeight[i])
			{
				uGdsId = pDropItem->uGdsList[i];
				u64GdsCount = pDropItem->u64GdsCount[i];
				return;
			}
		}
	}
}

PMonDBInfo GameGlobalData::GetMonsterDBInfo(uint uId)
{
	if (uId <= 0 || uId > MonDBSize)
	{
		return NULL;
	}

	if (this->m_MonsterDB.dbs[uId - 1].uId == 0)
	{
		return NULL;
	}

	return &this->m_MonsterDB.dbs[uId - 1];
}

PMonEventTable GameGlobalData::GetMonEventTable(uint uId)
{
	if (uId <= 0 || uId > MonEventTableSize)
	{
		return NULL;
	}

	if (this->m_MonEventTable[uId - 1].uId == 0)
	{
		return NULL;
	}

	return &this->m_MonEventTable[uId - 1];
}

PSceneMonGenRule GameGlobalData::GetSceneMonGenRule(uint uId)
{
	if (uId <= 0 || uId > GameSceneIdMax)
	{
		return NULL;
	}

	if (this->m_SceneMonGenRule[uId - 1].uSceneId == 0)
	{
		return NULL;
	}

	return &this->m_SceneMonGenRule[uId - 1];
}

PSceneNPCGenRule GameGlobalData::GetSceneNPCGenRule(uint uId)
{
	if (uId <= 0 || uId > GameSceneIdMax)
	{
		return NULL;
	}

	if (this->m_SceneNPCGenRule[uId - 1].uSceneId == 0)
	{
		return NULL;
	}

	return &this->m_SceneNPCGenRule[uId - 1];
}
