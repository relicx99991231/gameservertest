#include "../stdafx.h"








bool LoadGoodsDropTable(GameGlobalData * pGlobalData, XMLElement* pXmlDropTable, PDropTable pTable)
{
	uint uCount = 0;

	for (XMLElement* pXmlItem = pXmlDropTable->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
#define DropTable_Item_ForceRate			"onlythisrate"
#define DropTable_Item_Rate					"rate"
#define DropTable_Item_CountMin				"countmin"
#define DropTable_Item_CountMax				"countmax"
#define DropTable_Item_Times				"times"
#define DropTable_Item_Goods				"goods"

		PDropItem pItem = &pTable->pItems[uCount];

		pItem->cbOnlyThisDropRate = pXmlItem->IntAttribute(DropTable_Item_ForceRate, 0);
		pItem->uRate = pXmlItem->IntAttribute(DropTable_Item_Rate, 0);
		pItem->uCountMin = pXmlItem->IntAttribute(DropTable_Item_CountMin, 0);
		pItem->uCountMax = pXmlItem->IntAttribute(DropTable_Item_CountMax, 0);
		pItem->uTimes = pXmlItem->IntAttribute(DropTable_Item_Times, 0);

		wchar sTemp[2048] = { 0 };

		if (pXmlDropTable->Attribute(DropTable_Item_Goods, sTemp, 2048))
		{
			NString::SplitString s;
			s.Load(sTemp, TEXT('|'));

			for (uint i = 0; i < DropItemGoodsCountMax; i++)
			{
				uint uWeight = (uint)s.GetNumber(0);
				uint uGdsId = (uint)s.GetNumber(0);
				uint64 u64GdsCount = (uint64)s.GetNumber(0);

				pItem->uGdsListWeight[i] = uWeight;
				pItem->uGdsList[i] = uGdsId;
				pItem->u64GdsCount[i] = u64GdsCount;

				if (i > 0)
				{
					pItem->uGdsListWeight[i] += pItem->uGdsListWeight[i - 1];
				}
			}

			s.UnLoad();
		}

		pItem->cbValid = 1;

		uCount++;

		if (uCount >= pTable->uCount) break;
	}

	return true;
}

