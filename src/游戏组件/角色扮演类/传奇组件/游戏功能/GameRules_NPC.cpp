#include "../stdafx.h"






bool LoadSceneNPCGenRule(GameGlobalData * pGlobalData, XMLElement* pXmlMap, PSceneNPCGenRule pRule)
{
	uint uCount = 0;

	for (XMLElement* pXmlItem = pXmlMap->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
#define SceneNPCGenRule_Item_Looks					"looks"
#define SceneNPCGenRule_Item_Name					"name"
#define SceneNPCGenRule_Item_PosX					"posx"
#define SceneNPCGenRule_Item_PosY					"posy"
#define SceneNPCGenRule_Item_Range					"range"
#define SceneNPCGenRule_Item_ScriptId				"scriptid"

		PSceneNPCGenItem pItem = &pRule->pItems[uCount];

		pItem->uLooks = pXmlItem->IntAttribute(SceneNPCGenRule_Item_Looks);

		pXmlItem->Attribute(SceneNPCGenRule_Item_Name, pItem->sName, GameUnitNameLen);

		pItem->nPosX = pXmlItem->IntAttribute(SceneNPCGenRule_Item_PosX, -1);
		pItem->nPosY = pXmlItem->IntAttribute(SceneNPCGenRule_Item_PosY, -1);
		pItem->nRange = pXmlItem->IntAttribute(SceneNPCGenRule_Item_Range, -1);

		pItem->uScriptId = pXmlItem->IntAttribute(SceneNPCGenRule_Item_ScriptId, -1);

		if (pItem->uLooks <= 0 ||
			pItem->sName[0] == 0)
		{
			ErrorLog(TEXT("µØÍ¼[%d]NPCÅäÖÃ[%d]´íÎó£¬Ä³Ð©²ÎÊý´íÎó"), pRule->uSceneId, uCount);
			return false;
		}

		pItem->cbValid = 1;

		uCount++;

		if (uCount >= pRule->uSize) break;
	}

	return true;
}

bool LoadSceneNPCGenRule(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_NPC_SceneNPCGenRule);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlMap = pXmlRoot->FirstChildElement("Map"); pXmlMap != NULL; pXmlMap = pXmlMap->NextSiblingElement("Map"))
	{
#define SceneNPCGenRule_Map_MapId				"mapid"
#define SceneNPCGenRule_Map_Size				"size"

		uint uMapId = pXmlMap->IntAttribute(SceneNPCGenRule_Map_MapId, 0);
		uint uSize = pXmlMap->IntAttribute(SceneNPCGenRule_Map_Size, 0);

		if (IsValidMapId(uMapId) == false)
		{
			ErrorLog(TEXT("µØÍ¼[%d]NPCÅäÖÃ´íÎó£¬ÎÞÐ§µØÍ¼Id"), uMapId);
			return false;
		}

		PSceneNPCGenRule pRule = &pGlobalData->m_SceneNPCGenRule[uMapId - 1];

		if (pRule->uSceneId != 0)
		{
			ErrorLog(TEXT("µØÍ¼[%d]NPCÅäÖÃ´íÎó£¬ÖØ¸´ÅäÖÃ"), uMapId);
			return false;
		}

		if (uSize > 0)
		{
			pRule->pItems = GNew SceneNPCGenItem[uSize];

			if (pRule->pItems == NULL)
			{
				ErrorLog(TEXT("µØÍ¼[%d]NPCÅäÖÃ´íÎó£¬ÄÚ´æ·ÖÅäÊ§°Ü"), uMapId);
				return false;
			}

			ZeroMemory(pRule->pItems, sizeof(SceneNPCGenItem) * uSize);

			pRule->uSceneId = uMapId;

			if (LoadSceneNPCGenRule(pGlobalData, pXmlMap, pRule) == false)
			{
				return false;
			}
		}
	}

	return true;
}

void UnLoadSceneNPCGenRule(GameGlobalData* pGlobalData)
{
	for (uint i = 0; i < GameSceneIdMax; i++)
	{
		SafeDeleteArray(pGlobalData->m_SceneNPCGenRule[i].pItems);
	}

	ZeroMemory(pGlobalData->m_SceneNPCGenRule, sizeof(pGlobalData->m_SceneNPCGenRule));
}

