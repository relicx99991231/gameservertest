#include "../stdafx.h"


bool LoadGoodsConfigure(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Goods_GoodsConfigure);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlAffix = pXmlRoot->FirstChildElement("Item"); pXmlAffix != NULL; pXmlAffix = pXmlAffix->NextSiblingElement("Item"))
	{
#define GoodsConfigure_Goods_Kind				"kind"
#define GoodsConfigure_Goods_Name				"name"
#define GoodsConfigure_Goods_Affixs				"affixs"

		uint uKind = pXmlAffix->IntAttribute(GoodsConfigure_Goods_Kind, 0);

		if (IsValidGoodsKind(uKind) == false)
		{
			ErrorLog(TEXT("物品类型[%d]配置错误，无效类型"), uKind);
			return false;
		}

		PGoodsConfigure pGoods = &pGlobalData->m_GoodsConfigure[uKind - 1];

		if (pGoods->uKind != 0)
		{
			ErrorLog(TEXT("物品类型[%d]配置错误，重复配置"), uKind);
			return false;
		}

		pXmlAffix->Attribute(GoodsConfigure_Goods_Name, pGoods->sName, GoodsNameLen);

		if (pGoods->sName[0] == 0)
		{
			ErrorLog(TEXT("物品类型[%d]配置错误，物品名未配置"), uKind);
			return false;
		}

		wchar sTemp[1024] = { 0 };

		if (pXmlAffix->Attribute(GoodsConfigure_Goods_Affixs, sTemp, 1024))
		{
			NString::SplitString s;
			s.Load(sTemp, TEXT('|'));

			for (uint i = 0; i < GoodsSupportAffixSize; i++)
			{
				uint uType = (uint)s.GetNumber(0);

				if (uType == Affix_None || uType >= Affix_Max) break;

				pGoods->uAffixList[pGoods->uAffixCount] = uType;
				pGoods->uAffixCount++;
			}

			s.UnLoad();
		}

		pGoods->uKind = uKind;
	}

	return true;
}

void UnLoadGoodsConfigure(GameGlobalData* pGlobalData)
{
	ZeroMemory(pGlobalData->m_GoodsConfigure, sizeof(pGlobalData->m_GoodsConfigure));
}


bool LoadGoodsDB(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Goods_GoodsDB);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlItem = pXmlRoot->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
#define GoodsDB_Item_Id							"id"
#define GoodsDB_Item_Name						"name"
#define GoodsDB_Item_Looks						"looks"
#define GoodsDB_Item_Icon						"icon"
#define GoodsDB_Item_Desc						"desc"
#define GoodsDB_Item_Kind						"kind"
#define GoodsDB_Item_Exps						"exps"
#define GoodsDB_Item_Cmd						"cmd"
#define GoodsDB_Item_AffixId					"affixid"
#define GoodsDB_Item_CountMax					"countmax"

		GoodsDBInfo dbInfo = { 0 };

		dbInfo.uId = pXmlItem->IntAttribute(GoodsDB_Item_Id, 0);
		pXmlItem->Attribute(GoodsDB_Item_Name, dbInfo.sName, GoodsNameLen);
		dbInfo.uLooksId = pXmlItem->IntAttribute(GoodsDB_Item_Looks, 0);
		dbInfo.uIconId = pXmlItem->IntAttribute(GoodsDB_Item_Icon, 0);
		dbInfo.uDescId = pXmlItem->IntAttribute(GoodsDB_Item_Desc, 0);
		dbInfo.uKind = pXmlItem->IntAttribute(GoodsDB_Item_Kind, 0);
		dbInfo.u64Exps = pXmlItem->IntAttribute(GoodsDB_Item_Exps, 0);
		dbInfo.uCmdId = pXmlItem->IntAttribute(GoodsDB_Item_Cmd, 0);
		dbInfo.uBaseAffixId = pXmlItem->IntAttribute(GoodsDB_Item_AffixId, 0);
		dbInfo.u64CountMax = pXmlItem->Int64Attribute(GoodsDB_Item_CountMax, 0);

		if (IsValidGoodsId(dbInfo.uId) == false)
		{
			ErrorLog(TEXT("物品[%d]数据加载错误，无效物品Id"), dbInfo.uId);
			return false;
		}

		if (dbInfo.sName[0] == 0)
		{
			ErrorLog(TEXT("物品[%d]数据加载错误，无效物品名"), dbInfo.uId);
			return false;
		}

		if (dbInfo.uCmdId != 0)
		{
			ErrorLog(TEXT("物品[%d]数据加载错误，暂不支持脚本"), dbInfo.uId);
			return false;
		}

		if (dbInfo.u64CountMax != 1)
		{
			PGoodsConfigure pConfigure = pGlobalData->GetGoodsConfigure(dbInfo.uKind);

			if (pConfigure == NULL)
			{
				ErrorLog(TEXT("物品[%d]数据加载错误，物品类型[%d]数据未配置"), dbInfo.uId, dbInfo.uKind);
				return false;
			}

			if (pConfigure->uAffixCount > 0)
			{
				ErrorLog(TEXT("物品[%d]数据加载错误，附带词缀的物品不支持叠加"), dbInfo.uId);
				return false;
			}
		}

		pGlobalData->m_GoodsDB[dbInfo.uId - 1] = dbInfo;
	}

	return true;
}

