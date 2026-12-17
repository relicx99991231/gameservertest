#include "../stdafx.h"




bool LoadEquipTable(GameGlobalData * pGlobalData, XMLElement* pXmlEquip, PEquipTable pTable)
{
	for (XMLElement* pXmlItem = pXmlEquip->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
#define EquipTable_EquipConfigItem_Pos			"pos"
#define EquipTable_EquipConfigItem_Name			"name"
#define EquipTable_EquipConfigItem_Kinds		"kinds"

		wchar sTemp[1024] = { 0 };

		uint uPos = pXmlItem->IntAttribute(EquipTable_EquipConfigItem_Pos, 0);

		if (uPos <= 0 || uPos > pTable->uSize)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，装备位置[%d]配置错误"), pTable->uId, uPos);
			return false;
		}

		if (pTable->pItems[uPos - 1].uPos != 0)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，装备位置[%d]重复配置"), pTable->uId, uPos);
			return false;
		}

		pXmlItem->Attribute(EquipTable_EquipConfigItem_Name, pTable->pItems[uPos - 1].sName, GoodsNameLen);

		pTable->pItems[uPos - 1].uSupportKind = pXmlItem->IntAttribute(EquipTable_EquipConfigItem_Kinds, 0);

		if (pTable->pItems[uPos - 1].sName[0] == 0)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，装备位置[%d]名未配置"), pTable->uId, uPos);
			return false;
		}

		if (IsValidGoodsKind(pTable->pItems[uPos - 1].uSupportKind) == false)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，装备位置[%d]支持物品类型[%d]无效"), pTable->uId, uPos, pTable->pItems[uPos - 1].uSupportKind);
			return false;
		}

		PGoodsConfigure pGoodsConfigure = pGlobalData->GetGoodsConfigure(pTable->pItems[uPos - 1].uSupportKind);

		if (pGoodsConfigure == NULL)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，装备位置[%d]支持物品类型[%d]未配置"), pTable->uId, uPos, pTable->pItems[uPos - 1].uSupportKind);
			return false;
		}

		pTable->pItems[uPos - 1].uPos = uPos;
	}

	return true;
}

bool LoadEquipTable(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Equip_EquipTable);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlEquipConfig = pXmlRoot->FirstChildElement("EquipConfig"); pXmlEquipConfig != NULL; pXmlEquipConfig = pXmlEquipConfig->NextSiblingElement("EquipConfig"))
	{
#define EquipTable_EquipConfig_Id				"id"
#define EquipTable_EquipConfig_Name				"name"
#define EquipTable_EquipConfig_Size				"size"

		wchar sTemp[1024] = { 0 };

		uint uId = pXmlEquipConfig->IntAttribute(EquipTable_EquipConfig_Id, 0);

		if (uId <= 0 || uId > EquipTableSize)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，无效索引"), uId);
			return false;
		}

		if (pGlobalData->m_EquipTable[uId - 1].uId != 0)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，重复配置"), uId);
			return false;
		}

		PEquipTable pTable = &pGlobalData->m_EquipTable[uId - 1];

		pXmlEquipConfig->Attribute(EquipTable_EquipConfig_Name, pTable->sName, NameLen);

		if (pTable->sName[0] == 0)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，表名未配置"), uId);
			return false;
		}

		pTable->uSize = pXmlEquipConfig->IntAttribute(EquipTable_EquipConfig_Size, 0);

		if (pTable->uSize <= 0)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，数量[%d]无效"), uId, pTable->uSize);
			return false;
		}

		pTable->pItems = GNew EquipItemConfig[pTable->uSize];

		if (pTable->pItems == NULL)
		{
			ErrorLog(TEXT("装备栏[%d]配置错误，内存分配失败"), uId);
			return false;
		}

		ZeroMemory(pTable->pItems, sizeof(EquipItemConfig) * pTable->uSize);

		pTable->uId = uId;

		if (LoadEquipTable(pGlobalData, pXmlEquipConfig, pTable) == false)
		{
			return false;
		}
	}

	return true;
}

void UnLoadEquipTable(GameGlobalData* pGlobalData)
{
	for (uint i = 0; i < EquipTableSize; i++)
	{
		PEquipTable pTable = &pGlobalData->m_EquipTable[i];

		SafeDeleteArray(pTable->pItems);
	}

	ZeroMemory(pGlobalData->m_EquipTable, sizeof(pGlobalData->m_EquipTable));
}

