#include "../stdafx.h"



bool LoadAffixRule(GameGlobalData * pGlobalData)
{
	//xml load file.
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Affixs_AffixRule);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlAffix = pXmlRoot->FirstChildElement("Affix"); pXmlAffix != NULL; pXmlAffix = pXmlAffix->NextSiblingElement("Affix"))
	{
#define AffixRule_Affix_Type			"type"
#define AffixRule_Affix_Name			"name"
#define AffixRule_Affix_ShortName		"shortname"
#define AffixRule_Affix_SingleMin		"singlemin"
#define AffixRule_Affix_SingleMax		"singlemax"
#define AffixRule_Affix_TotalMax		"totalmax"
#define AffixRule_Affix_Ex				"ex"

		uint uType = pXmlAffix->IntAttribute(AffixRule_Affix_Type, 0);

		if (uType <= Affix_None || uType >= Affix_Max)
		{
			ErrorLog(TEXT("词缀配置[%d]错误，类型超出范围"), uType);
			return false;
		}

		PAffixRule pAffix = &pGlobalData->m_AffixRule[uType];

		if (pAffix->uType != Affix_None)
		{
			ErrorLog(TEXT("词缀配置[%d]错误，重复配置"), uType);
			return false;
		}

		pXmlAffix->Attribute(AffixRule_Affix_Name, pAffix->sName, AffixNameLen);
		pXmlAffix->Attribute(AffixRule_Affix_Name, pAffix->sShortName, AffixShortNameLen);

		pAffix->n64SingleMin = pXmlAffix->Int64Attribute(AffixRule_Affix_SingleMin, 0);
		pAffix->n64SingleMax = pXmlAffix->Int64Attribute(AffixRule_Affix_SingleMax, 0);
		pAffix->n64TotalMax = pXmlAffix->Int64Attribute(AffixRule_Affix_TotalMax, 0);

		if (pAffix->n64SingleMax != 0 && pAffix->n64SingleMin > pAffix->n64SingleMax)
		{
			ErrorLog(TEXT("词缀配置[%d]错误，数值错误"), uType);
			return false;
		}

		for (int i = 0; i < AffixExValuesMax; i++)
		{
			char sEx[10] = { 0 };

			sprintf_s(sEx, "%s%d", AffixRule_Affix_Ex, i);

			pAffix->n64ExValues[i] = pXmlAffix->Int64Attribute(sEx);
		}

		if (pAffix->sName[0] == 0)
		{
			ErrorLog(TEXT("词缀配置[%d]错误，词缀名未配置"), uType);
			return false;
		}

		pAffix->uType = uType;
	}

	return true;
}

void UnLoadAffixRule(GameGlobalData* pGlobalData)
{
	ZeroMemory(pGlobalData->m_AffixRule, sizeof(pGlobalData->m_AffixRule));
}


bool LoadAffixTable(XMLElement* pXmlAffix, PAffixTable pTable)
{
	for (XMLElement* pXmlItem = pXmlAffix->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
#define AffixTable_AffixItem_Index			"index"
#define AffixTable_AffixItem_Affixs			"affixs"

		wchar sTemp[1024] = { 0 };

		uint uIndex = pXmlItem->IntAttribute(AffixTable_AffixItem_Index, 0);

		if (uIndex <= 0 || uIndex > pTable->uSize)
		{
			ErrorLog(TEXT("词缀表[%d]索引[%d]配置错误，索引无效"), pTable->uId, uIndex);
			return false;
		}

		if (pXmlItem->Attribute(AffixTable_AffixItem_Affixs, sTemp, 1024))
		{
			NString::SplitString s;
			s.Load(sTemp, TEXT('|'));

			for (uint i = 0; i < AffixItemCount; i++)
			{
				uint uType = (uint)s.GetNumber(0);
				int64 nValue = (int64)s.GetNumber(0);

				if (uType == Affix_None || uType >= Affix_Max) break;

				pTable->pItems[uIndex - 1].affixs[i] = nValue;
				pTable->pItems[uIndex - 1].uTypes[i] = uType;
			}

			s.UnLoad();
		}

		uIndex++;

		if (uIndex >= pTable->uSize) break;
	}

	return true;
}

bool LoadAffixTable(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Affixs_AffixTable);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlAffix = pXmlRoot->FirstChildElement("Affix"); pXmlAffix != NULL; pXmlAffix = pXmlAffix->NextSiblingElement("Affix"))
	{
#define AffixTable_Affix_Kind				"kind"
#define AffixTable_Affix_Name				"name"
#define AffixTable_Affix_Size				"size"
#define AffixTable_Affix_AutoIncrease		"autoincrease"

		uint uKind = pXmlAffix->IntAttribute(AffixTable_Affix_Kind, 0);
		uint uSize = pXmlAffix->IntAttribute(AffixTable_Affix_Size, 0);
		byte cbAutoIncrease = (byte)pXmlAffix->IntAttribute(AffixTable_Affix_AutoIncrease, 0);

		if (uKind <= 0 || uKind > AffixTableSize)
		{
			ErrorLog(TEXT("词缀表[%d]配置错误，索引无效"), uKind);
			return false;
		}

		if (uSize <= 0)
		{
			ErrorLog(TEXT("词缀表[%d]配置错误，数量[%d]无效"), uKind, uSize);
			return false;
		}

		if (cbAutoIncrease == 1 && uSize != 2)
		{
			ErrorLog(TEXT("词缀表[%d]配置错误，自增类型，数量[%d]无效"), uKind, uSize);
			return false;
		}

		if (uSize >= 1000000)
		{
			InfoLog(TEXT("警告：词缀表[%d]配置错误，数量[%d]太大，可能导致内存分配失败。"), uKind, uSize);
			continue;
		}

		PAffixTable pTable = &pGlobalData->m_AffixTable[uKind - 1];

		if (pTable->uId != 0)
		{
			ErrorLog(TEXT("词缀表[%d]配置错误，重复配置"), uKind);
			return false;
		}

		pXmlAffix->Attribute(AffixTable_Affix_Name, pTable->sName, AffixTableNameLen);

		if (pTable->sName[0] == 0)
		{
			ErrorLog(TEXT("词缀表[%d]配置错误，表名未配置"), uKind);
			return false;
		}

		pTable->pItems = GNew AffixItem[uSize];

		if (pTable->pItems == NULL)
		{
			ErrorLog(TEXT("词缀表[%d]配置错误，内存分配错误"), uKind);
			return false;
		}

		ZeroMemory(pTable->pItems, sizeof(AffixItem) * uSize);

		pTable->uSize = uSize;
		pTable->uId = uKind;
		pTable->cbAutoIncrease = cbAutoIncrease;

		bool bRet = LoadAffixTable(pXmlAffix, pTable);

		if (bRet == false)
		{
			pTable->uId = 0;
			return false;
		}
	}

	return true;
}

void UnLoadAffixTable(GameGlobalData* pGlobalData)
{
	for (uint i = 0; i < AffixTableSize; i++)
	{
		PAffixTable pTable = &pGlobalData->m_AffixTable[i];

		SafeDeleteArray(pTable->pItems);
	}

	ZeroMemory(pGlobalData->m_AffixTable, sizeof(pGlobalData->m_AffixTable));
}
