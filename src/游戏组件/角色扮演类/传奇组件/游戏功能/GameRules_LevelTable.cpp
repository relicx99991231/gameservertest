#include "../stdafx.h"




bool LoadLevelTable(GameGlobalData * pGlobalData, XMLElement* pXmlLevel, PLevelTable pTable)
{
	for (XMLElement* pXmlItem = pXmlLevel->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
#define LevelTable_LevelConfigItem_Level			"level"
#define LevelTable_LevelConfigItem_Exp				"exp"
#define LevelTable_LevelConfigItem_Rate				"rate"
#define LevelTable_LevelConfigItem_RateMax			"ratemax"
#define LevelTable_LevelConfigItem_FailedExpRatio	"lvfailedexpratio"
#define LevelTable_LevelConfigItem_Goods			"addrategoods"
#define LevelTable_LevelConfigItem_GoodsRatio		"addrategoodsratio"

		uint uLevel = pXmlItem->IntAttribute(LevelTable_LevelConfigItem_Level, 0);
		uint64 u64Exp = pXmlItem->Int64Attribute(LevelTable_LevelConfigItem_Exp, 0);
		uint uRate = pXmlItem->IntAttribute(LevelTable_LevelConfigItem_Rate, 0);
		uint uRateMax = pXmlItem->IntAttribute(LevelTable_LevelConfigItem_RateMax, 0);
		uint uFailedExpRatio = pXmlItem->IntAttribute(LevelTable_LevelConfigItem_FailedExpRatio, 0);
		uint uGoods = pXmlItem->IntAttribute(LevelTable_LevelConfigItem_Goods, 0);
		uint uGoodsRatio = pXmlItem->IntAttribute(LevelTable_LevelConfigItem_GoodsRatio, 0);

		if (uLevel <= 0 || uLevel > pTable->uSize)
		{
			ErrorLog(TEXT("等级表[%d]配置错误，等级[%d]无效"), pTable->uId, uLevel);
			return false;
		}

		if (pTable->pItems[uLevel - 1].uLevel != 0)
		{
			ErrorLog(TEXT("等级表[%d]配置错误，等级[%d]重复位置"), pTable->uId, uLevel);
			return false;
		}

		if (IsValidGoodsId(uGoods))
		{
			PGoodsDBInfo pGoods = pGlobalData->GetGoodsDBInfo(uGoods);

			if (pGoods == NULL)
			{
				ErrorLog(TEXT("单位等级[%d]配置错误，升级物品无效"), uLevel);
				return false;
			}
		}

		pTable->pItems[uLevel - 1].uLevel = uLevel;
		pTable->pItems[uLevel - 1].u64LevelUpExps = u64Exp;
		pTable->pItems[uLevel - 1].uLevelUpRate = uRate;
		pTable->pItems[uLevel - 1].uLevelUpRateMax = uRateMax;
		pTable->pItems[uLevel - 1].uLevelUpFailedExpRatio = uFailedExpRatio;
		pTable->pItems[uLevel - 1].uAddRateGoods = uGoods;
		pTable->pItems[uLevel - 1].uAddRateGoodsRate = uGoodsRatio;
	}

	return true;
}

bool LoadLevelTable(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Level_LevelTable);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlLevelConfig = pXmlRoot->FirstChildElement("LevelConfig"); pXmlLevelConfig != NULL; pXmlLevelConfig = pXmlLevelConfig->NextSiblingElement("LevelConfig"))
	{
#define UnitLevelTable_LevelConfig_Id						"id"
#define UnitLevelTable_LevelConfig_Name						"name"
#define UnitLevelTable_LevelConfig_CustomLevelUpGoods		"levelupgoods"
#define UnitLevelTable_LevelConfig_CustomLevelUpRate		"levelupgoodsrate"
#define UnitLevelTable_LevelConfig_Size						"size"

		wchar sTemp[1024] = { 0 };

		uint uId = pXmlLevelConfig->IntAttribute(UnitLevelTable_LevelConfig_Id, 0);

		if (uId <= 0 || uId > LevelTableSize)
		{
			ErrorLog(TEXT("等级表[%d]配置错误，无效索引"), uId);
			return false;
		}

		if (pGlobalData->m_LevelTable[uId - 1].uId != 0)
		{
			ErrorLog(TEXT("等级表[%d]配置错误，重复配置"), uId);
			return false;
		}

		PLevelTable pTable = &pGlobalData->m_LevelTable[uId - 1];

		pXmlLevelConfig->Attribute(UnitLevelTable_LevelConfig_Name, pTable->sName, NameLen);

		if (pTable->sName[0] == 0)
		{
			ErrorLog(TEXT("等级表[%d]配置错误，表名未配置"), uId);
			return false;
		}

		pTable->uCustomLevelUpGoods = pXmlLevelConfig->IntAttribute(UnitLevelTable_LevelConfig_CustomLevelUpGoods, 0);
		pTable->uCustomLevelUpRate = pXmlLevelConfig->IntAttribute(UnitLevelTable_LevelConfig_CustomLevelUpRate, 0);

		if (IsValidGoodsId(pTable->uCustomLevelUpGoods))
		{
			PGoodsDBInfo pGoods = pGlobalData->GetGoodsDBInfo(pTable->uCustomLevelUpGoods);

			if (pGoods == NULL)
			{
				ErrorLog(TEXT("单位等级表[%d]配置错误，升级物品无效"), uId);
				return false;
			}
		}

		pTable->uSize = pXmlLevelConfig->IntAttribute(UnitLevelTable_LevelConfig_Size, 0);

		if (pTable->uSize > 0)
		{
			pTable->pItems = GNew LevelExpSets[pTable->uSize];

			if (pTable->pItems == NULL)
			{
				ErrorLog(TEXT("等级表[%d]配置错误，内存分配失败"), uId);
				return false;
			}

			ZeroMemory(pTable->pItems, sizeof(LevelExpSets) * pTable->uSize);

			pTable->uId = uId;

			if (LoadLevelTable(pGlobalData, pXmlLevelConfig, pTable) == false)
			{
				return false;
			}
		}
	}

	return true;
}

void UnLoadLevelTable(GameGlobalData* pGlobalData)
{
	for (uint i = 0; i < LevelTableSize; i++)
	{
		PLevelTable pTable = &pGlobalData->m_LevelTable[i];

		SafeDeleteArray(pTable->pItems);
	}

	ZeroMemory(pGlobalData->m_LevelTable, sizeof(pGlobalData->m_LevelTable));
}

