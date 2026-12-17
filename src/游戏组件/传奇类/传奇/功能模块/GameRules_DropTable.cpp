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

		DropItem item = { 0 };

		item.cbOnlyThisDropRate = pXmlItem->IntAttribute(DropTable_Item_ForceRate, 0);
		item.uRate = pXmlItem->IntAttribute(DropTable_Item_Rate, 0);
		item.uCountMin = pXmlItem->IntAttribute(DropTable_Item_CountMin, 0);
		item.uCountMax = pXmlItem->IntAttribute(DropTable_Item_CountMax, 0);
		item.uTimes = pXmlItem->IntAttribute(DropTable_Item_Times, 0);

		wchar sTemp[2048] = { 0 };

		if (pXmlDropTable->Attribute(DropTable_Item_Goods, sTemp, 2048))
		{
			NString::SplitString s;
			s.Load(sTemp, TEXT('|'));

			for (uint i = 0; i < DropItemGoodsCountMax; i++)
			{
				uint uWeight = (uint)s.GetNumber(0);
				uint uGdsId = (uint)s.GetNumber(0);

				item.uGdsListWeight[i] = uWeight;
				item.uGdsList[i] = uGdsId;

				if (i > 0)
				{
					item.uGdsListWeight[i] += item.uGdsListWeight[i - 1];
				}
			}

			s.UnLoad();
		}

		pTable->pItems[uCount] = item;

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
#define DropTable_DropConfig_SubTable		"subtable"

		wchar sTemp[1024] = { 0 };
		DropTable tb = { 0 };

		tb.uId = pXmlDropTable->IntAttribute(DropTable_DropConfig_Id, 0);
		pXmlDropTable->Attribute(DropTable_DropConfig_Name, tb.sName, DropNameLen);

		tb.uCount = xmlHelper.GetChildElementCount(pXmlDropTable, "Item");

		if (tb.uCount > 0)
		{
			tb.pItems = GNew DropItem[tb.uCount];

			if (LoadGoodsDropTable(pGlobalData, pXmlDropTable, &tb) == false)
			{
				SafeDeleteArray(tb.pItems);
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

				tb.uSubTableId[i] = uSubTableId;
			}

			s.UnLoad();
		}

		if (tb.uId <= 0 || tb.uId > DropTableSize)
		{
			ErrorLog(TEXT("爆率表[%d]配置错误，无效Id"), tb.uId);
			return false;
		}

		if (tb.sName[0] == 0)
		{
			ErrorLog(TEXT("爆率表[%d]配置错误，无效表名"), tb.uId);
			return false;
		}

		PDropTable pTable = &pGlobalData->m_DropTable[tb.uId - 1];

		if (pTable->uId != 0)
		{
			ErrorLog(TEXT("爆率表[%d]配置错误，重复配置"), tb.uId);
			return false;
		}

		*pTable = tb;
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

			for (uint k = 0; k < DropItemGoodsCountMax; k++)
			{
				if (IsValidGoodsId(pItem->uGdsList[k]) == false) continue;

				PGoodsDBInfo pGoods = pGlobalData->GetGoodsDBInfo(pItem->uGdsList[k]);

				if (pGoods == NULL)
				{
					ErrorLog(TEXT("爆率表[%d][%d][%d]配置错误，无效物品"), i, j, k);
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