bool LoadDropTable(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Drop_DropTable);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlDropTable = pXmlRoot->FirstChildElement("DropConfig"); pXmlDropTable != NULL; pXmlDropTable = pXmlDropTable->NextSiblingElement("DropConfig"))
	{
#define DropTable_DropConfig_Id				"id"
#define DropTable_DropConfig_Name			"name"
#define DropTable_DropConfig_UseQuality		"usequality"
#define DropTable_DropConfig_Quality		"quality"
#define DropTable_DropConfig_UseLevelInc	"uselevelinc"
#define DropTable_DropConfig_LevelInc		"levelinc"
#define DropTable_DropConfig_ItemsCount		"itemscount"
#define DropTable_DropConfig_SubTable		"subtable"

		uint uDropId = pXmlDropTable->IntAttribute(DropTable_DropConfig_Id, 0);

		if (uDropId <= 0 || uDropId > DropTableSize)
		{
			ErrorLog(TEXT("爆率表[%d]配置错误，无效Id"), uDropId);
			return false;
		}

		PDropTable pTable = &pGlobalData->m_DropTable[uDropId - 1];

		if (pTable->uId != 0)
		{
			ErrorLog(TEXT("爆率表[%d]配置错误，重复配置"), uDropId);
			return false;
		}

		pXmlDropTable->Attribute(DropTable_DropConfig_Name, pTable->sName, DropNameLen);

		if (pTable->sName[0] == 0)
		{
			ErrorLog(TEXT("爆率表[%d]配置错误，无效表名"), uDropId);
			return false;
		}

		wchar sTemp[1024] = { 0 };

		pTable->cbUseQuality = pXmlDropTable->IntAttribute(DropTable_DropConfig_UseQuality, 0);

		if (pXmlDropTable->Attribute(DropTable_DropConfig_Quality, sTemp, 1024))
		{
			NString::SplitString s;
			s.Load(sTemp, TEXT('|'));

			for (uint i = 0; i < QualityType_Max; i++)
			{
				uint uWeight = (uint)s.GetNumber(0);

				pTable->uQualityWeight[i] = uWeight;

				if (i > 0)
				{
					pTable->uQualityWeight[i] += pTable->uQualityWeight[i - 1];
				}
			}

			s.UnLoad();
		}

		ZeroMemory(sTemp, sizeof(sTemp));

		pTable->cbUseLevelInc = pXmlDropTable->IntAttribute(DropTable_DropConfig_UseLevelInc, 0);

		if (pXmlDropTable->Attribute(DropTable_DropConfig_LevelInc, sTemp, 1024))
		{
			NString::SplitString s;
			s.Load(sTemp, TEXT('|'));

			for (uint i = 0; i < LevelIncSize; i++)
			{
				uint uWeight = (uint)s.GetNumber(0);
				uint uLevel = (uint)s.GetNumber(0);

				pTable->uLevelIncWeight[i] = uWeight;
				pTable->uLevelInc[i] = uLevel;

				if (i > 0)
				{
					pTable->uLevelIncWeight[i] += pTable->uLevelIncWeight[i - 1];
				}
			}

			s.UnLoad();
		}

		pTable->uId = uDropId;

		pTable->uCount = pXmlDropTable->IntAttribute(DropTable_DropConfig_ItemsCount, 0);

		if (pTable->uCount > 0)
		{
			pTable->pItems = GNew DropItem[pTable->uCount];

			if (LoadGoodsDropTable(pGlobalData, pXmlDropTable, pTable) == false)
			{
				return false;
			}
		}

		ZeroMemory(sTemp, sizeof(sTemp));

		if (pXmlDropTable->Attribute(DropTable_DropConfig_SubTable, sTemp, 1024))
		{
			NString::SplitString s;
			s.Load(sTemp, TEXT('|'));

			for (uint i = 0; i < DropChildTableCountMax; i++)
			{
				uint uSubTableId = (uint)s.GetNumber(0);

				if (uSubTableId == 0 || uSubTableId > DropTableSize) break;

				pTable->uSubTableId[i] = uSubTableId;
			}

			s.UnLoad();
		}
	}


	bool bCheckSuccess = true;

	//校验所有爆率表
	for (uint i = 0; i < DropTableSize; i++)
	{
		PDropTable pTable = &pGlobalData->m_DropTable[i];

		if (pTable->uId == 0) continue;

		//校验物品
		for (uint j = 0; j < pTable->uCount; j++)
		{
			PDropItem pItem = &pTable->pItems[j];

			if (pItem->cbValid == 0) continue;

			for (uint k = 0; k < DropItemGoodsCountMax; k++)
			{
				if (IsValidGoodsId(pItem->uGdsList[k]) == false) continue;

				PGoodsDBInfo pGoods = pGlobalData->GetGoodsDBInfo(pItem->uGdsList[k]);

				if (pGoods == NULL)
				{
					ErrorLog(TEXT("爆率表[%d][%d][%d]配置错误，无效物品"), i, j, k);
					bCheckSuccess = false;
				}

				if (pItem->u64GdsCount[k] == 0 ||
					(pGoods->u64CountMax == 1 && pItem->u64GdsCount[k] > 1))
				{
					ErrorLog(TEXT("爆率表[%d][%d][%d]配置错误，无效数量"), i, j, k);
					bCheckSuccess = false;
				}
			}
		}
	}

	if (bCheckSuccess == false) return false;

	return true;
}

void UnLoadDropTable(GameGlobalData* pGlobalData)
{
	for (uint i = 0; i < DropTableSize; i++)
	{
		SafeDeleteArray(pGlobalData->m_DropTable[i].pItems);
	}

	ZeroMemory(pGlobalData->m_DropTable, sizeof(pGlobalData->m_DropTable));
}