void UnLoadGoodsDB(GameGlobalData* pGlobalData)
{
	ZeroMemory(pGlobalData->m_GoodsDB, sizeof(pGlobalData->m_GoodsDB));
}



bool LoadGoodsGenRuleQualityItem(PGoodsGenQualityItem pItem, XMLElement* pXmlQuality, uint uQuality)
{
	char sKey[32] = { 0 };

	sprintf_s(sKey, "Quality%d", uQuality);
	XMLElement* pXmlItem = pXmlQuality->FirstChildElement(sKey);

	if (pXmlItem == NULL)
	{
		ErrorLog(TEXT("物品创建配置错误，未找到品质[%d]配置"), uQuality);
		return false;
	}

#define GoodsGenRule_Quality_Item_AffixRatioMin			"affixratiomin"
#define GoodsGenRule_Quality_Item_AffixRatioMax			"affixratiomax"
#define GoodsGenRule_Quality_Item_Weight				"weight"
#define GoodsGenRule_Quality_Item_AffixCount			"affixcount"

	pItem->uAffixRatioMin = pXmlItem->IntAttribute(GoodsGenRule_Quality_Item_AffixRatioMin, 0);
	pItem->uAffixRatioMax = pXmlItem->IntAttribute(GoodsGenRule_Quality_Item_AffixRatioMax, 0);
	pItem->uWeight = pXmlItem->IntAttribute(GoodsGenRule_Quality_Item_Weight, 0);
	pItem->uAffixCount = pXmlItem->IntAttribute(GoodsGenRule_Quality_Item_AffixCount, 0);

	if (pItem->uAffixRatioMin > pItem->uAffixRatioMax ||
		pItem->uAffixRatioMax == 0 ||
		pItem->uAffixCount > GoodsAffixMax)
	{
		ErrorLog(TEXT("物品创建配置错误，品质[%d]配置无效"), uQuality);
		return false;
	}

	return true;
}

bool LoadGoodsGenRuleQuality(PGoodsGenEquipConfig pQuality, XMLElement* pXmlRoot)
{
	XMLElement* pXmlQualityConfig = pXmlRoot->FirstChildElement("EquipQualityConfig");

	if (pXmlQualityConfig == NULL)
	{
		ErrorLog(TEXT("物品创建配置错误，未找到品质配置"));
		return false;
	}

	for (uint i = 0; i < GoodsQuality_Max; i++)
	{
		if (LoadGoodsGenRuleQualityItem(&pQuality->items[i], pXmlQualityConfig, i) == false)
		{
			return false;
		}

		if (i > 0)
		{
			pQuality->items[i].uWeight += pQuality->items[i - 1].uWeight;
		}
	}

	return true;
}

bool LoadGoodsGenRule(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Goods_GoodsGenRule);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	if (LoadGoodsGenRuleQuality(&pGlobalData->m_GoodsGenRule.quality, pXmlRoot) == false)
	{
		return false;
	}

	return true;
}

void UnLoadGoodsGenRule(GameGlobalData* pGlobalData)
{
	ZeroMemory(&pGlobalData->m_GoodsGenRule, sizeof(pGlobalData->m_GoodsGenRule));
}

